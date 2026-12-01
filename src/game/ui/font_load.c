#include "game/data.h"
#include "game/ui.h"
#include "game/ee.h"

typedef struct {
    u8 pad[0x14];
    s32 x14;
    s32 x18;
} Hdr;

extern Hdr *font_load_sbss_002020C8;
extern s32 font_load_bss_0048D350[0x4];

typedef struct {
    u8 m : 3;
    u8 b3 : 1;
    u8 b4 : 1;
} BF;

typedef struct {
    f32 x0;
    f32 x4;
    BF x8;
    u8 pad9[3];
    s16 xC;
    u16 xE;
    u16 x10;
    u16 x12;
    f32 x14;
    f32 x18;
    f32 x1C;
    f32 x20;
    f32 x24;
    u16 *x28;
} T;

typedef struct {
    f32 x0, x4, x8, xC;
    u16 x10;
    u16 x12;
    u16 x14;
    u16 x16;
} R;

typedef struct {
    GsTex0 *n;
    f32 f[4];
    s16 h[4];
    Word1b col;
} E;

extern E menu_draw_bss_0048DB60[];
extern u16 text_render_bss_0048D360[0x400];
extern s32 font_load_bss_0048D354[];
extern s32 font_load_bss_0048D358[];
extern Hdr **font_load_sbss_002020CC;

void Arc_LoadFile(s32, s8 *, s8 ***, u32 *);
s32 Tex_HashName(const void *);
s32 Tex_Find(s32, s32);
R *Font_FindGlyph(s32, u16);

u8 equip_draw_bss_00496B60[0x1000];
u8 equip_draw_bss_00495B60[0x1000];
E menu_draw_bss_0048DB60[0x8000 / sizeof(E)];
/* .rodata */

/* .bss */
u16 text_render_bss_0048D360[0x400];
s32 font_load_bss_0048D350[0x4];
s32 font_load_sbss_002020D0;
Hdr **font_load_sbss_002020CC;
Hdr *font_load_sbss_002020C8;
s32 font_load_sbss_002020C4;
s32 menu_draw_sbss_002020C0;

/* The glyph's texel size (du, dv) is finished before the entry is written:
 * du = tw * (r->x8 - u0) - 0.5f as one expression, ahead of the e->n /
 * e->f[] stores. Kept as separate subtract / multiply / bias steps at the
 * e->h[] stores, the 22.0f and 0.5f constants and the du/dv/tw registers
 * come out in each other's places. */

s32 Text_Render(T *t, Word1b col) {
    f32 x;
    f32 y;
    s32 ret;
    s32 n;
    u16 c;
    u16 *s;
    u32 cc;
    u8 a;
    R *r;
    f32 f;
    GsTex0 *g;
    E *e;

    y = x = 0.0f;
    ret = 0;
    n = 0;
    s = 0;
    if (t->x10 == 0) {
        return 0;
    }
    if (t->x28 == 0) {
        return 0;
    }
    switch (t->x12) {
    case 0:
        Sjis_ToWide((u16 *)(text_render_bss_0048D360), (s32)(0x800), (u8 *)(t->x28), t->x10);
        s = text_render_bss_0048D360;
        break;
    case 1:
        s = t->x28;
        break;
    }
    c = 0xFFFF;
    switch (t->x8.m) {
    case 0:
        x = 4.0f;
        break;
    case 1:
        x = 4.0f - 0.5f * Text_MeasureWidth(s, t->xC, t->x20, t->x24);
        break;
    case 2:
        x = 4.0f - Text_MeasureWidth(s, t->xC, t->x20, t->x24);
        break;
    }
    while (c) {
        a = col.c.a;
        s = Text_ParseEscape((u16 *)(s), (u8 *)(&col));
        c = *s;
        f = t->x18 * (t->x14 - (f32)n * t->x1C);
        if (!(f <= 1.0f)) {
            f = 1.0f;
        }
        if (f < 0.0f) {
            f = 0.0f;
        }
        col.c.a = u2fScale(col.c.a, f);
        if (col.c.a >= 0x80) {
            ret = 1;
        } else {
            ret = 0;
        }
        if (t->x8.b3 == 0) {
            cc = (u16)c;
            if (cc == 10) {
                switch (t->x8.m) {
                case 0:
                    x = 4.0f;
                    break;
                case 1:
                    x = 4.0f - 0.5f * Text_MeasureWidth(s + 1, t->xC, t->x20, t->x24);
                    break;
                case 2:
                    x = 4.0f - Text_MeasureWidth(s + 1, t->xC, t->x20, t->x24);
                    break;
                }
                y += 24.0f * t->x20;
                goto next;
            }
        } else {
            cc = (u16)c;
            if (cc == 10) {
                goto next;
            }
        }
        if (t->xE != 0 && !(x <= u2f(t->xE))) {
            switch (t->x8.m) {
            case 0:
                x = 4.0f;
                break;
            case 1:
                x = 4.0f - 0.5f * Text_MeasureWidth(s, t->xC, t->x20, t->x24);
                break;
            case 2:
                x = 4.0f - Text_MeasureWidth(s, t->xC, t->x20, t->x24);
                break;
            }
            y += 24.0f * t->x20;
        }
        if (cc != 0) {
            n++;
            r = Font_FindGlyph((s32)font_load_sbss_002020C8, c);
            if (r == 0) {
                r = Font_FindGlyph((s32)font_load_sbss_002020C8, 0xFF1F);
            }
            if (r != 0) {
                Vec v = { 0 };
                f32 u0, v0, th, tw, du, dv;

                v.x = t->x0 + x;
                v.y = t->x4 + y;
                v.z = t->x0 + x +
                      (text_render_sdata_00201CEC / 22.0f) * (t->x24 * u2fScale(r->x12, t->x20));
                v.w = t->x4 + y + text_render_sdata_00201CEC * t->x20;
                g = (GsTex0 *)font_load_bss_0048D350[r->x16];
                u0 = r->x0;
                v0 = r->x4;
                th = 1 << g->th;
                e = &menu_draw_bss_0048DB60[menu_draw_sbss_002020C0];
                tw = 1 << g->tw;
                du = tw * (r->x8 - u0) - 0.5f;
                dv = th * (r->xC - v0) - 0.5f;
                e->n = g;
                e->f[0] = v.x;
                e->f[1] = v.y;
                e->f[2] = v.z;
                e->f[3] = v.w;
                e->h[0] = u0 * tw;
                e->h[1] = v0 * th;
                e->h[2] = du;
                e->h[3] = dv;
                e->col.w = col.w;
                menu_draw_sbss_002020C0++;
                if (t->x8.b4) {
                    x += (f32)t->xC;
                } else {
                    x += (f32)(t->xC + 2) +
                         (text_render_sdata_00201CEC / 22.0f) * (t->x24 * u2fScale(r->x14, t->x20));
                }
            }
            col.c.a = a;
            if (t->x8.b3 && cc == 0x3002) {
                switch (t->x8.m) {
                case 0:
                    x = 4.0f;
                    break;
                case 1:
                    x = 4.0f - 0.5f * Text_MeasureWidth(s, t->xC, t->x20, t->x24);
                    break;
                case 2:
                    x = 4.0f - Text_MeasureWidth(s, t->xC, t->x20, t->x24);
                    break;
                }
                y += 24.0f * t->x20;
            }
        }
next:
        s++;
    }
    return ret;
}

void Font_Load(void *a0_in) {
    s32 a0 = (s32)a0_in;
    s32 x;

    font_load_sbss_002020C4 = a0;
    Arc_LoadFile(0x84A34CE9, (s8 *)(a0), (s8 ***)(&font_load_sbss_002020D0), (u32 *)(&x));
    Arc_LoadFile(0x84A23D27, (s8 *)(a0), (s8 ***)(&font_load_sbss_002020CC), (u32 *)(&x));
    font_load_bss_0048D350[0] = Tex_Find(Tex_HashName("sta_font_00"), font_load_sbss_002020D0);
    font_load_bss_0048D354[0] = Tex_Find(Tex_HashName("sta_font_01"), font_load_sbss_002020D0);
    font_load_bss_0048D358[0] = Tex_Find(Tex_HashName("sta_font_02"), font_load_sbss_002020D0);
    font_load_sbss_002020C8 = *font_load_sbss_002020CC;
    font_load_sbss_002020C8->x14 =
            (s32)((u8 *)font_load_sbss_002020C8 + font_load_sbss_002020C8->x14);
    font_load_sbss_002020C8->x18 =
            (s32)((u8 *)font_load_sbss_002020C8 + font_load_sbss_002020C8->x18);
}

f32 text_render_sdata_00201CEC = 22.0f;
