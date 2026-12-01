/* Records several units share, merged from their views (tools/type_views.py merge);
 * a member is named by its offset until it is understood. */
#ifndef GAME_SOUND_TYPES_H
#define GAME_SOUND_TYPES_H

#include "common.h"

/* A sound-effect channel: snd_ch_0022CBC0 holds 63 of them and, last, the request record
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
    s8 state;
    s8 looped;
    Vec pos;
    f32 *attach_pos;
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
    s8 saved_state;
    s8 fade;
    u8 pad_6F[0x11];
} SndCh;

/* An entry of the sound table (sound_bank_load_bss_00222BC0, indexed by sound id, -1 when no
 * bank defines it), copied from a bank's header by SndBank_ParseHeader. Snd_StartRequest gives a
 * channel unk_00 and unk_01 (Se_SetVoiceParams' bank indices), the group (its port and the
 * stream flag), loop and the pitch offset. */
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

/* A sound source in a map area's se chunk (MapObjArea.se, se_count of them). */
typedef struct {
    f32 pos[4]; /* w: the emitter's radius */
    f32 unk_10[4];
    u16 sound_id;
    u16 type;
    f32 falloff;
    f32 unk_28;
    s32 unk_2C;
    u8 volume;
    u8 use_box;
    u16 sound_id2;
    f32 size[3];
} MapSeSource;

/* A map sound emitter (snd_emit_0026F0D0, 64 of them), spawned from the area's se records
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
        f32 unk_14;
    };
    union {
        s32 ch2;
        f32 unk_18;
    };
    s8 volume;
    s8 active;
    s16 type;
    f32 pos[4];
    f32 unk_30[4];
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
    s16 unk_14;
    s16 unk_16;
    u8 pad_18[8];
} SeBank;

/* A sound-effect port: the bank bound to it and the driver channel it plays on. */
typedef struct {
    u32 iop_addr;
    u32 size;
    s32 bank;
    s32 channel;
} SePort;

/* A sounding voice: its port and its bit in the driver's status word. */
typedef struct {
    s8 bit;
    s8 port;
    s8 state;
    u8 unk_3;
} SeVoice;

typedef struct {
    s32 id;
    s32 unk_04;
    s16 unk_08;
    s16 unk_0A;
    s32 unk_0C;
    s32 unk_10;
    s16 unk_14;
    s16 unk_16;
    u8 pad_18[8];
} SeSfx;

/* What Snd_Update sends for each channel (Se_SendVoiceParams). */
typedef struct {
    s32 volume;
    s32 pan;
    s32 unk_08;
    s32 pitch;
} SeVoiceParam;

/* Sound RAM allocation (se_dma_bss_004BAA20): Se_TransferBank places a bank at next and moves it
 * on; Se_Init and Se_SetSpuBase set start and next. iop_buf is the IOP buffer driver command 0xA00
 * returns, the destination of every upload. */
typedef struct {
    s32 unk_00;
    s32 start;
    s32 next;
    s32 iop_buf;
} SeSpuHeap;

/* The sound-effect output (se_dma_bss_004BAA30): Se_Init sends volume to the driver (0x400);
 * Se_Start sets enabled once (0x500), Se_Stop checks it. */
typedef struct {
    s32 volume;
    s16 unk_04;
    u16 enabled;
    u8 pad_08[8];
} SeOutput;

/* An upload to IOP memory in 0x4000-byte pieces (se_dma_bss_004BAA40): Se_DmaBegin starts it,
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

/* The sound-effect system (se_state_004BA500). sfx[4] is the record sent to the driver. */
typedef struct {
    SeBank banks[16];
    SePort ports[8];
    SeVoice voices[64];
    SeSfx sfx[5];
    s8 voice_map[8][32]; /* voice index per port and status bit, or -1 */
} SeState;

/* Streamed music (bgm_bss_004B9FA0). */
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 xC;
    u8 xD;
    u8 xE;
    u8 xF;
    s32 x10;
    s32 x14;
} BgmState;
#endif
