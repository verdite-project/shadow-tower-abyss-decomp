/* Records several units share, merged from their views (tools/type_views.py merge);
 * a member is named by its offset until it is understood. */
#ifndef GAME_SOUND_TYPES_H
#define GAME_SOUND_TYPES_H

#include "common.h"

/* Sound channel (sound_bank_load_bss_0022CBC0, 63 of them). */
typedef struct {
    s8 x0;
    s8 x1;
    s8 x2;
    s8 x3;
    s16 x4;
    s16 x6;
    s16 x8;
    s16 xA;
    s16 xC;
    s8 xE;
    s8 xF;
    Vec x10;
    s32 x20;
    f32 x24;
    f32 x28;
    f32 x2C;
    s32 x30;
    s32 *x34;
    s32 x38;
    s16 x3C;
    s16 x3E;
    s32 x40;
    union { /* 0x044 */
        s32 x44;
        f32 x44f;
    };
    u8 pad48[0x8];
    Vec x50;
    union { /* 0x060 */
        s32 x60;
        f32 x60f;
    };
    union { /* 0x064 */
        s32 x64;
        f32 x64f;
    };
    union { /* 0x068 */
        s32 x68;
        f32 x68f;
    };
    union { /* 0x06c */
        s8 x6C;
        u8 x6Cb;
    };
    s8 x6D;
    s8 x6E;
    u8 pad6F[0x11];
} SndCh;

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
