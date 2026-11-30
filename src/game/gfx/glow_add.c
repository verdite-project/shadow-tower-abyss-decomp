#include "m2c.h"
typedef struct {
    f32 p[2][2][4];
    f32 c[4];
    union { s32 w; struct { u8 b0:1; u8 b1:1; u8 k:6; } f; } x50;
    f32 x54;
    f32 x58;
    s32 x5C;
} Obj;
void sceVu0CopyVector(f32 *, f32 *);
void memset(void *, s32, s32);
extern s32 gGlowInitBss_0030D184[];
extern s32 D_0030D188[];
/* one list of glow indices per kind */
typedef struct { u16 n; u16 l[0x40]; } GlowList;
extern GlowList gGlowInitBss_0030D588[];
extern Obj gTextColourBss_0030D9A0[];

s32 Glow_Add_0_0015DBF0(s32 kind, f32 *a, f32 *b, f32 r, f32 h) {
    f32 v80[4];
    f32 v70[4];
    Obj *o;
    s32 i;
    s32 idx;
    s32 n;

    idx = D_0030D188[--gGlowInitBss_0030D184[0]];
    o = &gTextColourBss_0030D9A0[idx];
    memset(o, 0, 0x60);
    sceVu0CopyVector(v80, a);
    sceVu0CopyVector(v70, b);
    v70[3] = h;
    v80[3] = -1.0f / (r * r);
    o->x54 = r;
    o->x58 = h;
    o->x50.w = 0;
    o->x50.f.b0 = 1;
    o->x50.f.k = kind;
    n = gGlowInitBss_0030D588[kind].n++;
    /* gGlowInitBss_0030D588[kind].l[n], summed slot offset first */
    *(u16 *)(n * 2 + ((s32)gGlowInitBss_0030D588[0].l + kind * (s32)sizeof(GlowList))) = idx;
    for (i = 0; i < 2; i++) {
        sceVu0CopyVector(o->p[i][0], v80);
        sceVu0CopyVector(o->p[i][1], v70);
    }
    sceVu0CopyVector(o->c, v80);
    return idx;
}

#ifdef NONMATCHING
#pragma explicit_zero_data on
#endif
