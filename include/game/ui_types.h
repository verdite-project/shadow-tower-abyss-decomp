/* Records several units share, merged from their views (tools/type_views.py merge);
 * a member is named by its offset until it is understood. */
#ifndef GAME_UI_TYPES_H
#define GAME_UI_TYPES_H

#include "common.h"

/* The 2D transform Ui_DrawSprite takes: a 2x2 matrix and a translation. */
typedef struct {
    f32 m[4];
    f32 x, y;
} UiXform;

/* A colour as a word, as bytes and as channels. */
typedef struct {
    union {
        u32 w;
        u8 b[4];
        Color c;
    };
} UiColor;

/* One string for Text_Render (TextParam_Init sets the defaults). */
typedef struct {
    f32 x;
    f32 y;
    u8 align : 3; /* 0 from x, 1 centred on x, 2 ending at x */
    u8 period_break : 1; /* newlines ignored, a line break after each U+3002 */
    u8 fixed_pitch : 1; /* every glyph advances by spacing alone */
    u8 pad09[3];
    s16 spacing; /* added to each glyph's advance */
    u16 wrap_width; /* a new line when the pen passes it; 0 = no wrapping */
    u16 len;
    u16 wide; /* 1: text is wide characters already, 0: Shift-JIS */
    f32 fade_time; /* glyph n's alpha is scaled by fade_rate * (fade_time - n * fade_delay) */
    f32 fade_rate;
    f32 fade_delay;
    f32 scale;
    f32 width_scale;
    void *text;
    u8 pad2C[4];
} TextParam;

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

/* One sprite of a layout element as Ui_DrawList hands it to the element's draw proc. */
typedef struct {
    Qword rect; /* 0x00 left, top, right, bottom, relative to x, y */
    Float4 uv; /* 0x10 */
    f32 unk_20; /* 0x20 1.0 */
    f32 unk_24; /* 0x24 1.0 */
    s32 tex; /* 0x28 */
    UiColor color; /* 0x2C the element's colour in the GS range */
    f32 x; /* 0x30 the element's position */
    f32 y;
    f32 left; /* 0x38 the rectangle's top left corner on the screen */
    f32 top;
} UiSpriteDraw;

/* A layout element's draw proc: Ui_DrawList calls it for each sprite with the element's id,
 * the sprite's mode and the caller's argument. */
typedef void UiDrawProc(UiSpriteDraw *s, s32 id, u32 mode, s32 arg);

/* A menu layout file as Menu_LoadLayout unpacks it. */
typedef struct {
    UiList *lists[16]; /* 0x000 */
    UiSpriteGroup groups[64]; /* 0x040 */
    u8 **file; /* 0x240 the layout file */
    s32 tex_file; /* 0x244 its texture archive */
    u32 list_count; /* 0x248 */
    s32 tex_size; /* 0x24C */
} MenuLayout;

/* An entry of a list animation as UiAnim_Bind hands it to the draw: the entry's key, the id of
 * the layout element UiAnim_Draw drew it as, and what the list's lookup returned for the key. */
typedef struct {
    s32 key;
    s32 id;
    void *data;
} UiAnimEntry;

/* A key of a list animation: an entry at position t is drawn as layout element id. */
typedef struct {
    f32 t;
    s32 id;
} UiAnimKey;

/* How a list animation draws an entry (UiAnim_Draw): a layout element moved between the
 * elements its keys name. */
typedef struct {
    s32 layout; /* 0x00 menu layout */
    s32 list; /* 0x04 the layout's list */
    s32 elem; /* 0x08 the list's element that is drawn */
    UiAnimKey *keys; /* 0x0C */
    s32 key_count; /* 0x10 */
    f32 t; /* 0x14 the entry's position */
    UiAnimEntry *entry; /* 0x18 */
    UiDrawProc *proc; /* 0x1C UiProc_DrawText when 0 */
} UiAnimDraw;

/* The entries of a list animation and its position. */
typedef struct UiAnimList {
    s32 *keys; /* 0x00 the entries' keys */
    s32 count; /* 0x04 */
    f32 pos; /* 0x08 the list's position */
    void *(*lookup)(s32 key); /* 0x0C an entry whose lookup returns 0 is not drawn */
    s32 (*elem_of)(s32 key); /* 0x10 the element an entry is drawn with */
    void (*step)(s32 i); /* 0x14 moves the position, instead of UiAnim_Step */
    void (*place)(s32 i, UiAnimDraw *d, struct UiAnimList *l); /* 0x18 sets entry i's t */
    s32 unk_1C;
} UiAnimList;

typedef struct {
    u8 visible : 1; /* UiAnim_UpdateAll moves and draws only these */
    u8 direct : 1; /* move to the target without wrapping round */
    u8 state : 4; /* UiAnim_Step */
    u8 unk_6 : 2;
} UiAnimFlags;

/* A list animation: a list of entries drawn as layout elements that scroll to a target
 * position (ui_anims). */
typedef struct {
    UiAnimDraw draw; /* 0x00 */
    UiAnimList list; /* 0x20 */
    f32 target; /* 0x40 the position list.pos moves to */
    f32 delta; /* 0x44 how far it moves in a frame */
    UiAnimFlags flags; /* 0x48 */
    u8 pad_49[3];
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
