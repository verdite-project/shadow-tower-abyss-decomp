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

/* A colour as a word, as bytes and as channels. */
typedef struct {
    union {
        u32 w;
        u8 b[4];
        Color c;
    };
} UiColor;

/* One sprite of a layout group: the part of a texture drawn into a rectangle. */
typedef struct {
    s32 mode; /* 0x00 Ui_DrawSprite's mode; Ui_DrawList passes it to the proc */
    s32 tex; /* 0x04 Tex_Find(hash) */
    u64 hash; /* 0x08 */
    f32 rect[4]; /* 0x10 left, top, right, bottom */
    Float4 uv; /* 0x20 */
} UiSprite;

/* The sprites a layout element draws. */
typedef struct {
    u32 count;
    UiSprite *sprites;
} UiSpriteGroup;

/* One element of a layout list: a sprite group placed on the screen. */
typedef struct {
    u32 group; /* 0x00 index into the layout's groups */
    s32 id; /* 0x04 Ui_DrawList passes it to the proc */
    s32 unk_8;
    f32 ofs_x; /* 0x0C added to the scaled sprite rectangle */
    f32 ofs_y;
    f32 scale_x; /* 0x14 */
    f32 scale_y;
    s32 unk_1C;
    s32 unk_20;
    f32 angle; /* 0x24 */
    s32 unk_28;
    f32 x; /* 0x2C the rotated rectangle is moved here */
    f32 y;
    f32 zoom_x; /* 0x34 a second scale, the one the game code sets */
    f32 zoom_y;
    UiColor color; /* 0x3C */
} UiElem;

/* A list of layout elements (what Ui_DrawList draws). */
typedef struct {
    u32 count;
    UiElem *elems;
} UiList;

/* A menu layout file as Menu_LoadLayout unpacks it. */
typedef struct {
    UiList *lists[16]; /* 0x000 */
    UiSpriteGroup groups[64]; /* 0x040 */
    u8 **file; /* 0x240 the layout file */
    s32 tex_file; /* 0x244 its texture archive */
    u32 list_count; /* 0x248 */
    s32 tex_size; /* 0x24C */
} MenuLayout;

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
#endif
