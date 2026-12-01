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

/* vram_blocks_0047F0C0. */
typedef struct {
    s16 x0;
    s16 x2;
    s16 x4;
    s16 x6;
    union { /* 0x008 */
        u16 x8;
        s16 x8h;
    };
    union { /* 0x00a */
        u16 xA;
        s16 xAh;
    };
    s8 *xC;
} VramBlk;

/* texture_hash_bss_004800C0. */
typedef struct {
    u8 pad0[0x10];
    union { /* 0x010 */
        s8 **x10;
        s32 **x10p;
    };
    u8 pad14[0x8];
    s16 x1C;
    s16 x1E;
    union { /* 0x020 */
        u16 x20;
        s16 x20h;
    };
    s16 x22;
    s32 x24;
    union { /* 0x028 */
        struct {
            u8 b28_0w3 : 3;
            u8 : 5;
        };
        struct {
            u8 b28_0w3_ : 3;
            u8 b28_3w5 : 5;
        };
    };
    u8 pad29[0x7];
} TexHashNode;
#endif
