#include "game/texture.h"
#include "game/core.h"
#include "m2c.h"
#include "game/gfx.h"
#include "game/data.h"
#include "sdk/string.h"
#include "sdk/math.h"

typedef union {
    u64 d[2];
    u128 q;
} T_TexAnim_InitTables;

typedef struct {
    s32 x0, x4, x8, xC, x10, x14, x18, x1C;
    s32 x20, x24, x28, x2C, x30, x34, x38, x3C, x40;
    s32 x44;
    s32 x48;
    struct {
        u8 b0 : 1;
        u8 b1 : 1;
        u8 b2 : 1;
        u8 b3 : 5;
    } f4C;
    u8 pad4D[3];
} Buf;

extern s32 model_draw_sbss_00201F48;
extern s32 model_emit_sbss_00202008;
extern T_TexAnim_InitTables model_emit_bss_0042D8C0[][2];
extern T_TexAnim_InitTables model_emit_bss_0042DDC0[][2];
extern TexAnimState texture_anim_bss_00437DC0;

#define SET_PRIM(prim, iip, tme, fge, abe, aa1, fst, ctxt, fix)                                    \
    ((u64)(prim) | ((u64)(iip) << 3) | ((u64)(tme) << 4) | ((u64)(fge) << 5) | ((u64)(abe) << 6) | \
            ((u64)(aa1) << 7) | ((u64)(fst) << 8) | ((u64)(ctxt) << 9) | ((u64)(fix) << 10))
#define SET_TAG(nloop, eop, pre, prim, flg, nreg)                                   \
    ((u64)(nloop) | ((u64)(eop) << 15) | ((u64)(pre) << 46) | ((u64)(prim) << 47) | \
            ((u64)(flg) << 58) | ((u64)(nreg) << 60))

void TexAnim_InitTables(void) {
    T_TexAnim_InitTables t;
    s32 i;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 aa1;
    s32 abe;
    u32 prim;

    if (texture_anim_sbss_00201FEC == 0) {
        t.d[1] = 0x412;
        for (i = 0; i < 40; i++) {
            for (a = 0; a < 2; a++) {
                for (b = 0; b < 2; b++) {
                    for (c = 0; c < 2; c++) {
                        for (d = 0; d < 2; d++) {
                            for (e = 0; e < 2; e++) {
                                aa1 = e;
                                abe = d;
                                if (d) {
                                    aa1 = 0;
                                }
                                if (aa1) {
                                    abe = 1;
                                }
                                prim = SET_PRIM(4, a, b, c, abe, aa1, 0, 0, 0);
                                t.d[0] = SET_TAG(i, 1, 1, prim, 0, 3);
                                model_emit_bss_0042DDC0[(i << 5) | (a << 4) | (b << 3) | (c << 2) |
                                                        (d << 1) | e][0] = t;
                                prim = SET_PRIM(5, a, b, c, abe, aa1, 0, 0, 0);
                                t.d[0] = SET_TAG(i, 1, 1, prim, 0, 3);
                                model_emit_bss_0042DDC0[(i << 5) | (a << 4) | (b << 3) | (c << 2) |
                                                        (d << 1) | e][1] = t;
                            }
                        }
                    }
                }
            }
            t.d[0] = SET_TAG(i, 1, 1, 0x25C, 0, 3);
            model_emit_bss_0042D8C0[i][0] = t;
            t.d[0] = SET_TAG(i, 1, 1, 0x25D, 0, 3);
            model_emit_bss_0042D8C0[i][1] = t;
        }
        texture_anim_sbss_00201FEC = 1;
        model_emit_sbss_00202008 = model_draw_sbss_00201F48;
    }
}

void TexAnim_DrawFrame(TexAnim *t, s32 flag, TexAnimFrame *m, TexAnimLayer *p) {
    Buf b;
    s32 im;
    f32 sx, sy, ox, oy;
    f32 c0, c1, c2, c3;
    f32 u0, u1, x0, x1;
    s32 i, j, i1m;
    u64 al;
    u64 fog;

    fog = m->pabe;
    memset(&b, 0, 0x50);
    b.f4C.b0 = 1;
    b.f4C.b1 = 1;
    al = (u64)m->alpha.a | ((u64)m->alpha.b << 2) | ((u64)m->alpha.c << 4) |
         ((u64)m->alpha.d << 6) | ((u64)m->alpha_fix << 32);
    if (flag == 0) {
        b.f4C.b2 = 0;
    } else {
        b.f4C.b2 = 1;
    }
    GsPkt_BeginAD();
    GsPkt_SetReg(0x42, al);
    GsPkt_SetReg(0x49, fog);
    GsPkt_Flush();
    Tex_BindFlush(p->texture);
    b.x44 = m->color;
    if (p->wave != 0) {
        sx = u2f(t->width) / 4.0f;
        sy = u2f(t->height) / 4.0f;
        ox = p->size_u / 4.0f;
        oy = p->size_v / 4.0f;
        for (i = 0; i < 4; i++) {
            j = 0;
            im = i % 4;
            i1m = (i + 1) % 4;
            u0 = sx * i;
            x0 = ox * i;
            u1 = sx * (i + 1);
            x1 = ox * (i + 1);
            for (; j < 4; j++) {
                c0 = sinf(WRAP(p->phase_u + im));
                c1 = sinf(WRAP(p->phase_v + j % 4));
                c2 = sinf(WRAP(p->phase_u + i1m));
                c3 = sinf(WRAP(p->phase_v + (j + 1) % 4));
                c0 *= c0;
                c2 *= c2;
                c1 *= c1;
                c3 *= c3;
                c0 *= m->wave_u;
                c2 *= m->wave_u;
                c1 *= m->wave_v;
                c3 *= m->wave_v;
                b.x0 = (s32)((0x800 - (s32)((u32)t->width >> 1)) + u0) << 4;
                b.x4 = (s32)((0x800 - (s32)((u32)t->height >> 1)) + sy * j) << 4;
                b.x8 = 0;
                b.x10 = (s32)((0x800 - (s32)((u32)t->width >> 1)) + u1) << 4;
                b.x14 = (s32)((0x800 - (s32)((u32)t->height >> 1)) + sy * (j + 1)) << 4;
                b.x18 = 0;
                b.x20 = c0 + (p->u + x0);
                b.x24 = c1 + (p->v + oy * j);
                b.x30 = c2 + (p->u + x1);
                b.x34 = c3 + (p->v + oy * (j + 1));
                Draw_Sprite(&b);
            }
        }
    } else {
        b.x0 = (0x800 - (s32)((u32)t->width >> 1)) << 4;
        b.x4 = (0x800 - (s32)((u32)t->height >> 1)) << 4;
        b.x8 = 0;
        b.x10 = ((s32)((u32)t->width >> 1) + 0x800) << 4;
        b.x14 = ((s32)((u32)t->height >> 1) + 0x800) << 4;
        b.x18 = 0;
        b.x20 = p->u;
        b.x24 = p->v;
        b.x30 = p->u + p->size_u;
        b.x34 = p->v + p->size_v;
        Draw_Sprite(&b);
    }
}

void TexAnim_Draw(TexAnim *a0) {
    u32 w = a0->width;
    u32 h = a0->height;
    u64 v = (s64)(s32)((u32)(a0->texture->tex0.TBP0) >> 5) | ((s64)(s32)((u32)w >> 6) << 16);
    u32 i;

    GsPkt_BeginAD();
    GsPkt_SetReg(0x4C, v);
    GsPkt_SetReg(0x40, ((s64)(s32)((u16)w - 1) << 16) | ((s64)(s32)((u16)h - 1) << 48));
    GsPkt_SetReg(0x18,
            (s32)((0x800 - (w >> 1)) << 4) | ((s64)(s32)((0x800 - ((u32)(u16)h >> 1)) << 4) << 32));
    GsPkt_SetReg(8, 0);
    GsPkt_SetReg(0x47, 0x31001);
    GsPkt_Flush();
    for (i = 0; i < a0->count; i++) {
        TexAnim_DrawFrame(a0, i, &a0->frames[i], &a0->layers[i]);
    }
}

static inline f32 mu(s32 x, f32 k) {
    f32 f = x;

    return f * k;
}

void TexAnim_Update(void) {
    TexAnimFrame *a;
    s32 k;
    u32 i;
    TexAnimLayer *b;
    TexAnim *t;
    f32 *p;
    f32 fw, fh;

    for (k = 0; k < 4; k++) {
        t = &texture_anim_bss_00437DC0.anims[k];
        for (i = 0; i < t->count; i++) {
            a = &t->frames[i];
            b = &t->layers[i];
            p = &b->u;
            fw = b->width << 4;
            fh = b->height << 4;
            b->u += a->step_u * b->scroll_u;
            b->v += a->step_v * b->scroll_v;
            b->phase_u += 0.05f + 0.0005f * a->wave_speed;
            b->phase_v += 0.05f + 0.0005f * a->wave_speed;
            if (p[0] > fw) {
                p[0] = p[0] - mu((s32)(p[0] / fw), fw);
            }
            if (p[1] > fh) {
                p[1] = p[1] - mu((s32)(p[1] / fh), fh);
            }
            if (p[0] < 0.0f) {
                p[0] = p[0] - mu((s32)(p[0] / fw) - 1, fw);
            }
            if (p[1] < 0.0f) {
                p[1] = p[1] - mu((s32)(p[1] / fh) - 1, fh);
            }
        }
    }
}

void TexAnim_Build(TexAnim *arg0, s32 arg1) {
    TexAnimLayer *b;
    TexAnimFrame *a;
    u32 i;

    for (i = 0; i < arg0->count; i++) {
        a = &arg0->frames[i];
        b = &arg0->layers[i];
        if (arg1 != 0) {
            b->texture = Tex_Find(a->hash, arg0->file);
            b->height = 1 << b->texture->tex0.TH;
            b->width = 1 << b->texture->tex0.TW;
        }
        b->u = 16.0f * (a->u * (f32)b->width);
        b->v = 16.0f * (a->v * (f32)b->height);
        b->scroll_u = 1.0f;
        b->scroll_v = 1.0f;
        b->phase_u = 0.0f;
        b->phase_v = 0.0f;
        b->size_u = 16.0f * ((f32)b->width * a->size_u);
        b->size_v = 16.0f * ((f32)b->height * a->size_v);
        b->wave = 0;
        if (a->wave_u != 0 || a->wave_v != 0) {
            b->wave = 1;
        }
        if (i == 0) {
            Texture *t = b->texture;
            s32 h = 1 << t->tex0.TH;
            s32 w = 1 << t->tex0.TW;

            arg0->width = w;
            arg0->height = h;
            arg0->tex0 = b->texture->tex0;
            arg0->tex0.PSM = 0;
            arg0->tex0.CBP = 0;
            arg0->tex1 = b->texture->tex1;
            arg0->size = (w * h * 4 + 0xFF) / 256;
        }
    }
}

static inline TexAnim *find_TexAnim_SetScroll(s32 id) {
    s32 i;
    TexAnim *e;

    for (i = 0; i < 4; i++) {
        e = &texture_anim_bss_00437DC0.anims[i];
        if (e->id == id) {
            return e;
        }
    }
    return NULL;
}

void TexAnim_SetScroll(s32 id, s32 k, f32 x, f32 y) {
    TexAnim *s;

    if (k < 0 || k >= 8) {
        return;
    }
    s = find_TexAnim_SetScroll(id);
    if (s != NULL) {
        s->layers[k].scroll_u = x;
        s->layers[k].scroll_v = y;
    }
}

static inline TexAnim *find_TexAnim_GetFrame(s32 id) {
    s32 i;
    TexAnim *e;

    for (i = 0; i < 4; i++) {
        e = &texture_anim_bss_00437DC0.anims[i];
        if (e->id == id) {
            return e;
        }
    }
    return NULL;
}

Texture *TexAnim_GetFrame(s32 id) {
    TexAnim *s = find_TexAnim_GetFrame(id);

    return s ? s->texture : NULL;
}

static inline TexAnim *find_TexAnim_Release(s32 a0, MemPoolBlock *a1) {
    s32 i;

    for (i = 0; i < 4; i++) {
        TexAnim *e = &texture_anim_bss_00437DC0.anims[i];

        if (a1 != 0) {
            if (e->id == a0 && e->file == a1) {
                return e;
            }
        } else {
            if (e->id == a0) {
                return e;
            }
        }
    }
    return NULL;
}

void TexAnim_Release(s32 id, MemPoolBlock *file) {
    TexAnim *e = find_TexAnim_Release(id, file);
    u32 i;

    if (e->ref >= 2) {
        e->ref--;
        return;
    }
    if (e->ref == 1) {
        texture_anim_bss_00437DC0.count--;
        e->ref = 0;
        e->id = -1;
        for (i = 0; i < e->count; i++) {
            if (e->layers[i].texture != NULL) {
                Tex_Release(e->layers[i].texture);
            }
        }
    }
}

static inline TexAnim *findfree(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        TexAnim *e = &texture_anim_bss_00437DC0.anims[i];

        if (e->id == -1) {
            return e;
        }
    }
    return NULL;
}

void TexAnim_Register(s32 id, u32 n, TexAnimFrame *src, MemPoolBlock *file) {
    TexAnim *e = find_TexAnim_Release(id, file);

    if (e != NULL) {
        e->ref++;
        return;
    }
    e = findfree();
    e->id = id;
    e->ref = 1;
    if (n >= 8) {
        n = 8;
    }
    e->count = n;
    e->file = file;
    memcpy(e->frames, src, n * sizeof(TexAnimFrame));
    TexAnim_Build(e, 1);
    texture_anim_bss_00437DC0.count++;
}

void TexAnim_Tick(f32 fparg0) {
    if (fparg0 != 0.0f) {
        TexAnim_Update();
    }
}

void TexAnim_FreeAll(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        TexAnim *s = &texture_anim_bss_00437DC0.anims[i];

        if (s->id != -1) {
            Tex_Release(s->texture);
            s->texture = NULL;
        }
    }
}

void TexAnim_DrawAll(void) {
    s32 i;
    TexAnim *e;

    GsPkt_SetLayerRange(0, 0);
    for (i = 0; i < 4; i++) {
        e = &texture_anim_bss_00437DC0.anims[i];
        if (e->id != -1) {
            e->texture = Tex_Resident(e->size, &e->tex0, &e->tex1);
        }
    }
    GsPkt_CloseChain();
    for (i = 0; i < 4; i++) {
        e = &texture_anim_bss_00437DC0.anims[i];
        if (e->id != -1) {
            TexAnim_Draw(e);
        }
    }
    Tex_FlushAll();
    GsPkt_EndLayer();
}

void TexAnim_Init(void) {
    int i;

    memset(&texture_anim_bss_00437DC0, 0, sizeof(TexAnimState));
    for (i = 3; i >= 0; i--) {
        texture_anim_bss_00437DC0.anims[i].id = -1;
    }
}

/* .bss */
TexAnimState texture_anim_bss_00437DC0;
