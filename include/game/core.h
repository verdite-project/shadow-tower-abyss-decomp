/* Declarations src/game/core/ owns (or that only it uses so far). */
#ifndef GAME_CORE_H
#define GAME_CORE_H

#include "common.h"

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
    u8 pad_18[0x18];
} MemPoolBlock;

/* A memory pool (Pool_Init): an array of block_count blocks, then the data area. free_block
   covers the unallocated rest; freed blocks wait on the list for Pool_PlanCompact and
   Pool_Compact, which only run by themselves (Pool_Alloc) when compactable is set. */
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
            u8 unk_18_3 : 1;
            u8 unk_18_4 : 1;
        };
    };
    MemPoolBlock *head;
    MemPoolBlock *tail;
    MemPoolBlock *dead;
    MemPoolBlock *free_block;
} MemPool;

typedef struct {
    u8 stat, second, minute, hour, pad, day, month, year;
} Rec8a;

typedef struct {
    s32 w[4];
} Q_Movie_BuildUploadPacket;

typedef struct {
    s32 lo, hi, reg, pad;
} Q_Movie_BuildCopyPacket;

typedef struct {
    char pad[0x38];
    u32 w;
    s32 h;
} O_Movie_ClearScreen;

typedef struct {
    u8 pad[0x30];
    s32 x30, x34, x38, x3C, x40, x44;
} O_Movie_SetupDisplayPackets;

typedef struct {
    char pad[8];
    u64 a;
    u64 b;
} Obj_MovieCb_Image;

typedef struct {
    char pad[0x48];
    char sub[0x60];
    s32 xa8;
} Obj_Movie_DecodeWrap;

typedef struct {
    u8 pad[0x48];
    u8 x48[0x14];
    s32 x5C;
    u8 p60[0x28];
    s32 x88;
    u8 p8C[0x1C];
    s32 xA8;
} P_MovieVideo_PutData;

typedef struct {
    s64 x0;
    s64 x8;
    s32 x10;
    s32 x14;
} E_MovieVideo_GetFrame;

typedef struct {
    s64 x0;
    s64 x8;
} O_MovieVideo_GetFrame;

typedef struct {
    char p0[0x10];
    s32 pos;
    s32 len;
} B_MovieVideo_FindTimestamp;

typedef struct {
    u32 x0;
    u32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 p14[2];
    u32 x1C;
    u32 x20;
    u32 x24;
    u32 x28;
    s32 x2C;
    s32 x30;
    s32 x34;
    u32 x38;
    s32 x3C;
    s32 sema;
    s32 x44;
} S_MovieVideo_DmaHandler;

typedef struct {
    u8 pad[0x1C];
    s32 r[8];
    s32 a;
    s32 sema;
    s32 x44;
} S_MovieVideo_Reset;

typedef struct {
    u32 base;
    u32 tags;
    s32 n;
    s32 xC, x10, x14;
    s32 pad[10];
    s32 sema;
    s32 x44;
} S_MovieVideo_IpuHandler;

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    s32 x18;
    u8 pad[0x24];
    s32 x40;
} S_MovieVideo_GetSpace;

typedef struct {
    u32 base;
    u32 tags;
    s32 n;
    s32 xC, x10, x14, x18, x1C, x20, x24, x28;
    s32 pad[6];
    s32 x44;
    u64 x48;
} S_MovieVideo_Clear;

typedef struct {
    s32 state;
    char pad[0x2C];
    s32 x30;
    s32 x34;
    s32 x38;
    s32 x3c;
    s32 x40;
    s32 buf;
    s32 size;
    s32 pos;
    s32 x50;
    s32 x54;
} S_MovieAudio_Send;

typedef struct {
    s32 x0;
    u8 pad[0x28];
    s32 x2C;
    s32 x30;
    s32 x34;
    s32 x38;
    s32 x3C;
} S_MovieAudio_GetSpace;

typedef struct {
    s32 x0;
    u8 p4[0x28];
    s32 x2C;
    s32 x30;
    s32 x34;
    s32 x38;
    s32 x3C;
    s32 x40;
    s32 x44;
    s32 x48;
    s32 x4C;
    s32 x50;
    s32 x54;
    s32 x58;
} S_MovieAudio_Create;

typedef struct {
    u8 p0[8];
    u8 *src;
    u32 len;
    s64 a;
    s64 b;
} P_MovieCb_VideoStream;

typedef struct {
    u8 pad[8];
    s32 x8;
    u8 pC[0x4C];
    s32 x58;
    s32 x5C;
    u8 p60[0x28];
    s32 x88;
    u8 p8C[0x1C];
    s32 xA8;
} P_Movie_ReadLoop;

typedef struct {
    u8 data[0x50000];
    s32 rd;
    s32 cnt;
    s32 size;
} B_Movie_ReadLoop;

typedef struct {
    s32 x0;
    s32 x4;
    s8 x8;
    s8 p9[3];
    s8 xC;
} S_MapSheet_Update;

/* An entry of the archive directory (ArcDir). The file is stored packed_size bytes long at sector
   (2048-byte sectors from the archive start); tag[3] is its compression as a digit ('0' none, '1'
   Lz_DecompressB, '2' Lz_Decompress); size is the unpacked size, buf_size the buffer it needs
   (Arc_LoadFileTo puts the packed data at the end of it and unpacks in place). */
typedef struct ArcEntry {
    u8 tag[4];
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
    ArcEntry entries[0xC00];
} ArcDir;

/* An open file (Arc_FindByHash, Arc_Mount; sixteen in file_bss_0030A0D0, a free one has size 0).
   start and pos are byte offsets on the disc or in the host archive file. flags bit 0: the
   archive is read through the host file system (fd), else through sceCd; 0x300: the CD mode. */
typedef struct FileHandle {
    s32 start;
    volatile u32 pos;
    s32 hash;
    ArcEntry *entry;
    volatile u16 flags;
    u16 compression;
    s32 fd;
    s32 size;
} FileHandle;

/* A task that streams one archive file (Res_Open, Res_Read, Res_ReleaseHandle, Res_Free). */
typedef struct ResTask {
    s32 unk_00;
    s32 size;
    s32 unk_08;
    u8 pad_0C[8];
    u8 *buf;
    u8 pad_18[4];
    FileHandle *file;
    ArcEntry *entry;
    u8 pad_24[0x10];
    s32 unk_34;
} ResTask;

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

static inline u8 *Stam_GetData(StamBlock *b) {
    return (u8 *)((s32)(b + 1) + ((b->header_size + 15) & ~15));
}

static inline u8 *Stam_GetChunkData(StamChunk *c) {
    StamBlock *b = &c->block;

    return Stam_GetData(b);
}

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

typedef struct {
    u8 x0;
    u8 x1;
    s16 x2;
    s16 x4;
    s16 x6;
    s16 x8;
    s16 xA;
    u8 padC[0x24];
    f32 x30;
    u8 pad34[4];
    f32 x38;
    u8 pad3C[4];
    Flags8 f40;
    Flags8 f41;
    Flags8 f42;
    Flags8 f43;
    Flags8 f44;
} GameFlags;

typedef union {
    s8 raw[0x50];
    GameFlags g;
} U_GameFlags;

/* Below: generated by tools/headers.py from the units' own declarations. */

extern f32 D_00222850[];
extern Mtx D_002229D0;
extern U_GameFlags D_00222A10;
extern s8 D_00222A11[];
extern f32 D_00222A40[];
extern Flags8 D_00222A52[];
extern s32 sound_bank_load_bss_00222B84[];

void Cd_Init(s32, s32);
void Dma_SprClear(void *dst, u32 size);
void Dma_SprCopy(void *dst, const void *src, u32 qwc);
void Dma_SprInit(void);
s32 Frame_IncCounter(void);
s32 Game_IsNotFlag19A790(void);
void Game_RequestExit(int out);
void Game_RequestMode12A(void);
void Game_RequestMode12B(void);
s32 Game_SetBusy(s32);
s32 Game_TryRequestEvent(s32);
void MapSheet_Draw(void);
void MapSheet_Open(s32 arg0);
void PlayTime_Pause(void);
void PlayTime_Resume(void);
s32 PlayTime_Tick(void);
void Task_AddWrap(s32);
struct TaskRecord *Task_Find(s32 arg, s16 id, s32 value);
void Task_InitWrap(void);
void Task_Init(void);
void Task_RemoveWrap(s32);
s32 Task_RunAll(u8 *a);
void Task_RunWrap(s32);
s32 Timer_GetTicks(void);
void Timer_Update(void);
void func_00100000(void);
/* Declared here by their owner, for the units that call them (the definition's spelling). */
void Dma_ClearBuffer(void);
s32 File_GetSize(FileHandle *f);
void File_GetEntry(FileHandle *f, ArcEntry **out);
s32 File_Read(FileHandle *f, void *buf, u32 n, s32 mode);
s32 File_WaitRead(FileHandle *f, s32 wait);
void File_Close(FileHandle *f);
FileHandle *Arc_FindByHash(s32 hash);
void Arc_LoadFile(s32 hash, MemPool *pool, void *handle_out, u32 *size_out);
void Arc_LoadFileTo(s32 hash, void *dst, s32 size);
u16 GameFlag_GetHalf(s32 a, u8 b);
void GameFlag_GetWordWrap(u8 a, u8 b, u16 unused2);
void GameFlag_SetBit(u8 a, u8 b);
s32 GameFlag_TestBit(u8 a, u8 b);
u64 Game_GetFlag54b6(void);
void Game_InitSaveIcon(void);
s32 Lz_DecompressB(u8 *out, u8 *hdr, s32 compressedSize, u32 size);
s32 Lz_Decompress(u8 *dst0, u8 *in, s32 a2, u32 size);
void MapSheet_Update(S_MapSheet_Update *a);
void Mem_LayoutRegions(s32 *unused0);
s32 MovieFile_Read(s32 *a0, void *buf, s32 size, u32 lsn);
void Movie_SetParams(s8 arg0, s8 arg1, s8 arg2, s32 arg3);
void PlayTime_CopyClock(u8 *p_in);
void PlayTime_Load(u8 *a_in);
void Pool_ArrayAppend(void *c_in, void *a1_in);
s32 Pool_Compact(MemPool *p);
void Pool_MarkDead(s32 x, u8 *o_in);
u32 Rand_Range(s32 arg0);
void Res_Read(ResTask *o);
void Res_ReleaseHandle(ResTask *o);
s32 Res_Open(ResTask *o, s8 *name);
s32 Res_Free(ResTask *o);
void Task_InitAll(void);
void Task_RemoveWrap(s32 arg0);
void Task_RunWrap(s32 arg0);
void Task_Start(void *a0_in, s32 a1, s32 a2, Qword *v_in);
void Timer_Init(void);

extern MemPool game_main_bss_00222AF0;
extern volatile s32 task_callback_bss_004BAC3C[];
extern s32 task_callback_bss_004BAC48[];

/* Functions the game's units call across files. */
void Pool_PlanCompact(MemPool *o, u32 limit);
u32 Pool_GetBlockUsable(MemPool *pool);
/* A handle is the block Pool_Alloc returns; its owner holds it as T ** (the block's first member
   is the data pointer, which Pool_Compact and Pool_Realloc keep current). */
void *Pool_Alloc(MemPool *pool, s32 size);
void Pool_Free(MemPool *pool, void *handle);
s32 Pool_Realloc(MemPool *pool, void *handle, u32 size);
void Pool_Init(MemPool *pool, void *area, s32 size, u32 block_count);
s32 Game_GetBusy(void);
s32 Obj_FreeTimer(s32 arg0);
s32 Obj_SetTimer(s32 arg0, s32 arg1);
void Task_FlushWrap(s32 unused0, s32 unused1);
u32 File_HashName(s8 *s);
StamChunk *Stam_FindChunk(StamChunk *n, s32 tag);
s32 File_GetBufSize(FileHandle *f);
void Task_SetCallback(s32 *arg0_in, s32 arg1);

extern s8 D_00222790[0x40];
extern s8 D_00222A80[0x70];
extern s32 task_run_bss_002F0F40[0x4];
#endif
