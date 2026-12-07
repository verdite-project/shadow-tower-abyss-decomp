#ifndef GAME_CORE_H
#define GAME_CORE_H

#include "common.h"
#include "sdk/libcdvd.h"
#include "sdk/libgraph.h"
#include "sdk/libipu.h"
#include "sdk/libmpeg.h"

typedef struct MdlPool MdlPool;
typedef struct MenuEvent MenuEvent;

struct MenuEvent;

/* PoolList.kind: how the list words hold the elements. */
typedef enum PoolListKind {
    POOL_LIST_ARRAY = 1, /* elem_size records kept in the block's own data */
    POOL_LIST_RING = 2 /* other blocks linked through their list words */
} PoolListKind;

/* The list words of a pool block (MemPoolBlock.list). A block used as a list head (MdlPool's
   lists) is either an array of elem_size records kept in its own data, grown by Pool_Realloc,
   or a ring of other blocks linked through their own list words. */
typedef struct {
    u32 kind : 8; /* PoolListKind */
    u32 count : 24;
    struct MemPool *pool; /* the pool the elements come from */
    struct MemPoolBlock *next; /* POOL_LIST_RING */
    struct MemPoolBlock *prev; /* POOL_LIST_RING */
    s32 unk_10;
    u32 elem_size; /* POOL_LIST_ARRAY */
} PoolList;

/* A block of a MemPool (0x30, Pool_Init's stride). addr is the data a handle (a pointer to the
   block) reaches; dest is where Pool_PlanCompact moves it and Pool_Compact copies it. state: 0 in
   use, 1 freed (Pool_Free), 2 dropped at the next compaction. */
typedef struct MemPoolBlock {
    u8 *addr;
    u8 *dest;
    u32 size;
    struct MemPoolBlock *next;
    s32 unk_10;
    union {
        u8 state : 2;
        s32 word_14;
    };
    PoolList list;
} MemPoolBlock;

/* A memory pool (Pool_Init): an array of block_count blocks, then the data area. free_block
   covers the unallocated rest; freed blocks wait on the list for Pool_PlanCompact and
   Pool_Compact, which only run by themselves (Pool_Alloc) when compactable is set. */
typedef struct MemPool {
    MemPoolBlock *blocks;
    s32 size;
    s32 free;
    s32 block_count;
    s32 free_count;
    s32 dead_count;
    union {
        u8 flags;
        struct {
            u8 compactable : 1;
            u8 planned : 1;
            u8 plan_done : 1;
            u8 compact_locked : 1;
            u8 unk_18_4 : 1;
        };
    };
    MemPoolBlock *head;
    MemPoolBlock *tail;
    MemPoolBlock *dead;
    MemPoolBlock *free_block;
} MemPool;

/* The movie's clear colour and fade-out (Movie_SetParams): once the cancel callback fires at
   movie frame start_frame, alpha rises to 127 over frames frames; colour_regs are the packets'
   RGBA register words Movie_VblankHandler rewrites. */
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 alpha;
    s32 frames;
    s32 start_frame;
    Qword *colour_regs[5][2];
    u8 pad_34[0x3C];
} MovieFade;

/* A picture's time stamps and where its data sits in the video ring (the SDK's ezmpeg sample
   calls it TimeStamp); -1 / 0 while the slot is free. */
typedef struct {
    s64 pts;
    s64 dts;
    s32 pos;
    s32 len;
} MovieTimeStamp;

/* The video stream ring the IPU decodes from (ezmpeg's ViBuf): n blocks of 0x800 bytes at data,
   fed by a DMA tag chain at tag; env is the IPU DMA state MovieVideo_StopDma saves, ts the time
   stamps of the pictures in the ring. */
typedef struct {
    uptr data;
    uptr tag;
    s32 n;
    s32 dma_start;
    s32 dma_n;
    s32 read_bytes;
    s32 buff_size;
    sceIpuDmaEnv env;
    s32 sema;
    s32 is_active;
    s64 total_bytes;
    MovieTimeStamp *ts;
    s32 n_ts;
    s32 count_ts;
    s32 wt_ts;
} MovieViBuf;

/* The movie's video decoder (ezmpeg's VideoDec): the libmpeg decoder, its stream ring, the
   decode state (0 idle, 1 decoding, 2 stream ended, 3 stop) and the ids of the end-of-image DMA
   handler and the vblank handler Movie_Init installs. */
typedef struct {
    sceMpeg mpeg;
    MovieViBuf vibuf;
    s32 state;
    s32 unk_AC;
    s32 hid_endimage;
    s32 hid_vblank;
} MovieVideoDec;

/* The movie's audio decoder (ezmpeg's AudioDec): the stream header is gathered into hdr first
   (hdr_count bytes so far, state 0), then the ADPCM data goes to the ring at data (put, count,
   size) and from there to the IOP ring at iop_buf (iop_buf_size bytes, iop_pos the next byte
   sent), from which the SPU2 plays; iop_zero is a 0x800-byte block of silence. */
typedef struct {
    s32 state;
    u8 hdr[40];
    s32 hdr_count;
    s32 data;
    s32 put;
    s32 count;
    s32 size;
    s32 total_bytes;
    sptr iop_buf;
    s32 iop_buf_size;
    s32 iop_pos;
    s32 iop_pause_pos;
    s32 total_sent;
    s32 iop_zero;
} MovieAudioDec;

/* The movie's display: the display environment, the frame buffer page of each half of the double
   buffer (fbp[0] / fbp[1], swapped by the vblank handler), the displayed rectangle and the size
   of the decoded picture (Movie_InitDisplay). */
typedef struct {
    sceGsDispEnv disp;
    u32 fbp[2];
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 img_w;
    s32 img_h;
} MovieDisplay;

/* The ring the movie file is read into and demultiplexed from (ezmpeg's ReadBuf). */
typedef struct {
    u8 data[0x50000];
    s32 put;
    s32 count;
    s32 size;
} MovieReadBuf;

/* The movie file (ezmpeg's StrFile): on the disc it is streamed (sceCdSt*) into iop_buf from
   fp.lsn, from the host it is read through fd; size is its length in bytes. */
typedef struct {
    s32 is_on_cd;
    s32 size;
    sceCdlFILE fp;
    sptr iop_buf;
    s32 fd;
} MovieStrFile;

/* A decoded picture's DMA packets (ezmpeg's VoTag): status 2 while the vblank handler may show
   it; v0 / v1 the packets that upload the picture's two fields. */
typedef struct {
    s32 status;
    u8 pad_4[0x3C];
    u8 v0[0x1AB00];
    u8 v1[0x1AB00];
} VoTag;

/* The ring of decoded pictures (ezmpeg's VoBuf): size pictures at data, their packets at tag;
   the decoder writes picture write, the end-of-image handler counts them down. */
typedef struct {
    u8 *data;
    VoTag *tag;
    volatile s32 write;
    volatile s32 count;
    s32 size;
} VoBuf;

/* The buffer Movie_Start is given: the buffers below are cut from it, 64-aligned, from cur up to
   end. */
typedef struct {
    u8 *base;
    u8 *cur;
    u8 *end;
    u32 unk_C;
} MovieArena;

/* The buffers Movie_Start cuts from the arena. */
typedef struct {
    sptr idle_stack; /* Movie_IdleThread's stack */
    sptr decode_stack; /* Movie_DecodeMain's stack */
    sptr mpeg_work; /* sceMpegCreate's work area */
    sptr audio_data; /* the audio decoder's ring */
    sptr video_data; /* the video ring's blocks */
    sptr video_tags; /* their DMA tags */
    sptr images; /* the decoded pictures */
    VoTag *vo_tags; /* their packets */
    sptr timestamps; /* the video ring's time stamps */
    s32 unk_24;
    MovieReadBuf *read_buf; /* the file read ring */
    s32 unk_2C;
} MovieBufs;

/* The player's threads (Movie_IdleThread, Movie_DecodeMain) and the file it plays. */
typedef struct {
    s32 decode_thread;
    s32 idle_thread;
    s32 unk_08;
    MovieStrFile file;
} MovieStream;

/* Movie_Start's sound volume (0..0x3FFF) and video mode: the output mode sceGsResetGraph is given
   and the display offset sceGsSetDefDispEnv is given. */
typedef struct {
    s32 volume;
    s16 omode;
    s16 dx;
    s16 dy;
    u8 pad_A[6];
} MovieParams;

/* FileHandle.compression, from ArcEntry.tag[3] - '0'. */
typedef enum FileCompression {
    COMPRESSION_NONE = 0, /* stored */
    COMPRESSION_LZ_B = 1, /* Lz_DecompressB */
    COMPRESSION_LZ = 2 /* Lz_Decompress */
} FileCompression;

/* An entry of the archive directory (ArcDir). The file is stored packed_size bytes long at sector
   (2048-byte sectors from the archive start); tag[3] is its compression as a digit ('0' none, '1'
   Lz_DecompressB, '2' Lz_Decompress); size is the unpacked size, buf_size the buffer it needs
   (Arc_LoadFileTo puts the packed data at the end of it and unpacks in place). */
typedef struct ArcEntry {
    s8 tag[4];
    u32 size;
    u32 packed_size;
    u32 buf_size;
    s32 unk_10;
    s32 hash;
    s32 sector;
    s32 unk_1C;
} ArcEntry;

/* The archive directory Arc_Mount reads from the start of the archive (count entries). */
typedef struct ArcDir {
    s32 unk_00;
    s32 size;
    s32 count;
    s32 unk_0C;
    ArcEntry entries[3072];
} ArcDir;

/* FileHandle.flags bit 0: which FileHandle this is. Arc_FindByHash returns an ENTRY of the
   archive directory; Arc_Mount's arc_file is the ARCHIVE itself (its size is the archive's). */
typedef enum FileHandleFlag {
    FILE_HANDLE_ENTRY = 0,
    FILE_HANDLE_ARCHIVE = 1
} FileHandleFlag;

/* An open file (Arc_FindByHash, Arc_Mount; sixteen in file_handles, a free one has size 0).
   start and pos are byte offsets on the disc or in the host archive file. flags bit 0: an
   entry or the archive; 0x300: the CD mode. */
typedef struct FileHandle {
    s32 start;
    volatile u32 pos;
    s32 hash;
    ArcEntry *entry;
    volatile u16 flags;
    u16 compression; /* FileCompression */
    s32 fd;
    s32 size;
} FileHandle;

/* Unpacking a loaded archive file in steps (Lz_StreamInit, Lz_StreamStep): total bytes of output,
   pos of them written so far; src walks the packed chunks (a u16 output length and a u16 packed
   length each, LzChunk). */
typedef struct {
    u16 size;
    u16 packed_size;
} LzChunk;

typedef struct {
    ArcEntry *entry;
    u8 *dst;
    LzChunk *src;
    u32 total;
    u32 pos;
} LzStream;

/* ResTask.state: what Task_Schedule and Task_ReadChunk are doing with the request. */
typedef enum ResTaskState {
    RES_TASK_FREE = 0,
    RES_TASK_READING = 1, /* the active reader: Task_Schedule feeds it chunks */
    RES_TASK_WAITING = 2, /* requested or resumed, waiting for a reader */
    RES_TASK_CLOSED = 3, /* request CLOSE after READ_DONE; callers decompress it like READ_DONE */
    RES_TASK_READING_B = 4, /* the active reader after a non-continuous chunk */
    RES_TASK_CHUNK_READY = 5, /* a chunk is in buf: callers copy it and Resume */
    RES_TASK_READ_DONE = 6 /* the read finished, waiting for CLOSE */
} ResTaskState;

/* ResTask.request: what the queue is to do with the request. CLOSE has no writer in the tree. */
typedef enum ResTaskRequest {
    RES_REQUEST_NONE = 0,
    RES_REQUEST_RELEASE = 1, /* Task_Release: wait for the read, then close */
    RES_REQUEST_READ = 2, /* Task_Request and Resume: read the next chunk */
    RES_REQUEST_STOP = 3, /* Task_StopReadsInline: stop after the current chunk */
    RES_REQUEST_CLOSE = 4
} ResTaskRequest;

/* A request of the resource queue: one archive file streamed into buf (Res_Open, Res_Read,
   Res_WaitRead, Res_Close through ResIo), then unpacked by lz (Res_StartRead); the waiting
   request with the lowest priority is read first (Task_Schedule). */
typedef struct ResTask {
    u8 state; /* ResTaskState */
    u8 request; /* ResTaskRequest */
    u8 pad_02[2];
    s32 size;
    s32 remaining;
    u16 priority;
    u16 continuous;
    u8 *buf_start;
    u8 *buf;
    s32 owner;
    FileHandle *file;
    LzStream lz;
    s32 open_frame;
} ResTask;

/* The file operations of the resource queue (Res_Init: Res_Open, Res_Read, Res_Close,
   Res_WaitRead). */
typedef struct {
    s32 (*open)(ResTask *task, const char *name);
    s32 (*read)(ResTask *task, s32 size);
    s32 (*close)(ResTask *task);
    s32 (*wait)(ResTask *task);
} ResIo;

/* The resource queue: count requests of stride bytes from tasks (Task_Init), the state of the
   queue (the most urgent request state), and the pollers called once per Task_Update (Res_RegisterPoller;
   current is the one running, -1 between them). */
typedef struct {
    u8 *tasks;
    s32 stride;
    u32 count;
    s32 state;
    void (**pollers)(s32);
    u32 poller_count;
    s32 poller_current;
    u16 no_schedule : 1;
    u16 unk_1C_1 : 8;
    u16 current_only : 1;
    u16 unk_1C_10 : 6;
} ResQueue;

/* The data block of a STAM chunk: the payload follows it after header_size bytes rounded up to
   16 (Stam_GetData). next is the offset of a second block (GEOM, HITG); count the payload's
   record count (Map_FindChunk), an id in some chunks. */
typedef struct {
    s32 next;
    s32 size;
    s32 count;
    s32 header_size;
} StamBlock;

/* A chunk of a STAM file: a four-character tag, size the step to the next sibling, child_offset
   the offset of the first of child_count children; leaf chunks carry a data block. */
typedef struct {
    s32 tag;
    s32 size;
    u32 flags : 8;
    u32 child_offset : 24;
    u16 unk_0C;
    u16 child_count;
    StamBlock block;
} StamChunk;

/* The SDK's struct ThreadParam (eekernel.h). */
typedef struct {
    s32 status;
    void *entry;
    void *stack;
    s32 stackSize;
    void *gpReg;
    s32 initPriority;
    s32 currentPriority;
    u32 attr;
    u32 option;
    s32 waitType;
    s32 waitId;
    s32 wakeupCount;
} ThreadParam;

/* The game's settings (game_settings, Game_Boot sets them): the screen ratio and field of view
 * the projections are built from, the camera, and switches the drawers and the collision tests
 * read. Several are only ever set by Game_Boot: what is left of a debug menu. */
/* GameSettings.camera_mode. */
typedef enum CameraMode {
    CAMERA_MODE_FIXED = 0, /* the fixed camera of game_main's tables */
    CAMERA_MODE_UPDATE = 1 /* Camera_Update */
} CameraMode;

typedef struct {
    s8 screen_ratio; /* Option_GetScreenRatio, each frame; 1 and 2 change the projections */
    s8 camera_mode; /* CameraMode */
    s16 draw_map; /* the map areas are drawn only while set */
    s16 unk_4;
    s16 only_triangle; /* -1, or the one triangle the collision tests try */
    s16 only_strip; /* -1, or the one strip the collision tests and mesh drawers use */
    s16 tex_lod_k; /* -1, or the TEX1 K Tex_Upload gives mipmapped textures */
    s32 unk_C; /* unk_C to unk_18 are cleared before the map is drawn */
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 packet_used_qw; /* GsPkt_GetUsedQw at the top of each frame */
    struct ScreenFxEcho *echo[2]; /* ScreenFx_EnableMotionBlur / C */
    struct ScreenFxBlur *blur[2]; /* ScreenFx_EnableRadialBlur / A */
    f32 fov; /* degrees */
    f32 unk_34; /* set with the second projection, by screen ratio */
    f32 fog_blend; /* how far an actor's fog moves toward its area's each frame */
    u8 pad_3C[4];
    u8 unk_40_0 : 1;
    u8 force_clip : 1; /* always the clipping VU1 microcode (never set: debug) */
    u8 drawing_effects : 1; /* Sfx_DrawAll sets it while it draws */
    u8 no_frustum_cull : 1; /* every model counts as on screen (Player_DrawArms sets it) */
    u8 antialias : 1; /* the meshes draw antialiased (the item and arms passes set it) */
    u8 unk_40_5 : 1;
    u8 no_overlay : 1; /* no enemy overlay pass (Game_Boot clears it: debug) */
    u8 unk_40_7 : 1;
    u8 unk_41_0 : 1;
    u8 unk_41_1 : 1;
    u8 unk_41_2 : 1;
    u8 unk_41_3 : 1;
    u8 unk_41_4 : 1;
    u8 unk_41_5 : 1;
    u8 use_override_material : 1;
    u8 debug_lines : 1; /* colliders and attack rays are drawn as lines */
    u8 unk_42_0 : 1;
    u8 unk_42_1 : 1;
    u8 unk_42_2 : 1;
    u8 no_menus : 1;
    u8 no_object_collision : 1; /* map objects neither collide nor activate (never set: debug) */
    u8 unk_42_5 : 1;
    u8 unk_42_6 : 1;
    u8 unk_42_7 : 1;
    u8 unk_43_0 : 1;
    u8 unk_43_1 : 1;
    u8 unk_43_2 : 1;
    u8 enemy_visibility : 1;
    u8 death_enabled : 1;
    u8 unk_43_5 : 1;
    u8 unk_43_6 : 1;
    u8 no_status_effects : 1;
    u8 no_overweight : 1; /* skips the overweight penalty and the worst-status checks */
    u8 unk_44_1 : 1;
    u8 draw_crosshair : 1;
    u8 loading
            : 3; /* the streamer reading this frame: 1 map, 2 enemies, 3 item objects, 4 images */
    u8 splatter_enabled : 1;
    u8 unk_44_7 : 1;
    u8 pad_45[0xB];
} GameSettings;

/* The memory regions Mem_Init sizes and Mem_LayoutRegions lays out back to back from mem_heap:
   0 the resident pool (resident_pool), 1 the map sound bank stream, 2
   Gfx_UploadVu1Program's buffer, 3 the game pool (game_pool), 4 Sfx_InitSystem's
   file, 5 the effect pool, 6 the menu pool (menu_pool). */
typedef struct {
    u8 *base[8];
    s32 size[8];
    u8 pad_40[0x30];
} MemRegions;

/* Timer_GetTicks spans of the main loop's last frame. */
typedef struct {
    s32 frame; /* the whole frame, through the buffer flip */
    s32 work; /* the frame up to SaveSys_Update */
    s32 map; /* the map areas' update */
    s32 actors; /* Actors_UpdateAll */
    s32 items; /* the item objects' update */
    s32 sfx; /* Sfx_UpdateAll */
    s32 render; /* Frame_RenderGame */
} FrameTimes;

/* The DISPLAY and DISPFB values of both halves of the double buffer, as Gfx_InitDisplay set them. */
typedef struct {
    u64 display[2];
    u64 dispfb[2];
} DispRegs;

/* A slot of the image loader: the image file it streamed into the pool. */
typedef struct {
    MemPoolBlock *image;
    s32 unk_04;
    u8 ready : 1; /* the whole file is in image */
    u8 loading : 1; /* requested, not finished */
    u8 used : 1; /* the UI made its texture from the image */
    u8 freed : 1; /* a previous image was freed by the request */
    u8 unk_08_4 : 4;
} ImageSlot;

/* The image loader's job per slot: the file it streams, 0x80000 bytes per step. */
typedef struct {
    s32 done;
    ResTask *task;
    s32 size;
    s32 loaded;
    MemPoolBlock *block;
    s32 unk_14;
    s32 requested;
    char name[256];
} ImageLoadJob;

extern u8 _end
        []; /* the end of the program image the linker sets (Iop_Reboot measures the free memory above it) */
extern s32 _gp; /* the small data base the linker sets, for a thread's gpReg */
extern FileHandle *arc_file;
extern s32 arc_mode;
extern s32 arc_on_host;
extern s32 cd_initialized;
/* The fixed camera: its eye; Camera_UpdateView's fog record; the forward and up vectors
   sceVu0CameraMatrix is given (fixed_camera_fwd / up Camera_UpdateView's, fwd2 / up2 those
   of the three loops' copies of the same code). The vector pairs are the templates of local initialisers
   (each is copied whole into a local before use), declared as objects because the unit's .data
   order puts them after the named objects. */
extern Vec fixed_camera_eye;
extern Qword fixed_camera_fwd;
extern Qword fixed_camera_fwd2;
extern f32 fixed_camera_pitch;
extern Qword fixed_camera_up;
extern Qword fixed_camera_up2;
extern u32 frame_counter; /* frames run since boot (Game_MainLoop, Loading_Loop) */
extern s32 frame_inc_counter;
extern MdlPool game_mdl_pool;
extern sptr game_mdl_pool_ptr;
extern s32 game_menu;
extern MemPool game_pool;
extern GameSettings game_settings;
extern s32 host_read_busy;
extern f32 letterbox_height;
extern u8 load_buf[0x80000];
extern u32 lz_bit_buf;
extern u8 lz_bits_left;
extern f32 map_sheet_alpha;
extern s32 map_sheet_id;
extern s32 mem_free_size;
extern void *
        mem_heap; /* the game heap Mem_Init allocates; Mem_LayoutRegions lays the regions out from it */
/* game_main.c's objects that other units read, or that it uses above their definitions. */
extern s32 mem_heap_size;
extern MemRegions mem_regions;
extern s32 movie_count_vblank;
extern MovieFade movie_fade;
extern s32 movie_frame_end;
extern s32 movie_handler_error;
extern s32 movie_odd_field;
extern s32 movie_vblank_count;
extern s32 movie_vblank_misses;
extern s32 movie_with_audio;
extern s32 new_game_arg;
extern s32 play_time_paused;
extern f32 proj_far;
extern f32 proj_focal;
extern f32 proj_near;
extern Mtx proj_view_screen;
extern u32 proj_z_max;
extern u32 proj_z_min;
extern s32 rand_state0;
extern s32 rand_state1;
extern ResIo res_io;
extern s32 res_poller_count;

extern void (*res_pollers[8])(s32);

extern ResQueue res_queue;
extern s32 res_queue_started;
extern ResTask res_tasks[8];
extern u8 script_map_vars_a[];
extern u8 script_map_vars_b[];
extern s32 start_area_id;
extern s32 status_menu_blocked;
extern s32 timer_frame_flag;
extern s32 timer_handler_ids[2];
extern volatile s32 timer_intr_count; /* timer 0 interrupts since the last Timer_Update */
extern s32 timer_total_ticks;
extern Mtx view_matrix;
extern f32 vu1_depth_params[4];

FileHandle *Arc_FindByHash(s32 hash);
void Arc_LoadFile(s32 hash, MemPool *pool, void *handle_out, u32 *size_out);
void Arc_LoadFileTo(s32 hash, void *dst, s32 size);
void Arc_Mount(const char *arc_path, s32 mode, s32 entry_count);
void Cd_Init(s32 mode, s32 force);
void Dma_ClearBuffer(void);
void Dma_SprClear(void *dst, u32 size);
void Dma_SprCopy(void *dst, const void *src, u32 qwc);
void Dma_SprInit(void);
void File_Close(FileHandle *f);
s32 File_GetBufSize(FileHandle *f);
void File_GetEntry(FileHandle *f, ArcEntry **out);
s32 File_GetSize(FileHandle *f);
u32 File_HashName(const char *s);
s32 File_Read(FileHandle *f, void *buf, u32 n, s32 mode);
s32 File_WaitRead(FileHandle *f, s32 wait);
s32 Frame_IncCounter(void);
u16 GameFlag_GetHalf(s32 map_id, u8 bit);
void GameFlag_GetWordWrap(u8 map_id, u8 bit, u16 unused);
void GameFlag_SetBit(u8 map_id, u8 bit);
s32 GameFlag_TestBit(u8 map_id, u8 bit);
s32 Game_GetBusy(void);
void Game_InitSaveIcon(void);
s32 Game_IsPaused(void);
u64 Game_IsSplatterEnabled(void);
void Game_RequestExit(s32 out);
void Game_RequestLoadedGame(void);
void Game_RequestNewGame(void);
void Game_RequestTitle(void);
s32 Game_SetBusy(s32 busy);
s32 Game_TryRequestEvent(s32 mode);
void ImageLoader_Init(void);
ImageSlot *ImageLoader_Request(const char *name, s32 idx);
void ImageLoader_SetPool(MemPool *pool);
void Iop_LoadModulesFromArc(s32 hash);
void Iop_Reboot(void);
s32 Lz_Decompress(u8 *out, u8 *hdr, s32 packed_size, u32 size);
s32 Lz_DecompressB(u8 *out, u8 *hdr, s32 packed_size, u32 size);
s32 Lz_GetPackedOffset(LzStream *stream);
s32 Lz_StreamInit(LzStream *stream, u8 *dst, u8 *src);
s32 Lz_StreamStep(LzStream *stream, s32 steps);
void MapSheet_Draw(MenuEvent *ev);
void MapSheet_Open(s32 sheet_id);
void MapSheet_Update(MenuEvent *ev);
void Mem_LayoutRegions(s32 *unused);
s32 MovieFile_Read(MovieStrFile *f, void *buf, s32 size, u32 lsn);
void Movie_SetParams(s8 r, s8 g, s8 b, s32 frames);
s32 Movie_Start(const char *path, u8 *buf, s32 size, s32 (*cancel)(void), s32 volume, s16 omode,
        s16 dx, s16 dy);
void PlayTime_CopyClock(sceCdCLOCK *out);
void PlayTime_Load(sceCdCLOCK *total);
void PlayTime_Pause(void);
void PlayTime_Reset(void);
void PlayTime_Resume(void);
s32 PlayTime_Tick(void);
/* A handle is the block Pool_Alloc returns; its owner holds it as T ** (the block's first member
   is the data pointer, which Pool_Compact and Pool_Realloc keep current). */
void *Pool_Alloc(MemPool *pool, s32 size);
s32 Pool_Compact(MemPool *pool);
void Pool_Free(MemPool *pool, void *handle);
u32 Pool_GetBlockUsable(MemPool *pool);
void Pool_Init(MemPool *pool, void *area, s32 size, u32 block_count);
void Pool_InitList(MemPool *pool, MemPoolBlock *list);
void Pool_ListAppend(MemPoolBlock *list, void *elem);
void Pool_ListRemove(MemPoolBlock *list, void *elem);
void Pool_PlanCompact(MemPool *pool, u32 limit);
s32 Pool_Realloc(MemPool *pool, void *handle, u32 size);
s32 Rand_Next(void);
u32 Rand_Range(s32 max);
s32 Res_Close(ResTask *task);
void Res_Free(ResTask *task);
s32 Res_GetPackedOffset(ResTask *task);
s32 Res_GetState(ResTask *task);
void Res_Init(void);
s32 Res_LzInit(ResTask *task, void *dst, void *src, s32 unused);
s32 Res_LzStep(ResTask *task, s32 steps);
s32 Res_Open(ResTask *task, const char *name);
s32 Res_Read(ResTask *task, s32 size);
void Res_RegisterPoller(void (*poller)(s32));
void Res_Release(ResTask *task);
void Res_Resume(ResTask *task);
void Res_SetContinuous(ResTask *task, s32 value);
ResTask *Res_StartRead(const char *name, s16 priority, void *buf);
void Res_Update(void);
s32 Res_WaitRead(ResTask *task);
StamChunk *Stam_FindChunk(StamChunk *chunk, s32 tag);
s32 Task_Cancel(ResTask *task);
s32 Task_Free(ResTask *task);
s32 Task_GetState(ResTask *task);
void Task_Init(ResTask *tasks, s32 stride, u32 count, ResIo *io);
void Task_Release(ResTask *task);
ResTask *Task_Request(const char *name, s16 priority, u8 *buf);
void Task_Resume(ResTask *task);
void Task_SetContinuous(ResTask *task, s32 value);
void Task_SetPollers(void (**pollers)(s32), s32 count);
void Task_Update(void);
s32 Timer_GetTicks(void);
void Timer_Init(void);
void Timer_Update(void);
void text_start(void);

static inline u8 *Stam_GetData(StamBlock *b) {
    return (u8 *)((sptr)(b + 1) + ((b->header_size + 15) & ~15));
}

static inline u8 *Stam_GetChunkData(StamChunk *c) {
    StamBlock *b = &c->block;

    return Stam_GetData(b);
}

static inline void File_GetSizeByName(const char *name, s32 *out_size) {
    FileHandle *file;

    if (out_size) {
        file = Arc_FindByHash(File_HashName(name));
        *out_size = File_GetBufSize(file);
        File_Close(file);
    }
}
#endif
