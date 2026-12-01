/* Records several units share, merged from their views (tools/type_views.py merge);
 * a member is named by its offset until it is understood. */
#ifndef GAME_GFX_TYPES_H
#define GAME_GFX_TYPES_H

#include "common.h"

/* glow_fx_slots_004BAC50. */
typedef struct {
    s32 x0;
    union { /* 0x004 */
        s8 x4[0x3c];
        struct {
            s32 x4i;
            s32 x8;
            s32 xC;
            s8 x10[0x20];
            f32 x30;
            f32 x34;
            s8 x38[8];
        };
        struct {
            f32 x4f;
            f32 x8f;
            u8 qB_C[0x4];
            u8 x10b[0x10];
            u8 x20[0x10];
        };
    };
} GlowFxSlot;

/* text_colour_bss_0030D9A0. */
typedef struct {
    union { /* 0x000 */
        s8 x0[0x60];
        struct {
            f32 x0f[2][2][4];
            f32 x40[4];
            s32 x50;
            f32 x54;
            f32 x58;
            s32 x5C;
        };
        struct {
            u8 q7_0[0x4c];
            f32 x4C;
            struct {
                u8 b50_0 : 1;
                u8 : 7;
            };
        };
        struct {
            u8 qA_0[0x50];
            struct {
                u8 b50_0_ : 1;
                u8 b50_1 : 1;
                u8 b50_2w6 : 6;
            };
        };
    };
} TextColourSlot;
#endif
