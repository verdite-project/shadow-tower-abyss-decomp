#ifndef GAME_SOUND_TYPES_H
#define GAME_SOUND_TYPES_H

#include "common.h"

/* SndCh.state: what Snd_Update does to the channel each frame. */
typedef enum SndChState {
    SND_CH_PLAYING = 0,
    SND_CH_STOPPING = 1, /* fades out and frees the channel */
    SND_CH_PAUSED = 2, /* fades out but stays active for SND_CH_RESUMING */
    SND_CH_RESUMING = 3, /* fades back in, then restores saved_state */
    SND_CH_3D = 4 /* SndCh_Update3D every frame */
} SndChState;

/* A sound-effect channel: snd_channels holds 63 of them and, last, the request record
 * the Snd_PlaySe* functions fill before Snd_StartRequest copies it into a free channel. */
typedef struct {
    s8 active;
    s8 voice;
    s8 group;
    s8 restart;
    s16 unk_04;
    s16 unk_06;
    s16 volume;
    s16 base_volume;
    s16 pan;
    s8 state; /* SndChState */
    s8 looped;
    Vec pos;
    Vec *attach_pos;
    f32 inner_radius;
    f32 falloff;
    f32 prev_dist;
    s32 sound_id;
    u8 **pos_base;
    s32 pos_offset;
    s16 pitch;
    s16 base_pitch;
    f32 unk_40;
    f32 dir_power;
    u8 pad_48[8];
    Vec dir;
    f32 box_x;
    f32 box_y;
    f32 box_z;
    u8 box_mode;
    s8 saved_state; /* SndChState */
    s8 fade;
    u8 pad_6F[0x11];
} SndCh;

/* An entry of the sound table (snd_se_defs, indexed by sound id, -1 when no
 * bank defines it), copied from a bank's header by SndBank_ParseHeader. Snd_StartRequest gives a
 * channel unk_00 and unk_01 (Se_SetVoiceParams' bank indices), the group (its port and the
 * loaded flag), loop and the pitch offset. */
typedef union {
    s32 word;
    struct {
        s8 unk_00;
        s8 unk_01;
        s8 group;
        s8 loop : 2;
        s8 pitch : 6;
    };
} SndSeDef;

/* SndEmitter.type and MapSeSource.type. */
typedef enum SndEmitterType {
    SND_EMITTER_LOOP = 0, /* loops while the listener is in range */
    SND_EMITTER_RANDOM = 1, /* plays at random spots around it */
    SND_EMITTER_SPHERE = 2, /* sound_id and sound_id2 inside a sphere */
    SND_EMITTER_BOX = 3 /* sound_id and sound_id2 inside a box */
} SndEmitterType;

/* A sound source in a map area's se chunk (MapObjArea.se, se_count of them). */
typedef struct {
    Vec pos; /* w: the emitter's radius */
    Vec dir; /* xyz: the sound's direction; w: the channel falloff (SndEmitter.ch_falloff) */
    u16 sound_id;
    u16 type; /* SndEmitterType */
    f32 falloff;
    f32 dir_power; /* SndCh_SetDirPower */
    s32 unk_2C;
    u8 volume;
    u8 use_box;
    u16 sound_id2;
    f32 size[3];
} MapSeSource;

/* A map sound emitter (snd_emitters, 64 of them), spawned from the area's se records
 * (MapSeSource). type 0 loops while the listener is in range, 1 plays at random spots
 * around it, 2 and 3 play sound_id and sound_id2 inside a sphere or box. */
typedef struct {
    s32 sound_id;
    s32 ch;
    f32 radius;
    s32 use_box;
    f32 falloff;
    union {
        s32 sound_id2;
        f32 ch_falloff; /* types 0 and 1: SndCh_SetFalloff; type 1 also jitters its play chance by it */
    };
    union {
        s32 ch2;
        f32 dir_power; /* type 0: SndCh_SetDirPower; type 1: how far away the random spots are */
    };
    s8 volume;
    s8 active;
    s16 type; /* SndEmitterType */
    Vec pos;
    Vec dir; /* type 0: SndCh_SetDir; type 1: where it last played */
    f32 box[3];
    u8 pad_4C[4];
} SndEmitter;

/* A sound-effect bank: its data in IOP memory and its place in sound RAM. */
typedef struct {
    u32 iop_addr;
    s32 unk_04;
    u32 spu_addr;
    u32 iop_size;
    s32 spu_size;
    s16 channel;
    s16 dma_index; /* se_bank_dma.iop_buf's buffer for the transfer (Se_TransferBank) */
    u8 pad_18[8];
} SeBank;

/* A sound-effect port: the bank bound to it and the driver channel it plays on. */
typedef struct {
    u32 iop_addr;
    u32 size;
    s32 bank;
    s32 channel;
} SePort;

/* SeVoice.state. */
typedef enum SeVoiceState {
    SE_VOICE_FREE = -1,
    SE_VOICE_ALLOCATED = 0, /* Se_SetVoiceParams queued the command */
    SE_VOICE_PLAYING = 1 /* Se_ParseVoiceMap found its status bit */
} SeVoiceState;

/* A sounding voice: its port and its bit in the driver's status word. */
typedef struct {
    s8 bit;
    s8 port;
    s8 state; /* SeVoiceState */
    u8 unk_3;
} SeVoice;

typedef struct {
    s32 id;
    s32 mode;
    s16 depth_l;
    s16 depth_r;
    s32 delay;
    s32 feedback;
    s16 unk_14;
    s16 unk_16;
    u8 pad_18[8];
} SeEffectAttr;

/* What Snd_Update sends for each channel (Se_SendVoiceParams). */
typedef struct {
    s32 volume;
    s32 pan;
    s32 unk_08;
    s32 pitch;
} SeVoiceParam;

/* A bank's SEEa record (Snd_LoadBank), the arguments of its Se_RegisterEffect call. */
typedef struct {
    s32 active;
    s32 mode;
    s16 depth_l;
    s16 depth_r;
    s32 delay;
    s32 feedback;
} SndEffectParams;

/* The sound system's state (snd_state). The arrays of eight are per sound group (four in
 * use: 0 the resident bank, 1 the map's, 2 the music, 3 the one Snd_RequestHandBank finds in a model). */
typedef struct {
    s8 bank[8]; /* the SeState.banks entry the group's bank is in, -1 when none */
    s8 port[8]; /* the SeState.ports entry it plays through, -1 when none */
    s8 unk_10[8];
    u8 unk_18;
    u8 bgm_volume; /* Snd_SetBgmVolume */
    u8 se_volume; /* Snd_SetSeVolume; scales every channel in Snd_Update */
    u8 pad_1B;
    u32 unk_1C;
    s32 spu_addr[8]; /* where the group's bank goes in sound RAM */
    Vec unk_40;
    s32 bank_area_id;
    u8 output_mode; /* Snd_SetOutputMode; 0 centres every pan */
    u8 port_volume_pending; /* Snd_QueuePortVolume: Snd_Update sends se_volume to the ports */
    u8 effect_pending; /* set when Snd_LoadBank registers settings, cleared once Snd_Update sent them */
    u8 bgm_bank_requested;
    s32 bank_area_group;
    s32 emitter_area_id;
    u8 bgm_playing;
    s8 bgm_fade_volume; /* what the music plays at; bgm_fading lowers it by 4 a frame */
    s8 bgm_fading;
    u8 pad_63[5];
    SndEffectParams effect_params;
    s32 effect; /* the Se_RegisterEffect handle of effect_params */
} SndState;

/* SndLoadCtl.flags: one per sound group. */
typedef union SndLoadFlags {
    u8 b;
    struct {
        u8 requested : 1; /* a load is queued */
        u8 header_registered : 1; /* the group's header was registered */
        u8 channels_stopped : 1; /* its channels were stopped */
        u8 unk_3 : 5;
    } f;
} SndLoadFlags;

/* The sound groups' load requests (snd_load), worked through by Snd_UpdateBankLoad. */
typedef struct {
    SndLoadFlags flags[4];
    s32 reset_pending; /* a load was cut off: Snd_UpdateBankLoad waits for the transfers first */
    s16 pending; /* some group has b0 set */
    s16 loading; /* the requested group's header is registered, its data loading */
    u8 pad_0C[4];
} SndLoadCtl;

/* A sound group's bank load (snd_bank_loads[group]): the step SndBank_LoadStep or
 * SndBank_TransferStep is at, the offset of the group's bank chunk in its source data, and flags
 * (b0: SndBank_ParseHeader has entered its sounds in the sound table). */
typedef union SndBankLoadFlags {
    u8 b;
    struct {
        u8 sounds_registered : 1; /* SndBank_ParseHeader entered its sounds in the table */
        u8 unk_1 : 7;
    } f;
} SndBankLoadFlags;

typedef struct {
    s32 state;
    s32 offset;
    s32 unk_08;
    SndBankLoadFlags flags;
    u8 pad_0D[3];
} SndBankLoad;

/* SndBankUpload.state. */
typedef enum SndUploadState {
    SND_UPLOAD_SETUP = 0,
    SND_UPLOAD_COPY = 1, /* copy the block or a piece of it into snd_upload_buf */
    SND_UPLOAD_TRANSFER = 2, /* Se_UploadBank/Port or Se_TransferBank */
    SND_UPLOAD_DONE = 3 /* the transfer, or one piece of it, finished */
} SndUploadState;

/* A bank block on its way to the IOP through snd_upload_buf (snd_upload), used
 * by SndBank_IopTransferA/B/C: offset into the block, step, size of this piece, bytes left. */
typedef struct {
    u32 offset;
    s32 state; /* SndUploadState */
    u32 size;
    u32 remaining;
} SndBankUpload;

/* Sound RAM allocation (se_spu_heap): Se_TransferBank places a bank at next and moves it
 * on; Se_Init and Se_SetSpuBase set start and next. iop_buf is the IOP buffer driver command 0xA00
 * returns, the destination of every upload. */
typedef struct {
    s32 unk_00;
    s32 start;
    s32 next;
    s32 iop_buf;
} SeSpuHeap;

/* The sound-effect output (se_output): Se_Init sends volume to the driver (0x400);
 * Se_Start sets enabled once (0x500), Se_Stop checks it. */
typedef struct {
    s32 volume;
    s16 unk_04;
    u16 enabled;
    u8 pad_08[8];
} SeOutput;

/* se_bank_upload_state and se_port_upload_state: Se_UploadBank and Se_UploadPort share these
   steps (allocate, wait, begin, wait). */
typedef enum SeUploadState {
    SE_UPLOAD_SETUP = 0, /* allocate or check the IOP buffer */
    SE_UPLOAD_WAIT_DMA = 1, /* the previous transfer */
    SE_UPLOAD_BEGIN = 2, /* Se_DmaBegin */
    SE_UPLOAD_WAIT_DONE = 3 /* this transfer */
} SeUploadState;

/* An upload to IOP memory in 0x4000-byte pieces (se_upload): Se_DmaBegin starts it,
 * Se_DmaStep sends each piece through the IOP buffer until remaining runs out. */
typedef struct {
    s32 iop_addr;
    s32 src;
    s32 remaining;
    s32 size_aligned;
    s32 size;
    s32 dma_id;
    s32 busy;
    s32 pad_1C;
} SeUpload;

/* The sound-effect system (se_state). effects[4] is the record sent to the driver. */
typedef struct {
    SeBank banks[16];
    SePort ports[8];
    SeVoice voices[64];
    SeEffectAttr effects[5];
    s8 voice_map[8][32]; /* voice index per port and status bit, or -1 */
} SeState;

/* A track Bgm_Play found: its sample data and size, unk_04 (from the track record), and the right
 * and left volumes it worked out from the bank's, entry's and record's volume and pan. */
typedef struct {
    u8 *data;
    s32 unk_04;
    s32 size;
    u16 vol_r;
    u16 vol_l;
} BgmTrack;

/* The BGM (bgm_state): dma_id is the transfer Bgm_DmaChunk started (0 when none),
 * volume what Bgm_SetVolume sent, state what Bgm_GetState returns. */
typedef struct {
    s32 unk_00;
    s32 dma_id;
    u16 volume[2];
    u8 state;
    u8 unk_0D;
    u8 unk_0E;
    u8 unk_0F;
    s32 unk_10;
    s32 unk_14;
    u8 pad_18[8];
} BgmState;

/* The map's sound stream load (map_se_load_state): MapSe_Request sets request (and forced),
 * MapSe_LoadTask moves it to id, reads the file through task (size bytes, copied so far) and sets
 * ready, which MapSe_IsReady returns. */
typedef struct {
    s32 request;
    s32 id;
    s32 forced;
    s32 ready;
    struct ResTask *task;
    u32 size;
    u32 copied;
    s32 pad_1C;
} MapSeLoad;

/* SeBankDma.state: the steps of one bank's transfer to sound RAM. */
typedef enum SeBankDmaState {
    SE_BANK_DMA_SETUP = 0, /* align the size, place the bank in sound RAM */
    SE_BANK_DMA_SET_CHUNK = 1, /* the SIF DMA size and destination */
    SE_BANK_DMA_WAIT_IOP_BUF = 2, /* SE_CMD_DMA_WAIT before the copy */
    SE_BANK_DMA_START = 3, /* sceSifSetDma */
    SE_BANK_DMA_WAIT_SIF = 4, /* sceSifDmaStat */
    SE_BANK_DMA_TRANSFER = 5, /* SE_CMD_TRANSFER into sound RAM */
    SE_BANK_DMA_WAIT_DRIVER = 6, /* SE_CMD_DMA_WAIT after the transfer */
    SE_BANK_DMA_DONE = 7,
    SE_BANK_DMA_DONE_B = 8 /* no writer: finished like 7 */
} SeBankDmaState;

/* Se_TransferBank's upload of a bank to sound RAM (se_bank_dma): the step it is at, the bytes
 * left, where the next piece goes, the IOP buffers it sends through, the piece size and the DMA. */
typedef struct {
    s32 state; /* SeBankDmaState */
    u32 remaining;
    u32 spu_addr;
    s32 iop_buf[2];
    u32 chunk;
    s32 dma_id;
    s32 pad_1C;
} SeBankDma;

/* The voice parameters Se_SendVoiceParams sends (se_voice_batch): up to 63 voices, one row each for the
 * two volumes, the voice and port, and the pitch. */
typedef struct {
    s16 param[4][63];
    s32 count;
    s32 pad_1FC;
} SeVoiceBatch;

/* The sound driver's status block (se_driver_status), copied from its reply by Se_ReadStatus; Se_GetFlag
 * returns unk_04. */
typedef struct {
    s32 unk_00;
    s32 unk_04;
    u8 pad_08[0x98];
} SeDriverStatus;

/* A music port (bgm_ports[4]): SndDrv_SetPortParam sets iop_addr / iop_size, Bgm_SetTrackParam
 * the rest; data_addr is the address Bgm_DmaChunk copies the port's data from. */
typedef struct {
    s32 iop_addr;
    s32 iop_size;
    s32 data_addr;
    s32 track_param;
    s32 track_size;
    u16 vol_r;
    u16 vol_l;
    u8 unk_18;
    u8 pad_19[7];
} BgmPort;
#endif
