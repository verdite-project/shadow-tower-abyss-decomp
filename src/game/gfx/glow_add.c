#include "game/gfx_types.h"
#include "game/gfx.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
/* one list of glow indices per kind */
typedef struct {
    u16 n;
    u16 l[0x40];
} GlowList;

extern GlowList glow_init_bss_0030D588[];
extern TextColourSlot text_colour_bss_0030D9A0[];

s32 Glow_Add(s32 kind, f32 *a, f32 *b, f32 r, f32 h) {
    f32 v80[4];
    f32 v70[4];
    TextColourSlot *o;
    s32 i;
    s32 idx;
    s32 n;

    idx = D_0030D188[--glow_init_bss_0030D184[0]];
    o = &text_colour_bss_0030D9A0[idx];
    memset(o, 0, 0x60);
    sceVu0CopyVector(v80, a);
    sceVu0CopyVector(v70, b);
    v70[3] = h;
    v80[3] = -1.0f / (r * r);
    o->x54 = r;
    o->x58 = h;
    o->x50 = 0;
    o->b50_0 = 1;
    o->b50_2w6 = kind;
    n = glow_init_bss_0030D588[kind].n++;
    /* glow_init_bss_0030D588[kind].l[n], summed slot offset first */
    *(u16 *)(n * 2 + ((s32)glow_init_bss_0030D588[0].l + kind * (s32)sizeof(GlowList))) = idx;
    for (i = 0; i < 2; i++) {
        sceVu0CopyVector(o->x0f[i][0], v80);
        sceVu0CopyVector(o->x0f[i][1], v70);
    }
    sceVu0CopyVector(o->x40, v80);
    return idx;
}
