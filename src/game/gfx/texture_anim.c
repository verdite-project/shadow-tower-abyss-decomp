#include "game/texture.h"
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

typedef struct {
    u8 A : 2;
    u8 B : 2;
    u8 C : 2;
    u8 D : 2;
} Al;

typedef struct {
    u8 pad[0xC];
    s16 xC;
    s16 xE;
    u8 pad10[4];
    s32 x14;
    u8 pad18[0x10];
    Al x28;
    u8 x29;
    struct {
        u8 b0 : 1;
    } x2A;
} M;

typedef struct {
    f32 x0, x4;
    u8 pad8[8];
    f32 x10, x14, x18, x1C;
    s32 x20;
    u8 pad24[4];
    u16 x28;
} P;

typedef struct {
    u8 b[0x30];
} E30_TexAnim_Draw;

typedef struct {
    u8 b[0x2C];
} E2C_TexAnim_Draw;

typedef struct {
    u8 pad0[4];
    u32 n;
    u8 pad8[8];
    u16 w;
    u16 h;
    u8 pad14[0x14];
    u16 *tex;
    u8 pad2c[4];
    E30_TexAnim_Draw a[8];
    E2C_TexAnim_Draw b[8];
} T_TexAnim_Draw;

typedef struct {
    u8 pad0[8];
    s16 x8, xA;
    u8 padC[4];
    s16 x10;
    u8 pad12[0x1E];
} E30_TexAnim_Update;

typedef struct {
    f32 x0, x4, x8, xC, x10, x14;
    u8 pad18[0xC];
    u16 x24, x26;
    u8 pad28[4];
} E2C_TexAnim_Update;

typedef struct {
    u8 pad0[4];
    u32 n;
    u8 pad8[0x28];
    E30_TexAnim_Update a[8];
    E2C_TexAnim_Update b[7];
    u8 pad2E4[0x24];
} T_TexAnim_Update;

typedef struct {
    u8 pad[8];
    T_TexAnim_Update t;
} Elem;

typedef struct {
    GsTexture0 t0;
    u64 t1;
} Tex;

typedef struct {
    u64 key;
    u8 pad[4];
    s16 xC;
    s16 xE;
    u8 pad2[8];
    f32 x18, x1C, x20, x24;
    u8 pad3[8];
} ItemA;

typedef struct {
    f32 x0, x4, x8, xC, x10, x14, x18, x1C;
    Tex *x20;
    u16 x24, x26;
    s16 x28;
} ItemB;

typedef struct {
    u8 pad0[4];
    u32 count;
    u8 pad1[4];
    s32 xC;
    s16 x10, x12;
    u8 pad2[4];
    GsTexture0 x18;
    u64 x20;
    u8 pad3[4];
    s32 x2C;
    ItemA a[8];
    ItemB b[1];
} Obj;

typedef struct {
    f32 x;
    f32 y;
    u8 pad[0x24];
} V;

typedef struct {
    s32 id;
    u8 pad[0x1B4];
    V v[8];
} S;

typedef struct {
    u8 pad[8];
    S s;
    u8 pad2[0x310 - 8 - sizeof(S)];
} E_TexAnim_SetScroll;

typedef struct {
    s32 x0;
    s32 pad[9];
    s32 x28;
} Sub_TexAnim_GetFrame;

typedef struct {
    u8 pad[8];
    Sub_TexAnim_GetFrame s;
    u8 rest[0x310 - 8 - 0x2C];
} E_TexAnim_GetFrame;

typedef struct {
    s8 *p;
    u8 pad[0x28];
} S2C;

typedef struct {
    s32 id;
    u32 n;
    u32 ref;
    u8 pad[0x20];
    s32 key;
    u8 pad2[0x1D0 - 0x30];
    S2C s[7];
    u8 pad3[0xC];
} E_TexAnim_Release;

typedef struct {
    s32 total;
    s32 pad;
    E_TexAnim_Release e[4];
} G_TexAnim_Release;

typedef struct {
    s32 id;
    u32 n;
    u32 ref;
    u8 pad[0x20];
    s32 key;
    u8 s[0x2E0];
} E_TexAnim_Register;

typedef struct {
    s32 total;
    s32 pad;
    E_TexAnim_Register e[4];
} G_TexAnim_Register;

typedef struct {
    s32 id;
    char p[0x24];
    s32 h;
} Sub_TexAnim_FreeAll;

typedef struct {
    char pad[8];
    Sub_TexAnim_FreeAll s;
    char rest[0x310 - 8 - sizeof(Sub_TexAnim_FreeAll)];
} E_TexAnim_FreeAll;

typedef struct {
    s32 x0;
    u8 pad4[8];
    u16 xC;
    u8 padE[10];
    GsTexture0 tex0;
    GsTexture1 tex1;
    ResidentTexture *texture;
} Sub_TexAnim_DrawAll;

typedef struct {
    u8 pad[8];
    Sub_TexAnim_DrawAll s;
    u8 pad2[0x310 - 8 - sizeof(Sub_TexAnim_DrawAll)];
} E_TexAnim_DrawAll;

typedef struct {
    int id;
    char pad[0x30C];
} Item;

typedef struct {
    int a, b;
    Item item[4];
} Mgr;

extern s32 model_draw_sbss_00201F48;
extern s32 model_emit_sbss_00202008;
extern T_TexAnim_InitTables model_emit_bss_0042D8C0[][2];
extern T_TexAnim_InitTables model_emit_bss_0042DDC0[][2];

typedef union {
    u8 raw[0xc50];
    u8 a[1];
    G_TexAnim_Register b;
    Mgr c;
} U_gTextureAnimBss_00437DC0;

extern U_gTextureAnimBss_00437DC0 texture_anim_bss_00437DC0;

void *Tex_Find(u64, s32 **);
s16 Tex_Release(void *);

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

void TexAnim_DrawFrame(T_TexAnim_DrawFrame *t, s32 flag, M *m, P *p) {
    Buf b;
    s32 im;
    f32 sx, sy, ox, oy;
    f32 c0, c1, c2, c3;
    f32 u0, u1, x0, x1;
    s32 i, j, i1m;
    u64 al;
    u64 fog;

    fog = m->x2A.b0;
    memset(&b, 0, 0x50);
    b.f4C.b0 = 1;
    b.f4C.b1 = 1;
    al = (u64)m->x28.A | ((u64)m->x28.B << 2) | ((u64)m->x28.C << 4) | ((u64)m->x28.D << 6) |
         ((u64)m->x29 << 32);
    if (flag == 0) {
        b.f4C.b2 = 0;
    } else {
        b.f4C.b2 = 1;
    }
    GsPkt_BeginAD();
    GsPkt_SetReg(0x42, al);
    GsPkt_SetReg(0x49, fog);
    GsPkt_Flush();
    Tex_BindFlush(p->x20);
    b.x44 = m->x14;
    if (p->x28 != 0) {
        sx = u2f(t->x10) / 4.0f;
        sy = u2f(t->x12) / 4.0f;
        ox = p->x18 / 4.0f;
        oy = p->x1C / 4.0f;
        for (i = 0; i < 4; i++) {
            j = 0;
            im = i % 4;
            i1m = (i + 1) % 4;
            u0 = sx * i;
            x0 = ox * i;
            u1 = sx * (i + 1);
            x1 = ox * (i + 1);
            for (; j < 4; j++) {
                c0 = sinf(WRAP(p->x10 + im));
                c1 = sinf(WRAP(p->x14 + j % 4));
                c2 = sinf(WRAP(p->x10 + i1m));
                c3 = sinf(WRAP(p->x14 + (j + 1) % 4));
                c0 *= c0;
                c2 *= c2;
                c1 *= c1;
                c3 *= c3;
                c0 *= m->xC;
                c2 *= m->xC;
                c1 *= m->xE;
                c3 *= m->xE;
                b.x0 = (s32)((0x800 - (s32)((u32)t->x10 >> 1)) + u0) << 4;
                b.x4 = (s32)((0x800 - (s32)((u32)t->x12 >> 1)) + sy * j) << 4;
                b.x8 = 0;
                b.x10 = (s32)((0x800 - (s32)((u32)t->x10 >> 1)) + u1) << 4;
                b.x14 = (s32)((0x800 - (s32)((u32)t->x12 >> 1)) + sy * (j + 1)) << 4;
                b.x18 = 0;
                b.x20 = c0 + (p->x0 + x0);
                b.x24 = c1 + (p->x4 + oy * j);
                b.x30 = c2 + (p->x0 + x1);
                b.x34 = c3 + (p->x4 + oy * (j + 1));
                Draw_Sprite(&b);
            }
        }
    } else {
        b.x0 = (0x800 - (s32)((u32)t->x10 >> 1)) << 4;
        b.x4 = (0x800 - (s32)((u32)t->x12 >> 1)) << 4;
        b.x8 = 0;
        b.x10 = ((s32)((u32)t->x10 >> 1) + 0x800) << 4;
        b.x14 = ((s32)((u32)t->x12 >> 1) + 0x800) << 4;
        b.x18 = 0;
        b.x20 = p->x0;
        b.x24 = p->x4;
        b.x30 = p->x0 + p->x18;
        b.x34 = p->x4 + p->x1C;
        Draw_Sprite(&b);
    }
}

void TexAnim_Draw(T_TexAnim_Draw *a0) {
    u32 w = a0->w;
    u32 h = a0->h;
    u64 v = (s64)(s32)((u32)(*a0->tex & 0x3FFF) >> 5) | ((s64)(s32)((u32)w >> 6) << 16);
    u32 i;

    GsPkt_BeginAD();
    GsPkt_SetReg(0x4C, v);
    GsPkt_SetReg(0x40, ((s64)(s32)((u16)w - 1) << 16) | ((s64)(s32)((u16)h - 1) << 48));
    GsPkt_SetReg(0x18,
            (s32)((0x800 - (w >> 1)) << 4) | ((s64)(s32)((0x800 - ((u32)(u16)h >> 1)) << 4) << 32));
    GsPkt_SetReg(8, 0);
    GsPkt_SetReg(0x47, 0x31001);
    GsPkt_Flush();
    for (i = 0; i < a0->n; i++) {
        TexAnim_DrawFrame(a0, i, &a0->a[i], &a0->b[i]);
    }
}

static inline f32 mu(s32 x, f32 k) {
    f32 f = x;

    return f * k;
}

void TexAnim_Update(void) {
    E30_TexAnim_Update *a;
    s32 k;
    u32 i;
    E2C_TexAnim_Update *b;
    T_TexAnim_Update *t;
    f32 *p;
    f32 fw, fh;

    for (k = 0; k < 4; k++) {
        t = &((Elem *)texture_anim_bss_00437DC0.a)[k].t;
        for (i = 0; i < t->n; i++) {
            a = &t->a[i];
            b = &t->b[i];
            p = &b->x0;
            fw = b->x24 << 4;
            fh = b->x26 << 4;
            b->x0 += a->x8 * b->x8;
            b->x4 += a->xA * b->xC;
            b->x10 += 0.05f + 0.0005f * a->x10;
            b->x14 += 0.05f + 0.0005f * a->x10;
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

void TexAnim_Build(Obj *arg0, s32 arg1) {
    ItemB *b;
    ItemA *a;
    u32 i;

    for (i = 0; i < arg0->count; i++) {
        a = &arg0->a[i];
        b = &arg0->b[i];
        if (arg1 != 0) {
            b->x20 = (Tex *)Tex_Find(a->key, (s32 **)(arg0->x2C));
            b->x26 = 1 << b->x20->t0.TH;
            b->x24 = 1 << b->x20->t0.TW;
        }
        b->x0 = 16.0f * (a->x20 * (f32)b->x24);
        b->x4 = 16.0f * (a->x24 * (f32)b->x26);
        *(s32 *)&b->x8 = 0x3F800000;
        *(s32 *)&b->xC = 0x3F800000;
        *(s32 *)&b->x10 = 0;
        *(s32 *)&b->x14 = 0;
        b->x18 = 16.0f * ((f32)b->x24 * a->x18);
        b->x1C = 16.0f * ((f32)b->x26 * a->x1C);
        b->x28 = 0;
        if (a->xC != 0 || a->xE != 0) {
            b->x28 = 1;
        }
        if (i == 0) {
            Tex *t = b->x20;
            s32 h = 1 << t->t0.TH;
            s32 w = 1 << t->t0.TW;

            arg0->x10 = w;
            arg0->x12 = h;
            arg0->x18 = b->x20->t0;
            arg0->x18.PSM = 0;
            arg0->x18.CBP = 0;
            arg0->x20 = b->x20->t1;
            arg0->xC = (w * h * 4 + 0xFF) / 256;
        }
    }
}

static inline S *find_TexAnim_SetScroll(s32 id) {
    s32 i;
    E_TexAnim_SetScroll *e;
    S *s;

    i = 0;
    e = ((E_TexAnim_SetScroll *)texture_anim_bss_00437DC0.a);
    for (; i < 4; i++, e++) {
        s = &e->s;
        if (s->id == id) {
            return s;
        }
    }
    return NULL;
}

void TexAnim_SetScroll(s32 id, s32 k, f32 x, f32 y) {
    S *s;

    if (k < 0 || k >= 8) {
        return;
    }
    s = find_TexAnim_SetScroll(id);
    if (s != NULL) {
        s->v[k].x = x;
        s->v[k].y = y;
    }
}

static inline Sub_TexAnim_GetFrame *find_TexAnim_GetFrame(s32 id) {
    s32 i;
    E_TexAnim_GetFrame *e = ((E_TexAnim_GetFrame *)texture_anim_bss_00437DC0.a);
    Sub_TexAnim_GetFrame *s;

    for (i = 0; i < 4; i++, e++) {
        s = &e->s;
        if (s->x0 == id) {
            return s;
        }
    }
    return NULL;
}

s32 TexAnim_GetFrame(s32 id) {
    Sub_TexAnim_GetFrame *s = find_TexAnim_GetFrame(id);

    return s ? s->x28 : 0;
}

static inline E_TexAnim_Release *find_TexAnim_Release(s32 a0, s32 a1) {
    s32 i;

    for (i = 0; i < 4; i++) {
        E_TexAnim_Release *e = &((G_TexAnim_Release *)texture_anim_bss_00437DC0.a)->e[i];

        if (a1 != 0) {
            if (e->id == a0 && e->key == a1) {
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

void TexAnim_Release(s32 arg0, s32 arg1) {
    E_TexAnim_Release *e = find_TexAnim_Release(arg0, arg1);
    u32 i;

    if (e->ref >= 2) {
        e->ref--;
        return;
    }
    if (e->ref == 1) {
        ((G_TexAnim_Release *)texture_anim_bss_00437DC0.a)->total--;
        e->ref = 0;
        e->id = -1;
        for (i = 0; i < e->n; i++) {
            if (e->s[i].p != NULL) {
                Tex_Release((void *)(e->s[i].p));
            }
        }
    }
}

static inline E_TexAnim_Register *find_TexAnim_Register(s32 a0, s32 a1) {
    s32 i;

    for (i = 0; i < 4; i++) {
        E_TexAnim_Register *e = &texture_anim_bss_00437DC0.b.e[i];

        if (a1 != 0) {
            if (e->id == a0 && e->key == a1) {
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

static inline E_TexAnim_Register *findfree(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        E_TexAnim_Register *e = &texture_anim_bss_00437DC0.b.e[i];

        if (e->id == -1) {
            return e;
        }
    }
    return NULL;
}

void TexAnim_Register(s32 id, u32 n, s32 src_in, s32 *key_in) {
    void *src = (void *)src_in;
    s32 key = (s32)key_in;
    E_TexAnim_Register *e = find_TexAnim_Register(id, key);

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
    e->n = n;
    e->key = key;
    memcpy(e->s, src, n * 0x30);
    TexAnim_Build(e, 1);
    texture_anim_bss_00437DC0.b.total++;
}

void TexAnim_Tick(f32 fparg0) {
    if (fparg0 != 0.0f) {
        TexAnim_Update();
    }
}

void TexAnim_FreeAll(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        Sub_TexAnim_FreeAll *s = &((E_TexAnim_FreeAll *)texture_anim_bss_00437DC0.a)[i].s;

        if (s->id != -1) {
            Tex_Release((void *)((void *)s->h));
            s->h = 0;
        }
    }
}

void TexAnim_DrawAll(void) {
    s32 i;
    Sub_TexAnim_DrawAll *s;
    E_TexAnim_DrawAll *e;
    E_TexAnim_DrawAll *f;
    s32 j;

    GsPkt_SetLayerRange(0, 0);
    for (i = 0, e = ((E_TexAnim_DrawAll *)texture_anim_bss_00437DC0.a); i < 4; i++, e++) {
        s = &e->s;
        if (e->s.x0 != -1) {
            s->texture = Tex_Resident(s->xC, &s->tex0, &s->tex1);
        }
    }
    GsPkt_CloseChain();
    for (j = 0, f = ((E_TexAnim_DrawAll *)texture_anim_bss_00437DC0.a); j < 4; j++, f++) {
        if (f->s.x0 != -1) {
            TexAnim_Draw(&f->s);
        }
    }
    Tex_FlushAll();
    GsPkt_EndLayer();
}

/* Clear a manager of four 0x310-byte items and mark each item unused. */

void TexAnim_Init(void) {
    int i;

    memset(&texture_anim_bss_00437DC0.c, 0, sizeof(Mgr));
    for (i = 3; i >= 0; i--) {
        texture_anim_bss_00437DC0.c.item[i].id = -1;
    }
}

/* .bss */
U_gTextureAnimBss_00437DC0 texture_anim_bss_00437DC0;
