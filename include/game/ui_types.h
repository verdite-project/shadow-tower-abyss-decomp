/* Records several units share, merged from their views (tools/type_views.py merge);
 * a member is named by its offset until it is understood. */
#ifndef GAME_UI_TYPES_H
#define GAME_UI_TYPES_H

#include "common.h"

/* Ui_DrawSprite's texture and size. */
typedef struct {
    union { /* 0x000 */
        f32 x0[4];
        struct {
            u64 x0p;
            u64 x8;
        };
    };
    f32 x10;
    f32 x14;
} SpriteRect;

/* One sprite of a Ui_DrawList list. */
typedef struct {
    union { /* 0x000 */
        u32 x0;
        s32 x0i;
    };
    s32 x4;
    s32 x8;
    f32 xC;
    f32 x10;
    f32 x14;
    f32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
    s32 x28;
    f32 x2C;
    f32 x30;
    f32 x34;
    f32 x38;
    union { /* 0x03c */
        u32 x3C;
        u8 x3Cb[4];
        struct {
            u8 x3Cb_;
            u8 x3D;
            u8 x3E;
            u8 x3F;
        };
    };
} UiElem;

/* A colour as bytes and as a word. */
typedef struct {
    union { /* 0x000 */
        u32 x0;
        u8 x0b[4];
        s8 x0c[4];
        struct {
            u8 x0b_;
            u8 x1;
            u8 x2;
            u8 x3;
        };
    };
} UiColor;

/* A menu animation (ui_gauge_bss_00486990). */
typedef struct {
    union { /* 0x000 */
        s8 x0[0x4c];
        struct {
            u8 q1_0[0x10];
            s32 x10;
            u8 q3_14[0x14];
            f32 x28;
            u8 q5_2C[0x14];
            f32 x40;
            f32 x44;
            u8 x48;
            s8 x49[3];
        };
        struct {
            u8 qA_0[0x48];
            struct {
                u8 b48_0 : 1;
                u8 b48_1 : 1;
                u8 b48_2w4 : 4;
                u8 b48_6w2 : 2;
            };
        };
    };
} UiAnim;

/* A compass marker (hud_marker_bss_004B4BE0). */
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    f32 xC;
    f32 x10;
    f32 x14;
    f32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
    u8 x28[4];
} HudMarkerSlot;

/* What Ui_DrawList draws. */
typedef struct {
    u32 n;
    UiElem *items;
} UiList;
#endif
