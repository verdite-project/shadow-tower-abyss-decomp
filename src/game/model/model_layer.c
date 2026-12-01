#include "m2c.h"
#include "game/data.h"
#include "game/gfx.h"
#include "game/model.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "game/collision.h"
#include "sdk/string.h"
#include "game/vu0.h"
#include "game/math.h"
#include "game/ui.h"
#include "game/core.h"

typedef struct M {
    struct M *x0;
    u16 p4;
    u16 n;
} M;

typedef struct {
    M *m;
    s32 x4;
} H_Mdl_SetLayerForMesh;

typedef struct {
    u8 p[0xB0];
    s32 xB0;
    u8 pB4[0x3C];
    Vec xF0;
} R;

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    s16 x, y, z;
} S3;

/* motion data (Mdl_Animate): a key of a bone track is seven vectors, position, its
 * two tangents, rotation, its two tangents and scale, stored as floats (type 0), shorts (1) or
 * packed behind an 8-byte header (2, 3); a morph key is three floats per target (weight, in and
 * out tangent) */
typedef struct {
    V3 v[7];
} MotKeyF;

typedef struct {
    S3 v[7];
} MotKeyS;

typedef struct {
    s32 time;
    u16 off;
    u16 bits;
} MotKeyH;

typedef struct {
    Vec v[7];
} MotKey;

typedef struct {
    u16 nkeys;
    u16 nmorph;
    u16 nevents;
    u16 size;
    u8 pad8[4];
    u8 nvec : 3;
    u8 type : 4;
    u8 bC7 : 1;
    u8 padD[3];
} MotTrack;

typedef struct {
    s16 x, y, z;
} SV;

typedef struct {
    u8 pad0[4];
    s32 x4;
    u8 pad8[8];
    L_model_layer x10;
} O;

typedef struct {
    s32 x0;
    u8 p4[0xB];
    u8 xF;
} Ent_mdl_draw_with_overlay;

typedef struct {
    f32 x110;
    f32 x114;
    f32 x118;
    f32 x11C;
    f32 x120;
    f32 x124;
    f32 x128;
    f32 x12C;
} Fr_mdl_draw_with_overlay;

typedef struct {
    MdlRes *o;
    MdlInst *p;
    s32 i;
    u8 *e;
    Vec v;
    f32 a;
    f32 b;
    s32 n;
    s32 pad;
} Rec;

typedef struct {
    s32 x;
} Z;

/* The material flag word Mdl_BindTexture fills, passed on by value. */
typedef union {
    F_Mdl_BindTexture f;
    u32 w;
} MdlDrawFlags;

/* The draw mode word the mesh drawers pass by value, read through several views. */
typedef struct {
    u16 x0 : 7;
    u16 x7 : 4;
    u16 x11 : 1;
    u16 x12 : 1;
    u16 x13 : 3;
    u8 pad[2];
} Arg2;

typedef union {
    MdlDrawMode a;
    Arg2 b;
} AU_mdl_draw_meshes;

typedef struct {
    u16 x0;
    u8 pad[8];
    u16 xA;
    u8 padC[3];
    u8 xF;
    Vec v10;
} Hd_mdl_draw_meshes;

typedef union {
    MdlDrawMode a;
    Arg2 b;
} AU_model_draw;

typedef struct {
    u16 x0;
    u8 pad[8];
    u16 xA;
    u8 padC[3];
    u8 xF;
    Vec v10;
} Hd_model_draw;

typedef struct {
    u16 x0;
    u8 p2[8];
    u16 xA;
    u8 pC[3];
    u8 xF;
    Vec x10;
} Ent;

typedef struct {
    u8 pad[0xA];
    u16 hA;
    u8 pad2[3];
    u8 xF;
    Vec v10;
} Q_model_draw;

typedef union {
    u32 w;
    f32 f;
    struct {
        u16 a : 7;
        u16 m : 4;
        u16 b11 : 1;
        u16 b12 : 1;
    } s;
} C;

typedef struct {
    u8 pad[0x100];
    f32 v[4];
    u8 pad2[0x30];
} E;

typedef struct {
    u8 pad[0xB0];
    s32 off;
    u8 pad2[0xC];
    E arr[1];
} Base;

typedef struct {
    u8 pad[5];
    u8 i5;
    u8 pad2[8];
    u8 e;
} Obj;

typedef struct {
    u8 lo : 3;
    u8 mid : 3;
    u8 hi : 2;
} BF_Mdl_EmitStrip;

typedef struct {
    u8 pad[5];
    u8 idx;
    u8 list[8];
    BF_Mdl_EmitStrip f;
} A0;

typedef struct {
    u8 pad[0x100];
    u8 m[0x10];
    u8 x110[0x28];
    Flags8 x138;
    u8 pad2[7];
} E_Mdl_EmitStrip;

typedef struct {
    u8 pad[0xB0];
    u32 base;
    u8 pad2[0x200 - 0xB4];
    E_Mdl_EmitStrip e[1];
} A2_Mdl_EmitStrip;

typedef struct {
    u16 x0, x2, x4, x6, x8;
    u8 padA[6];
} E_Mdl_EmitMeshVu1;

typedef struct {
    E_Mdl_EmitMeshVu1 e;
    Vec v;
} E2;

typedef struct {
    u8 pad0[2];
    u16 x2;
    u16 x4;
    u8 pad6[2];
    u16 x8;
    u8 padA[6];
} H_Mdl_EmitMeshVu1B;

typedef struct {
    H_Mdl_EmitMeshVu1B h;
    Vec x10;
} E32_Mdl_EmitMeshVu1B;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
    u8 pad[3];
} F_Mdl_EmitPolys;

typedef struct {
    u8 pad[0xF];
    F_Mdl_EmitPolys f;
} Obj_Mdl_EmitPolys;

typedef struct {
    E16 e;
    u8 pad[0x10];
} E32_Mdl_EmitPolys;

typedef struct {
    char pad[0x2C];
    s32 v;
    char p2[0xC];
    unsigned char : 3;
    unsigned char f : 1;
} Obj_Mdl_SetDrawFlag;

typedef struct {
    u8 pad[0x28];
    u8 t : 3;
    u8 r : 5;
} Tex;

typedef struct {
    u8 pad[0x18];
    s16 x, y, z;
    u8 pad1E[6];
    u32 g0 : 1;
    u32 g1 : 1;
    u32 g2 : 1;
    u32 g3 : 1;
    u32 A : 2;
    u32 B : 2;
    u32 C : 2;
    u32 D : 2;
    u32 fix : 8;
    u32 rest : 12;
    u64 x28;
    u64 x30;
    Tex *x38;
} A2_Mdl_BindTexture;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u8 fA;
    u8 fB;
    struct {
        u8 x : 3;
        u8 type : 3;
        u8 y : 2;
    } fC;
    struct {
        u8 a : 2;
        u8 b : 1;
        u8 c : 5;
    } fD;
    u8 fE;
} Hdr_texture_load;

typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
} Res;

typedef struct {
    MdlRes *obj;
} Blk;

typedef struct {
    u16 x0, x2, x4, x6, x8;
    u8 xA, xB;
    u8 xC_0 : 3;
    u8 xC_3 : 3;
    u8 xC_6 : 2;
    u8 xD_0 : 2;
    u8 xD_2 : 1;
    u8 xD_3 : 5;
    u8 xE;
} Info;

typedef struct {
    u8 pad[0x8];
    s32 x8;
    s32 size;
} Sub_tex_load_animated;

typedef struct {
    u32 magic;
    s32 next;
    u32 lo : 8;
    u32 off : 24;
    u16 xC;
    u16 cnt;
    Sub_tex_load_animated sub;
} Hdr_tex_load_animated;

typedef struct {
    s32 poolId;
    s32 textures[0x30 / sizeof(s32)];
    s32 instances[0x30 / sizeof(s32)];
    u8 pad64[0xC];
} ModelPool;

typedef ModelPool PoolContext[1] __attribute__((aligned(16)));

typedef struct {
    u8 pad[0x10];
    s32 *p;
} S;

typedef struct {
    u8 pad[0xC];
    s32 size;
} Sub_model_load;

typedef struct {
    s32 magic;
    u8 pad4[0xC];
    Sub_model_load sub;
} Hdr_Mdl_LoadChunk;

typedef struct {
    u8 pad[0x38];
    void *x38;
    void *x3C;
} El;

typedef struct {
    s32 a;
    s32 b;
    s32 c8;
    s32 c;
} H_Mdl_Relocate;

typedef struct Ch {
    s32 x0;
    s32 x4;
    u32 type : 8;
    u32 off : 24;
    u16 xC;
    u16 xE;
    H_Mdl_Relocate h;
} Ch;

typedef struct {
    s32 x0;
    u16 x4;
    u16 x6;
} E8;

typedef struct {
    s32 x0, x4, x8, xC;
    s32 x10[8];
    s32 x30[8];
} E50;

typedef struct {
    u16 p0, p2;
    u16 x4;
    u16 p6;
} E_Mdl_ReleaseTexAnims;

typedef struct {
    s32 a;
    u16 w;
    u16 h;
} Ent_model_load;

typedef struct {
    u8 b[16];
} B16;

typedef struct {
    s8 d[0x140];
} FrameStep;

typedef struct {
    u8 pad[6];
    u16 n;
    u8 p8[0x38];
    u8 d[1];
} Hd_model_animate;

typedef struct {
    Hd_model_animate *h;
    u8 *p;
} O_Mdl_GetFrameData;

typedef struct {
    u8 pad[0x14];
    u16 cnt;
} P_model_animate;

typedef struct {
    P_model_animate **pp;
    u16 pad4;
    u16 n;
    s8 pad8[0x38];
    s8 data[1];
} O_Mdl_ResetBones;

typedef struct {
    O_Mdl_ResetBones *o;
    s32 base;
} H_Mdl_ResetBones;

typedef struct {
    u8 pad[0x10];
    s32 *base;
    u16 n14;
    u16 n16;
    u8 pad18[0x28];
} Q_model_animate;

typedef struct {
    u16 a;
    u16 b;
    u16 n;
    u16 c;
    u16 d;
} E_Mdl_RunMotionEvents;

typedef void (*CB)(MdlInst *, s32, u8, u8 *, f32, u8 *, u8);

extern u8 game_main_bss_002F1840[];
extern Flags8 D_00222A50[];
extern s32 model_emit_sbss_00202008;
extern u32 model_emit_sbss_00201F4C;
extern s32 model_draw_sbss_00201F48;
extern Flags8 D_00222A51[];
extern Vec matrix_from_data_001F2110[];
extern Qword model_emit_bss_0042DDC0[][2];
extern Qword model_emit_bss_0042D8C0[][2];
extern const s8 texture_find_rodata_001FB900[];
extern const s8 texture_find_rodata_001FB901[];
extern const s8 texture_find_rodata_001FB902[];
extern const s8 texture_find_rodata_001FB903[];
extern E8 *volatile model_load_bss_0042D8A0[];
extern E50 *volatile model_load_bss_0042D8A8[];
extern E8 *volatile model_load_bss_0042D8B0[];
extern volatile s32 model_load_bss_0042D884[];
extern volatile s32 model_load_bss_0042D888[];
extern volatile s32 model_load_bss_0042D88C[];

void Mdl_Animate(void *out, MdlInst *obj, u8 start, u8 count, u16 id, f32 t);
static void Mdl_DecodeVerts(V3 *out, u32 n, s32 mode, MotKeyH *h, u16 *idx, void *tbl);
void Mdl_DrawLit(O *o, L_model_layer *m, Vec *v, s8 *a3, s32 t0, s32 t1, s32 t2);
void Mdl_EmitStripD(Obj *o, s32 a1, Base *bb, s32 idx, C c0);
void Mdl_EmitStrip(A0 *a0, A1_Mdl_EmitStrip *a1, A2_Mdl_EmitStrip *a2, MdlDrawMode a3);
void Mdl_EmitMeshVu1(H_Mdl_EmitMeshVu1 *h, E2 *arr, u8 *verts, u32 n, MdlBone *mtx, s32 mode,
        s32 off, u8 *tex, s32 a8, s32 a9, MdlDrawFlags f);
void Mdl_EmitMeshVu1B(
        P_model_emit *pp, s8 *a1, Vec *fp, u32 n, MdlBone *mt, s32 mode, s32 off, MdlDrawFlags f);
void Mdl_EmitPolys(Obj_Mdl_EmitPolys *a0, E16 *a1, u8 *a2, u32 cnt, s32 off, MdlDrawFlags f);
void Mdl_SetBlendMode(MdlDrawMode a);
void Mdl_BindTexture(
        MdlRes *a0, A1_Mdl_BindTexture *a1, A2_Mdl_BindTexture *a2, s32 a3, F_Mdl_BindTexture *f);
s32 Mdl_Relocate(Ch *c, MdlRes *o);
s32 Glow_FindNear(s64, u8, s32 *, Vec *, s32);
f32 __rsqrt(f32, f32);
void *Tex_Find(u64, s32 **);
s32 Fx_DrawSprites(u32, s32, Vec *);
void *Pool_Alloc(void *, s32);
void *Node_FindById(void *, s32);
void Pool_Free(void *, void *);
s16 Tex_Release(void *);
void Pool_FreeChunk(Pool *, u8 *);
void Mtx_Lerp(f32 (*)[4], f32 (*)[4], f32 (*)[4], f32);

/* .bss */
Qword model_emit_bss_0042DDC0[0xa000 / sizeof(Qword[2])][2];
Qword model_emit_bss_0042D8C0[0x500 / sizeof(Qword[2])][2];

volatile s32 model_load_bss_0042D8B8[0x8 / sizeof(volatile s32)] __attribute__((section(".bss")));
volatile s32 model_load_bss_0042D8B4[0x4 / sizeof(volatile s32)] __attribute__((section(".bss")));
E8 *volatile model_load_bss_0042D8B0[0x4 / sizeof(E8 *volatile)] __attribute__((section(".bss")));
s32 *volatile model_load_bss_0042D8AC[0x4 / sizeof(s32 *volatile)] __attribute__((section(".bss")));
E50 *volatile model_load_bss_0042D8A8[0x4 / sizeof(E50 *volatile)] __attribute__((section(".bss")));
s32 *volatile model_load_bss_0042D8A4[0x4 / sizeof(s32 *volatile)] __attribute__((section(".bss")));
E8 *volatile model_load_bss_0042D8A0[0x4 / sizeof(E8 *volatile)] __attribute__((section(".bss")));
MdlMesh *volatile model_load_bss_0042D89C[0x4 / sizeof(MdlMesh *volatile)]
        __attribute__((section(".bss")));
volatile s32 model_load_bss_0042D898[0x4 / sizeof(volatile s32)] __attribute__((section(".bss")));
volatile s32 model_load_bss_0042D894[0x4 / sizeof(volatile s32)] __attribute__((section(".bss")));
volatile s32 model_load_bss_0042D890[0x4 / sizeof(volatile s32)] __attribute__((section(".bss")));

volatile s32 model_load_bss_0042D880[0x10 / sizeof(volatile s32)];
s32 model_emit_sbss_00202008;
s32 model_layer_sbss_00202004;
s32 model_layer_sbss_00202000;
s32 model_layer_sbss_00201FFC;
s32 model_layer_sbss_00201FF8;
s32 model_layer_sbss_00201FF4;
s32 model_layer_sbss_00201FF0;

/* model_layer */

void Mdl_FlushLayer(void) {
    if (model_layer_sbss_00201FF8 != 0) {
        GsPkt_CloseChain();
        GsPkt_EndLayer();
        GsPkt_SetLayerTop(0);
        model_layer_sbss_00201FF8 = 0;
    }
    model_layer_sbss_00201FFC = 0;
    model_layer_sbss_00202000 = 0;
}

void Mdl_SetLayerTex(s32 a, P_Mdl_SetLayerTex p, s32 base, s32 n) {
    s32 v = p.lo + base;

    if (model_layer_sbss_00201FFC != v || model_layer_sbss_00202004 != n + 8 ||
            model_layer_sbss_00202000 != 0) {
        model_layer_sbss_00201FFC = v;
        GsPkt_CloseChain();
        GsPkt_EndLayer();
        GsPkt_SetLayer(model_layer_sbss_00201FFC, n);
        model_layer_sbss_00201FF8 = 1;
    }
    model_layer_sbss_00202004 = n + 8;
    model_layer_sbss_00202000 = 0;
}

s32 Mdl_SetLayerForMesh(H_Mdl_SetLayerForMesh *h, F_model_layer f, s32 a2) {
    Vec v;
    F_model_layer g;
    s32 k;
    s32 ret;
    s32 d;
    M *m;
    R *r;

    if (f.f.b4) {
        d = sfx_all_sbss_00201F2C;
        if (h == NULL || (m = h->m) == NULL) {
            r = NULL;
        } else {
            r = (R *)((s8 *)((s32)m + 0x40) + d * (m->n * 0x140 + 0x200));
            r->xB0 = h->x4 - (s32)m;
        }
        sceVu0AddVector(&v, h->m->x0->x0, (s8 *)&r->xF0);
        return Mdl_SetLayerForBounds(&v, f, a2);
    }
    g = f;
    k = (g.f.lo) + a2;
    ret = 0;
    if (model_layer_sbss_00201FFC != k || model_layer_sbss_00202004 != 0 ||
            model_layer_sbss_00202000 != 0) {
        model_layer_sbss_00201FFC = k;
        GsPkt_CloseChain();
        GsPkt_EndLayer();
        GsPkt_SetLayerTop(model_layer_sbss_00201FFC);
        ret = 1;
        model_layer_sbss_00201FF8 = 1;
    }
    model_layer_sbss_00202000 = 0;
    model_layer_sbss_00202004 = 0;
    return ret;
}

s32 Mdl_SetLayerSimple(P_Mdl_SetLayerSimple p, s32 b) {
    s32 t = p.lo + b;
    s32 r = 0;

    if (model_layer_sbss_00201FFC != t || model_layer_sbss_00202004 != 0 ||
            model_layer_sbss_00202000 != 0) {
        model_layer_sbss_00201FFC = t;
        GsPkt_CloseChain();
        GsPkt_EndLayer();
        GsPkt_SetLayerTop(model_layer_sbss_00201FFC);
        r = 1;
        model_layer_sbss_00201FF8 = r;
    }
    model_layer_sbss_00202000 = 0;
    model_layer_sbss_00202004 = 0;
    return r;
}

s32 Mdl_SetLayerForBounds(void *a0, F_model_layer a1, s32 a2) {
    f32 *w;
    s32 n;
    s32 k;
    Vec v;

    n = a1.f.lo + a2;
    sceVu0CopyVector(&v, a0);
    w = &v.w;
    *w = 1.0f;
    sceVu0ApplyMatrix(&v, game_main_bss_002F1840, &v);
    if (*w < 0.0f) {
        *w = 0.0f;
    }
    if (!(*w <= 32000.0f)) {
        *w = 32000.0f;
    }
    k = 511.0f - 512.0f * *w / 32000.0f;
    model_layer_sbss_00201FFC = n;
    GsPkt_CloseChain();
    GsPkt_EndLayer();
    GsPkt_SetLayerB(model_layer_sbss_00201FFC, k);
    model_layer_sbss_00201FF8 = 1;
    model_layer_sbss_00202000 = 1;
    return 1;
}

/* Mdl_DecodeVerts: static, as Mdl_Animate's calls show (v0 stays busy across
 * them: CodeWarrior knows which registers a static function of the file leaves alone) */
static void Mdl_DecodeVerts(V3 *out, u32 n, s32 mode, MotKeyH *h, u16 *idx, void *tbl) {
    u32 i;
    u16 bits = h->bits;
    s32 j;
    V3 *v;
    u32 k;
    S3 *s;

    for (i = 0; i < n; i++) {
        k = bits;
        switch (k & 3) {
        case 0:
            out->x = 0.0f;
            out->y = 0.0f;
            out->z = 0.0f;
            break;
        case 1:
            out->x = 1.0f;
            out->y = 1.0f;
            out->z = 1.0f;
            break;
        case 3:
            j = *idx++;
            if (mode == 2) {
                v = &((V3 *)tbl)[j];
                out->x = v->x;
                out->y = v->y;
                out->z = v->z;
            } else if (mode == 3) {
                s = &((S3 *)tbl)[j];
                out->x = 0.00024414062f * s->x;
                out->y = 0.00024414062f * s->y;
                out->z = 0.00024414062f * s->z;
            }
            break;
        }
        bits = (s32)k >> 2;
        out++;
    }
}

void Mdl_DecodeVertsScaled(Vec *out, s32 mode, u16 *hdr, u16 *idx, void *data, f32 scale) {
    u32 i;
    Vec *o;
    s32 m;
    u16 bits = hdr[3];

    if (model_layer_sbss_00201FF4 != bits) {
        model_layer_sbss_00201FF4 = bits;
    }
    for (i = 0, o = out; i < 7; i++, o++) {
        m = bits;
        switch (m & 3) {
        case 0:
            o->x = 0.0f;
            o->y = 0.0f;
            o->z = 0.0f;
            o->w = 1.0f;
            break;
        case 1:
            o->x = 1.0f;
            o->y = 1.0f;
            o->z = 1.0f;
            o->w = 1.0f;
            break;
        case 2:
            sceVu0CopyVector(o, &out[i - 1]);
            break;
        case 3: {
            s32 k = *idx++;

            if (mode == 2) {
                Vec *v = (Vec *)((u8 *)data + k * 12);

                o->x = v->x;
                o->y = v->y;
                o->z = v->z;
            } else if (i < 3) {
                SV *v = (SV *)data + k;

                o->x = scale * v->x;
                o->y = scale * v->y;
                o->z = scale * v->z;
            } else {
                SV *v = (SV *)data + k;

                o->x = (1.0f / 4096.0f) * v->x;
                o->y = (1.0f / 4096.0f) * v->y;
                o->z = (1.0f / 4096.0f) * v->z;
            }
            break;
        }
        }
        bits = m >> 2;
    }
}

void Mdl_DrawLitWrap(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Mdl_DrawLit(((void *)arg0), ((void *)arg1), (void *)arg2, (void *)arg3, arg4, arg5, 1);
}

void Mdl_DrawLit(O *o, L_model_layer *m, Vec *v, s8 *a3, s32 t0, s32 t1, s32 t2) {
    s32 buf[12];
    Vec p;
    Vec d;
    Qword tag;
    Qword tag2;
    L_model_layer *dst;
    s32 n;
    u32 cnt;
    s32 k;
    s32 *b;
    s32 idx;
    s8 *e;
    f32 dot;
    f32 w;
    f32 r;
    f32 f;
    s32 fl;
    Qword *q;

    if (t0 != 0 || t1 != 0) {
        sceVu0CopyVector(&p, a3 + 0x30);
        p.w = 0.0f;
        sceVu0AddVector(&p, &p, v);
        if (t0) {
            cnt = o->x4 = Glow_FindNear(0xFFFF, t0, buf, &p, 0);
        } else {
            cnt = o->x4 = Glow_FindNear(0xFFFF, t1, buf, &p, 0);
        }
        if (cnt != 0) {
            if (t0) {
                Glow_DrawList(cnt, buf);
            } else {
                dst = m ? m : &o->x10;
                if ((u8)t1 < cnt) {
                    cnt = (u8)t1;
                }
                o->x4 = 0;
                for (k = 0; k < (n = cnt); k++) {
                    e = TextColour_Get(buf[k]);
                    r = *(f32 *)(e + 0x54);
                    w = -((Vec *)(e + (sfx_all_sbss_00201F2C << 5)))->w;
                    sceVu0SubVector(&d, e + (sfx_all_sbss_00201F2C << 5), &p);
                    d.w = 0.0f;
                    dot = sceVu0InnerProduct(&d, &d);
                    sceVu0Normalize(&d, &d);
                    idx = 4 - (u8)t1 + k;
                    sceVu0CopyVector(&dst->dir[idx], &d);
                    f = w * (r * r - dot);
                    if (f < 0.0f) {
                        f = 0.0f;
                    }
                    f = f * f;
                    f = f * f;
                    sceVu0ScaleVector(&dst->col[idx], e + (sfx_all_sbss_00201F2C << 5) + 0x10, f);
                    dst->dir[idx].w = *(f32 *)(e + 0x58);
                }
            }
        }
    }
    if (m != NULL) {
        fl = t2 & 1;
        q = (Qword *)GsPkt_Alloc(fl ? 0xD : 3);
        tag.w[0] = 0x10000001;
        tag.w[1] = 0;
        tag.w[2] = 0x10000000;
        tag.w[3] = 0x6C01002A;
        q[0].q = tag.q;
        q[1].q = *(u128 *)o;
        if (fl) {
            tag.q = 0;
            tag.w[0] = 0x1000000A;
            tag.w[3] = 0x6C0A002B;
            q[2].q = tag.q;
            q[3].q = ((Qword *)m)[0].q;
            q[4].q = ((Qword *)m)[1].q;
            q[5].q = ((Qword *)m)[2].q;
            q[6].q = ((Qword *)m)[3].q;
            q[7].q = ((Qword *)m)[4].q;
            q[8].q = ((Qword *)m)[5].q;
            q[9].q = ((Qword *)m)[6].q;
            q[10].q = ((Qword *)m)[7].q;
            q[11].q = ((Qword *)m)[8].q;
            q[12].q = ((Qword *)m)[9].q;
        } else {
            tag.w[0] = 0x3000000A;
            tag.w[1] = (u32)m;
            tag.w[2] = 0;
            tag.w[3] = 0x6C0A002B;
            q[2].q = tag.q;
        }
        model_layer_sbss_00201FF0 = (s32)m;
    } else {
        q = (Qword *)GsPkt_Alloc(1);
        tag2.w[0] = 0x3000000B;
        tag2.w[1] = (u32)((s8 *)o + *(s32 *)((s8 *)o + 0xB0));
        tag2.w[2] = 0x10000000;
        tag2.w[3] = 0x6C0B002A;
        q[0].q = tag2.q;
        model_layer_sbss_00201FF0 = tag2.w[1] + 0x10;
    }
}

/* mdl_clip_frustum */
/* Clips the segment from a sphere centre (o, radius o->w) along -u (length u->w),
 * taken to view space, against the near/far planes and four side planes (pl).
 * Writes the kept parameter range to fr->t0/t1; returns -1 when the segment is
 * outside, 2 when it was clipped, 0 when untouched. Then-branches clip p, else-
 * branches q, each with its own scale (s / s2); side planes 3-4 use e1/e2. */

s32 Mdl_ClipFrustum(u8 *m, Vec *o, Vec *u, f32 *pl, Fr_mdl_clip_frustum *fr) {
    Vec p;
    Vec q;
    u8 c;
    f32 len;
    f32 r;
    f32 t0;
    f32 t1;
    f32 f;
    f32 a;
    f32 b;
    f32 k;
    f32 s;
    f32 d;
    f32 d1;
    f32 d2;
    f32 s2;
    f32 e1;
    f32 e2;
    f32 pa;
    f32 pb;
    f32 pc;
    f32 pd;

    t1 = 1.0f;
    len = u->w;
    r = o->w;
    t0 = 0.0f;
    c = 0;
    if (D_00222A50[0].f.b3) {
        return 2;
    }
    sceVu0CopyVector(&p, o);
    p.w = 1.0f;
    sceVu0ApplyMatrix(&p, m, &p);
    sceVu0ApplyMatrix(&p, &mdl_draw_with_overlay_bss_002F15C0, &p);
    q.x = p.x + -u->x * len;
    q.y = p.y + -u->y * len;
    q.z = p.z + -u->z * len;
    p.z = -p.z;
    q.z = -q.z;
    f = fr->f;
    k = fr->n - r;
    a = -p.z;
    b = -q.z;
    if (a <= k) {
        if (b <= k) {
            return -1;
        }
        c = 1;
        s = (k + p.z) / (q.z - p.z);
        p.x = p.x - s * (q.x - p.x);
        p.y = p.y - s * (q.y - p.y);
        p.z = -k;
        d = -t1 * s;
        t0 += d;
        t1 -= d;
    } else if (b <= k) {
        c = 1;
        s2 = (k + p.z) / (q.z - p.z);
        q.x = p.x - s2 * (q.x - p.x);
        q.y = p.y - s2 * (q.y - p.y);
        q.z = -k;
        t1 = -t1 * s2;
    }
    k = f + r;
    if (!(a < k)) {
        if (!(b < k)) {
            return -1;
        }
        c = 1;
        s = (k + p.z) / (q.z - p.z);
        p.x = p.x - s * (q.x - p.x);
        p.y = p.y - s * (q.y - p.y);
        p.z = -k;
        d = -t1 * s;
        t0 += d;
        t1 -= d;
    } else if (!(b < k)) {
        c = 1;
        s2 = (k + p.z) / (q.z - p.z);
        t1 = -t1 * s2;
        q.x = p.x - s2 * (q.x - p.x);
        q.y = p.y - s2 * (q.y - p.y);
        q.z = -k;
    }
    k = -r;
    pa = pl[0];
    pb = pl[1];
    d1 = pa * p.x - pb * p.z;
    d2 = pa * q.x - pb * q.z;
    if (d1 <= k) {
        if (d2 <= k) {
            return -1;
        }
        c = 1;
        s = (k - d1) / (d2 - d1);
        p.x = p.x + s * (q.x - p.x);
        d = t1 * s;
        t0 += d;
        t1 -= d;
        p.y = p.y + s * (q.y - p.y);
        p.z = p.z + s * (q.z - p.z);
    } else if (d2 <= k) {
        c = 1;
        s2 = (k - d1) / (d2 - d1);
        q.x = p.x + s2 * (q.x - p.x);
        q.y = p.y + s2 * (q.y - p.y);
        q.z = p.z + s2 * (q.z - p.z);
        t1 = t1 * s2;
    }
    d1 = -pa * p.x - pb * p.z;
    d2 = -pa * q.x - pb * q.z;
    if (d1 <= k) {
        if (d2 <= k) {
            return -1;
        }
        c = 1;
        s = (k - d1) / (d2 - d1);
        p.x = p.x + s * (q.x - p.x);
        d = t1 * s;
        t0 += d;
        t1 -= d;
        p.y = p.y + s * (q.y - p.y);
        p.z = p.z + s * (q.z - p.z);
    } else if (d2 <= k) {
        c = 1;
        s2 = (k - d1) / (d2 - d1);
        q.x = p.x + s2 * (q.x - p.x);
        q.y = p.y + s2 * (q.y - p.y);
        q.z = p.z + s2 * (q.z - p.z);
        t1 = t1 * s2;
    }
    pc = pl[2];
    pd = pl[3];
    e1 = -pc * p.y - pd * p.z;
    e2 = -pc * q.y - pd * q.z;
    if (e1 <= k) {
        if (e2 <= k) {
            return -1;
        }
        c = 1;
        s = (k - e1) / (e2 - e1);
        p.x = p.x + s * (q.x - p.x);
        d = t1 * s;
        t0 += d;
        t1 -= d;
        p.y = p.y + s * (q.y - p.y);
        p.z = p.z + s * (q.z - p.z);
    } else if (e2 <= k) {
        c = 1;
        s2 = (k - e1) / (e2 - e1);
        q.x = p.x + s2 * (q.x - p.x);
        q.y = p.y + s2 * (q.y - p.y);
        q.z = p.z + s2 * (q.z - p.z);
        t1 = t1 * s2;
    }
    e1 = pc * p.y - pd * p.z;
    e2 = pc * q.y - pd * q.z;
    if (e1 <= k) {
        if (e2 <= k) {
            return -1;
        }
        c = 1;
        s = (k - e1) / (e2 - e1);
        p.x = p.x + s * (q.x - p.x);
        d = t1 * s;
        t0 += d;
        p.y = p.y + s * (q.y - p.y);
        t1 -= d;
        p.z = p.z + s * (q.z - p.z);
    } else if (e2 <= k) {
        c = 1;
        s2 = (k - e1) / (e2 - e1);
        q.x = p.x + s2 * (q.x - p.x);
        q.y = p.y + s2 * (q.y - p.y);
        q.z = p.z + s2 * (q.z - p.z);
        t1 = t1 * s2;
    }
    fr->t0 = t0;
    fr->t1 = t1;
    return c == 0 ? 0 : 2;
}

/* mdl_draw_with_overlay */

void Mdl_DrawWithOverlay(MdlRes *obj, MdlInst *oth, s8 *ctx, Vec *src) {
    u32 n;
    s32 j;
    s32 *base;
    u32 i;
    s8 m;
    Ent_mdl_draw_with_overlay *t;
    MdlMesh *pe;
    s32 *pp;
    u8 *e;
    s8 r;
    f32 a;
    f32 b;
    f32 k;
    f32 k2;
    f32 s;
    f32 s2;
    Z z;
    Vec u;
    Fr_mdl_draw_with_overlay fr;
    Vec v;
    Rec rec;

    if (D_00222A50[0].f.b6) {
        return;
    }
    if (!oth->x24.f.b1) {
        return;
    }
    if (!obj->x1E) {
        return;
    }
    v.x = src->x;
    v.y = src->y;
    v.z = src->z;
    v.w = 0.0f;
    sceVu0Normalize(&v, &v);
    u.x = mdl_draw_with_overlay_bss_002F15C0.m[0].x * v.x +
          mdl_draw_with_overlay_bss_002F15C0.m[1].x * v.y +
          mdl_draw_with_overlay_bss_002F15C0.m[2].x * v.z;
    u.y = mdl_draw_with_overlay_bss_002F15C0.m[0].y * v.x +
          mdl_draw_with_overlay_bss_002F15C0.m[1].y * v.y +
          mdl_draw_with_overlay_bss_002F15C0.m[2].y * v.z;
    u.z = mdl_draw_with_overlay_bss_002F15C0.m[0].z * v.x +
          mdl_draw_with_overlay_bss_002F15C0.m[1].z * v.y +
          mdl_draw_with_overlay_bss_002F15C0.m[2].z * v.z;
    sceVu0Normalize(&u, &u);
    u.w = 2.0f * (D_00222A50[0].f.b3 ? 500.0f : obj->v.w);
    s = tanf(1.5f * (3.1415927f * D_00222A40[0]) / 360.0f);
    k = 1.0f / s;
    k2 = k * k;
    s2 = 0.48999998f;
    s2 = __rsqrt(1.0f, k2 + s2);
    s = __rsqrt(1.0f, 1.0f + k2);
    fr.x120 = k * s;
    fr.x128 = k * s2;
    fr.x118 = game_main_sdata_00201C18;
    fr.x124 = s;
    fr.x12C = 0.7f * s2;
    fr.x11C = game_main_sdata_00201C1C;
    if (D_00222A50[0].f.b3) {
        m = 2;
    } else {
        m = Mdl_ClipFrustum(ctx + 0x200, obj, &u, (f32 *)((u8 *)&fr + 0x10), &fr);
        if (m < 0) {
            return;
        }
        u.w = u.w * (fr.x110 + fr.x114);
    }
    ScreenFx_DrawRestore();
    base = (s32 *)*obj->basep;
    pe = obj->meshes;
    n = obj->meshCount;
    i = 0;
    pp = (s32 *)((u8 *)&pe[n] + obj->motionCount * 8 + obj->x18 * 4 + obj->x1C * 0x50);
    for (; i < n; i++, pe++, pp++) {
        b = u.w;
        a = 0.0f;
        e = ctx + (i + 1) * 0x140;
        if (((Flags8 *)(e + 0x1F8))->f.b3) {
            continue;
        }
        if (((Flags8 *)(e + 0x1F8))->f.b5) {
            continue;
        }
        {
            t = (Ent_mdl_draw_with_overlay *)((u8 *)base + pe->geom);
            if ((t->xF & 1) && m == 2) {
                r = Mdl_ClipFrustum(e + 0xC0, (u8 *)t + 0x10, &u, (f32 *)((u8 *)&fr + 0x10), &fr);
                if (r < 0) {
                    continue;
                }
                a = u.w * fr.x110;
                b = u.w * fr.x114;
            }
            z.x = 0;
            Mdl_EmitStrip((void *)t, (void *)oth, ctx, *(MdlDrawMode *)&z);
            Tex_FlushAll();
            rec.o = obj;
            rec.p = oth;
            rec.i = i;
            rec.e = (u8 *)base + *pp;
            v.w = u.w;
            sceVu0CopyVector(&rec.v, &v);
            rec.a = a;
            rec.b = b;
            rec.n = obj->basep[1] - obj->basep[0];
            ScreenFx_DrawModelOverlay(&rec);
        }
    }
    ScreenFx_DrawLetterbox();
}

/* mdl_draw_meshes */
/* Draws every mesh of a model: the loop form of Mdl_DrawMeshesB (model_draw.c),
 * same types; the second mesh is drawn with blend bit a6 set, the others with the
 * caller's flags (sv). */

void Mdl_DrawMeshes(MdlRes *o, MdlInst *s1, MdlFrame *k2, MdlDrawMode a) {
    Vec V;
    Vec W;
    MdlDrawFlags fl;
    MdlDrawMode sv;
    AU_mdl_draw_meshes b;
    MdlDrawFlags g;
    s8 *base;
    MdlMesh *ents;
    s8 *hb;
    MdlBone *jt;
    s32 res;
    s8 *q;
    u32 hdr;
    s8 *ji;
    s32 sz;
    u32 i;
    u8 k;
    s32 r;
    Hd_mdl_draw_meshes *h;
    s8 *p;

    base = (s8 *)o->file->data;
    sz = o->file->x4 - (s32)base;
    hb = base + o->materials;
    ents = o->meshes;
    jt = k2->bones;
    res = 2;
    sv = a;
    fl.w = 0;
    fl.f.b0 = 1;
    fl.f.b1 = 0;
    fl.f.b2 = 0;
    fl.f.b3 = 0;
    fl.f.b4 = 1;
    fl.f.b5 = 0;
    fl.f.b6 = 0;
    fl.f.b7 = 0;
    fl.f.c0 = a.c5;
    if (s1->g6) {
        return;
    }
    b.a = a;
    model_emit_sbss_00202008 = model_emit_sbss_00201F4C;
    if (!D_00222A50[0].f.b1 && !(b.b.x7 | b.b.x11 | b.b.x12) && o->b6) {
        model_emit_sbss_00202008 = model_draw_sbss_00201F48;
    }
    if (!s1->g1) {
        return;
    }
    if (o->motionCount == 0) {
        if (D_00222A50[0].f.b3) {
            res = 2;
        } else {
            sceVu0CopyVector(&V, o);
            V.w = 1.0f;
            sceVu0ApplyMatrix(&V, &jt->m, &V);
            V.w = o->v.w * jt->scale;
            res = Gfx_SphereInFrustum(&V);
        }
        if (res < 0) {
            return;
        }
    }
    i = 0;
    if (i < o->meshCount) {
        do {
            if (i == 1) {
                a.a6 = 1;
                Mdl_SetBlendMode(a);
            } else {
                a = sv;
                Mdl_SetBlendMode(sv);
            }
            r = res;
            k = i;
            p = base + ents[k].geom;
            q = base + ents[k].material;
            ji = (s8 *)k2 + (k + 1) * 0x140;
            hdr = *(u16 *)p;
            h = (Hd_mdl_draw_meshes *)p;
            if (((MdlBone *)(ji + 0xC0))->f3) {
                continue;
            }
            if (((MdlBone *)(ji + 0xC0))->f5) {
                continue;
            }
            p += 0x10;
            if (h->xF & 1) {
                if (r == 2) {
                    if (D_00222A50[0].f.b3) {
                        r = 2;
                    } else {
                        sceVu0CopyVector(&W, &h->v10);
                        W.w = 1.0f;
                        sceVu0ApplyMatrix(&W, &((MdlBone *)(ji + 0xC0))->m, &W);
                        W.w = h->v10.w * (&k2->bones[k] + 1)->scale;
                        r = Gfx_SphereInFrustum(&W);
                    }
                    if (r < 0) {
                        continue;
                    }
                }
                p += 0x10;
            }
            Mdl_EmitStrip((void *)h, (void *)s1, (void *)k2, a);
            if (h->xA != 0xFFFF || !s1->g3) {
                Mdl_BindTexture(o, s1, hb + (u16)h->xA * 64, sz, &fl.f);
                g = fl;
                if (r < 2 && !g.f.b5) {
                    Mdl_EmitPolys((void *)h, (void *)p, (void *)q, hdr, sz, g);
                } else {
                    Mdl_EmitMeshVu1B((void *)h, p, (void *)q, hdr, &jt[k] + 1, r, sz, g);
                }
            } else {
                Mdl_EmitMeshVu1((void *)h, (void *)p, (void *)q, hdr, &jt[k] + 1, r, sz, (void *)hb,
                        (s32)o, (s32)s1, fl);
            }
        } while (++i < o->meshCount);
    }
}

/* model_draw */

void Mdl_DrawMeshesB(MdlRes *o, MdlInst *s1, MdlFrame *k2, MdlDrawMode a) {
    Vec V;
    Vec W;
    MdlDrawFlags fl;
    AU_model_draw b;
    MdlDrawFlags g;
    s8 *base;
    MdlMesh *ents;
    s8 *hb;
    MdlBone *jt;
    s32 res;
    s8 *q;
    u32 hdr;
    u8 on;
    s8 *ji;
    s32 sz;
    u32 i;
    u8 k;
    s32 r;
    Hd_model_draw *h;
    s8 *p;

    base = (s8 *)o->file->data;
    sz = o->file->x4 - (s32)base;
    hb = base + o->materials;
    ents = o->meshes;
    jt = k2->bones;
    res = 2;
    fl.w = 0;
    fl.f.b0 = 1;
    fl.f.b1 = 0;
    fl.f.b2 = 0;
    fl.f.b3 = 0;
    fl.f.b4 = 1;
    fl.f.b5 = 0;
    fl.f.b6 = D_00222A50[0].f.b4;
    fl.f.b7 = 0;
    fl.f.c0 = a.c5;
    if (s1->g6 == 0) {
        b.a = a;
        model_emit_sbss_00202008 = model_emit_sbss_00201F4C;
        if (!D_00222A50[0].f.b1 && !(b.b.x7 | b.b.x11 | b.b.x12) && o->b6) {
            model_emit_sbss_00202008 = model_draw_sbss_00201F48;
        }
        if (!s1->g1) {
            return;
        }
        if (o->motionCount == 0 && !s1->h0) {
            if (D_00222A50[0].f.b3) {
                res = 2;
            } else {
                sceVu0CopyVector(&V, o);
                V.w = 1.0f;
                sceVu0ApplyMatrix(&V, &jt->m, &V);
                V.w = o->v.w * jt->scale;
                res = Gfx_SphereInFrustum(&V);
            }
            if (res < 0) {
                return;
            }
        }
        if (a.c4) {
            a.c1 = 0;
            a.a6 = 1;
            fl.f.b7 = 1;
        }
        Mdl_SetBlendMode(a);
        i = 0;
        if (i < o->meshCount) {
            on = a.c3;
            do {
                if (i == 0 && on) {
                    continue;
                }
                r = res;
                k = i;
                p = base + ents[k].geom;
                q = base + ents[k].material;
                ji = (s8 *)k2 + (k + 1) * 0x140;
                hdr = *(u16 *)p;
                h = (Hd_model_draw *)p;
                if (((MdlBone *)(ji + 0xC0))->f3) {
                    continue;
                }
                if (((MdlBone *)(ji + 0xC0))->f5) {
                    continue;
                }
                p += 0x10;
                if (h->xF & 1) {
                    if (r == 2) {
                        if (D_00222A50[0].f.b3) {
                            r = 2;
                        } else {
                            sceVu0CopyVector(&W, &h->v10);
                            W.w = 1.0f;
                            sceVu0ApplyMatrix(&W, &((MdlBone *)(ji + 0xC0))->m, &W);
                            W.w = h->v10.w * (&k2->bones[k] + 1)->scale;
                            r = Gfx_SphereInFrustum(&W);
                        }
                        if (r < 0) {
                            continue;
                        }
                    }
                    p += 0x10;
                }
                Mdl_EmitStrip((void *)h, (void *)s1, (void *)k2, a);
                if (h->xA != 0xFFFF || !s1->g3) {
                    Mdl_BindTexture(o, s1, hb + (u16)h->xA * 64, sz, &fl.f);
                    g = fl;
                    if (r < 2 && !g.f.b5) {
                        Mdl_EmitPolys((void *)h, (void *)p, (void *)q, hdr, sz, g);
                    } else {
                        Mdl_EmitMeshVu1B((void *)h, p, (void *)q, hdr, &jt[k] + 1, r, sz, g);
                    }
                } else {
                    Mdl_EmitMeshVu1((void *)h, (void *)p, (void *)q, hdr, (&jt[k] + 1), r, sz,
                            (void *)hb, (s32)o, (s32)s1, fl);
                }
            } while (++i < o->meshCount);
        }
    }
}

static inline s32 chk(MdlDrawMode q) {
    return q.f.b | q.f.c | q.f.d;
}

void Mdl_DrawMeshesC(MdlRes *o, MdlInst *b, s8 *c, s32 n, MdlDrawMode p, s32 flag) {
    s8 *base;
    MdlMesh *e;
    MdlMesh *ep;
    s8 *tbl;
    s8 *cc;
    s8 *fp;
    u32 d0;
    u8 idx;
    s32 len;
    s8 *ce;
    s32 r;
    s8 *s0;
    Ent *h;
    s32 k;
    MdlDrawFlags l;
    MdlDrawMode sv;
    MdlDrawMode q;
    MdlDrawFlags l2;
    Vec v;

    base = (s8 *)o->basep[0];
    ep = o->meshes;
    tbl = base + o->materials;
    len = o->basep[1] - (s32)base;
    cc = c + 0xC0;
    r = 2;
    l.w = 0;
    l.f.b0 = 1;
    l.f.b1 = 0;
    l.f.b2 = 0;
    l.f.b3 = 0;
    l.f.b4 = 1;
    l.f.b5 = 0;
    l.f.b6 = D_00222A50[0].f.b4;
    idx = flag;
    l.f.b7 = idx;
    if (b->x24hi) {
        return;
    }
    q = p;
    model_emit_sbss_00202008 = model_emit_sbss_00201F4C;
    if (!D_00222A50[0].f.b1 && !(q.f.b | q.f.c | q.f.d) && o->b6) {
        model_emit_sbss_00202008 = model_draw_sbss_00201F48;
    }
    if (!b->x24.f.b1) {
        return;
    }
    if (flag) {
        sv = p;
        p.f.g1 = 0;
        Mdl_SetBlendMode(p);
        p = sv;
    } else {
        Mdl_SetBlendMode(p);
    }
    idx = n;
    e = ep + idx;
    ce = c + (idx + 1) * 0x140;
    s0 = base + e->geom;
    fp = base + e->material;
    d0 = *(u16 *)s0;
    h = (Ent *)s0;
    if (((Flags8 *)(ce + 0x1F8))->f.b3) {
        return;
    }
    if (((Flags8 *)(ce + 0x1F8))->f.b5) {
        return;
    }
    s0 += 0x10;
    if (h->xF & 1) {
        if (D_00222A50[0].f.b3) {
            r = 2;
        } else {
            sceVu0CopyVector(&v, &h->x10);
            v.w = 1.0f;
            sceVu0ApplyMatrix(&v, ce + 0xC0, &v);
            v.w = h->x10.w * *(f32 *)((u8 *)(idx * 0x140) + (s32)c + 0x334);
            r = Gfx_SphereInFrustum(&v);
        }
        if (r < 0) {
            return;
        }
        s0 += 0x10;
    }
    Mdl_EmitStrip((void *)h, (void *)b, (void *)c, p);
    k = h->xA;
    if (k != 0xFFFF || !b->x24.f.b3) {
        Mdl_BindTexture(o, b, tbl + (u16)k * 64, len, &l.f);
        l2 = l;
        if (r < 2 && !l2.f.b5) {
            Mdl_EmitPolys((void *)h, (void *)s0, (void *)fp, d0, len, l2);
        } else {
            Mdl_EmitMeshVu1B((void *)h, s0, (void *)fp, d0, (MdlBone *)(cc + idx * 0x140 + 0x140),
                    r, len, l2);
        }
    } else {
        Mdl_EmitMeshVu1((void *)h, (void *)s0, (void *)fp, d0, (void *)(cc + idx * 0x140 + 0x140),
                r, len, (void *)tbl, (s32)o, (s32)b, l);
    }
}

void Mdl_DrawMeshesD(MdlRes *o, MdlInst *p, s8 *a2, s32 idx, U u) {
    s32 size;
    s32 x0;
    MdlBone *m;
    s32 j;
    u16 hv;
    s32 off;
    MdlMesh *tbl;
    s32 k;
    Q_model_draw *e;
    s8 *q;
    s32 r;
    MdlFile *h;
    s32 base;
    s32 w;
    Vec v;
    MdlDrawFlags fl;
    U u2;
    MdlDrawFlags fl2;

    tbl = o->meshes;
    h = o->file;
    m = (MdlBone *)(a2 + 0xC0);
    x0 = h->data;
    size = h->x4 - x0;
    base = x0 + o->materials;
    fl.w = 0;
    fl.f.b0 = 1;
    fl.f.b1 = 0;
    fl.f.b2 = 0;
    fl.f.b3 = 0;
    fl.f.b4 = 1;
    fl.f.b5 = 0;
    fl.f.b6 = D_00222A50[0].f.b4;
    fl.f.b7 = 0;
    k = 2;
    if (p->x24hi != 0) {
        return;
    }
    u2 = u;
    model_emit_sbss_00202008 = model_emit_sbss_00201F4C;
    if (!D_00222A50[0].f.b1) {
        if ((u2.s.f | u2.s.g | u2.s.h) == 0 && o->b6) {
            model_emit_sbss_00202008 = model_draw_sbss_00201F48;
        }
    }
    if (!p->x24.f.b1) {
        return;
    }
    j = m[idx].index;
    q = (s8 *)(x0 + tbl[j].geom);
    e = (Q_model_draw *)q;
    r = x0 + tbl[j].material;
    w = *(u16 *)e;
    if (j == 0xFF) {
        return;
    }
    if (((Flags8 *)(a2 + idx * 0x140 + 0x1F8))->f.b3) {
        return;
    }
    if (((Flags8 *)(a2 + idx * 0x140 + 0x1F8))->f.b5) {
        return;
    }
    Mdl_SetBlendMode(*(MdlDrawMode *)&u);
    q += 0x10;
    if (e->xF & 1) {
        if (D_00222A50[0].f.b3) {
            k = 2;
        } else {
            sceVu0CopyVector(&v, &e->v10);
            v.w = 1.0f;
            sceVu0ApplyMatrix(&v, (s8 *)&m[idx], &v);
            v.w = e->v10.w * m[idx].scale;
            k = Gfx_SphereInFrustum(&v);
        }
        if (k < 0) {
            return;
        }
        q += 0x10;
    }
    Mdl_EmitStripD((void *)e, (s32)p, (void *)a2, idx, *(C *)&u);
    if ((hv = e->hA) != 0xFFFF || !p->x24.f.b3) {
        Mdl_BindTexture(o, p, (void *)(base + hv * 64), size, &fl);
        fl2 = fl;
        if (k < 2 && !fl2.f.b5) {
            Mdl_EmitPolys((void *)e, (void *)q, (void *)r, w, size, fl2);
        } else {
            Mdl_EmitMeshVu1B((void *)e, q, (void *)r, w, (MdlBone *)&m[idx], k, size, fl2);
        }
    } else {
        Mdl_EmitMeshVu1((void *)e, (void *)q, (void *)r, w, &m[idx], k, size, (void *)base, (s32)o,
                (s32)p, fl);
    }
}

/* mdl_emit_strip_d */
/* a view of MdlBone, not merged */

/* q.w[1] and q.w[3] are written through pointer locals taken at their first
 * use; that is what gives retail its saved-register order (p, w1, w3). */
void Mdl_EmitStripD(Obj *o, s32 a1, Base *bb, s32 idx, C c0) {
    Qword *p;
    u32 *w1;
    u32 *w3;
    s8 *e;
    C c;
    Qword q;
    Qword q2;
    u8 n;
    u32 x;
    s32 m;

    p = (Qword *)GsPkt_Alloc(((o->e & 7) != 0) + 5);
    q.q = 0;
    q.w[0] = 0x30000004;
    w1 = &q.w[1];
    *w1 = (s32)&bb->arr[idx] + bb->off;
    w3 = &q.w[3];
    *w3 = 0x6C040018;
    p[0].q = q.q;
    p++;
    if (o->e & 7) {
        n = o->e & 7;
        q.w[0] = ((n >> 2) + 1) | 0x30000000;
        *w1 = (s32)((s8 *)&bb->arr[o->i5] + 0x250) + bb->off;
        *w3 = (((n >> 2) + 1) << 16) | 0x6C000038;
        p[0].q = q.q;
        p++;
    }
    q.q = 0;
    q.w[0] = 0x10000001;
    *w3 = 0x6C010028;
    c = c0;
    m = c.s.m;
    x = m & 3;
    if (x == 0) {
        x = c.s.b11 ? 0x100 : (c.s.b12 ? 0x200 : 0);
    }
    x |= ((m >> 2) & 3) << 4;
    q2.w[0] = x;
    q2.w[1] = 0;
    q2.w[2] = 0;
    q2.w[3] = (D_00222A51[0].f.b3 ? 0 : 4) | (D_00222A50[0].f.b1 ? 8 : 0);
    p[0].q = q.q;
    p[1].q = q2.q;
    e = (s8 *)bb->arr[idx].v;
    sceVu0CopyVector((f32 *)e, matrix_from_data_001F2110);
    q.q = 0;
    q.w[0] = 0x30000001;
    *w1 = (s32)e + bb->off;
    *w3 = 0x6C010029;
    p[2].q = q.q;
    q.q = 0;
    q.w[0] = 0x10000000;
    *w3 = mdl_emit_strip_d_sbss_00201F54 | 0x15000000;
    p[3].q = q.q;
    GsPkt_Commit();
}

/* model_emit */
/* a view of MdlInst, not merged */
/* a view of MdlFrame, not merged */
/* a view of MdlInst, not merged */

void Mdl_EmitStrip(A0 *a0, A1_Mdl_EmitStrip *a1, A2_Mdl_EmitStrip *a2, MdlDrawMode a3) {
    Qword q;
    Qword r;
    MdlDrawMode s;
    u32 n;
    u32 p;
    u32 i;
    u32 t;
    u8 c;

    n = a0->f.hi;
    if (!a1->f.f.b5) {
        n = 0;
    }
    p = (u32)(Qword *)GsPkt_Alloc(n + 5 + (a0->f.lo != 0));
    q.q = 0;
    q.w[0] = 0x30000004;
    q.w[1] = (u32)&a2->e[a0->idx] + a2->base;
    q.w[3] = (0 * 4 + 0x18) | 0x6C040000;
    *(u128 *)p = q.q;
    p += 16;
    if (a2->e[a0->idx].x138.f.b6) {
        for (i = 0; i < n; i++) {
            q.w[0] = 0x30000004;
            q.w[1] = (u32)&a2->e[a0->idx] + a2->base;
            q.w[3] = ((i + 1) * 4 + 0x18) | 0x6C040000;
            *(u128 *)p = q.q;
            p += 16;
        }
    } else {
        for (i = 0; i < n; i++) {
            q.w[0] = 0x30000004;
            q.w[1] = (u32)&a2->e[a0->list[i]] + a2->base;
            q.w[3] = ((i + 1) * 4 + 0x18) | 0x6C040000;
            *(u128 *)p = q.q;
            p += 16;
        }
    }
    if ((c = a0->f.lo) != 0) {
        q.w[0] = ((c >> 2) + 1) | 0x30000000;
        q.w[1] = (u32)a2->e[a0->idx].x110 + a2->base;
        q.w[3] = (((a0->f.lo >> 2) + 1) << 16) | 0x6C000038;
        *(u128 *)p = q.q;
        p += 16;
    }
    q.q = 0;
    q.w[0] = 0x10000001;
    q.w[3] = 0x6C010028;
    s = a3;
    t = s.s.a & 3;
    if (t == 0) {
        t = s.s.b11 ? 0x100 : (s.s.b12 ? 0x200 : 0);
    }
    t |= ((s.s.a >> 2) & 3) << 4;
    r.w[0] = t;
    r.w[1] = a0->f.lo;
    r.w[2] = a0->f.mid;
    r.w[3] = n | (D_00222A51[0].f.b3 ? 0 : 4) | (D_00222A50[0].f.b1 ? 8 : 0);
    ((u128 *)p)[0] = q.q;
    ((u128 *)p)[1] = r.q;
    sceVu0CopyVector(a2->e[a0->idx].m, matrix_from_data_001F2110);
    q.q = 0;
    q.w[0] = 0x30000001;
    q.w[1] = (u32)a2->e[a0->idx].m + a2->base;
    q.w[3] = 0x6C010029;
    ((u128 *)p)[2] = q.q;
    q.q = 0;
    q.w[0] = 0x10000000;
    q.w[3] = mdl_emit_strip_d_sbss_00201F54 | 0x15000000;
    ((u128 *)p)[3] = q.q;
    GsPkt_Commit();
}

void Mdl_EmitMeshVu1(H_Mdl_EmitMeshVu1 *h, E2 *arr, u8 *verts, u32 n, MdlBone *mtx, s32 mode,
        s32 off, u8 *tex, s32 a8, s32 a9, MdlDrawFlags f) {
    E_Mdl_EmitMeshVu1 *e;
    s32 m;
    u32 i;
    u8 *vp;
    Qword *p;
    Qword q;
    Vec v;

    m = mode;
    for (i = 0; i < n; i++) {
        if (D_00222A18[0] != -1 && D_00222A18[0] != i) {
            continue;
        }
        if (h->b1) {
            m = mode;
            e = &arr[i].e;
            if (m == 2) {
                if (D_00222A50[0].f.b3) {
                    m = 2;
                } else {
                    sceVu0CopyVector(&v, &arr[i].v);
                    v.w = 1.0f;
                    sceVu0ApplyMatrix(&v, mtx, &v);
                    v.w = ((E2 *)e)->v.w * mtx->scale;
                    m = Gfx_SphereInFrustum(&v);
                }
                if (m < 0) {
                    continue;
                }
            }
        } else {
            e = &((E_Mdl_EmitMeshVu1 *)arr)[i];
        }
        vp = verts + e->x4 * 16;
        if (e->x0 != 0xFFFF) {
            Mdl_BindTexture((void *)a8, (void *)a9, (tex + e->x0 * 64), off, &f.f);
        }
        if (f.f.b5) {
            p = (Qword *)GsPkt_Alloc(4);
            q.q = 0;
            q.w[0] = 0x30000002;
            q.w[1] = (u32)&model_emit_bss_0042DDC0[(e->x2 << 5) | (f.f.b0 << 4) | (f.f.b1 << 3) |
                                                   (f.f.b4 << 2) | (f.f.b2 << 1) | f.f.b6];
            q.w[3] = 0x6C028000;
            p[0].q = q.q;
            q.q = 0;
            q.w[0] = 0x30000002;
            q.w[1] = (u32)&model_emit_bss_0042D8C0[e->x2];
            q.w[3] = 0x6C0200A6;
            p[1].q = q.q;
            q.q = 0;
            q.w[0] = e->x8 | 0x30000000;
            q.w[1] = (u32)(vp + off);
            p[2].q = q.q;
            q.q = 0;
            q.w[0] = 0x10000000;
            q.w[3] = 0x10000000;
            q.w[2] = model_emit_sbss_00201F50 | 0x15000000;
            p[3].q = q.q;
            GsPkt_Commit();
        } else {
            p = (Qword *)GsPkt_Alloc(3);
            q.q = 0;
            q.w[0] = 0x30000002;
            q.w[1] = (u32)&model_emit_bss_0042DDC0[(e->x2 << 5) | (f.f.b0 << 4) | (f.f.b1 << 3) |
                                                   (f.f.b4 << 2) | (f.f.b2 << 1) | f.f.b6];
            q.w[3] = 0x6C028000;
            p[0].q = q.q;
            q.q = 0;
            q.w[0] = e->x8 | 0x30000000;
            q.w[1] = (u32)(vp + off);
            p[1].q = q.q;
            q.q = 0;
            q.w[0] = 0x10000000;
            if (m < 2) {
                q.w[3] = 0x10000000;
                q.w[2] = model_emit_sbss_00202008 | 0x15000000;
            } else {
                q.w[3] = 0x10000000;
                q.w[2] = model_emit_sbss_00201F4C | 0x15000000;
            }
            p[2].q = q.q;
            GsPkt_Commit();
        }
    }
}

void Mdl_EmitMeshVu1B(
        P_model_emit *pp, s8 *a1, Vec *fp, u32 n, MdlBone *mt, s32 mode, s32 off, MdlDrawFlags f) {
    Qword tag;
    Vec v;
    f32 t;
    H_Mdl_EmitMeshVu1B *e;
    s32 cur;
    u32 k;
    Qword *q;

    cur = mode;
    for (k = 0; k < n; k++) {
        if (D_00222A18[0] != -1 && D_00222A18[0] != k) {
            continue;
        }
        if (pp->xF.f.b1) {
            e = &((E32_Mdl_EmitMeshVu1B *)a1)[k].h;
            cur = mode;
            if (mode == 2) {
                if (D_00222A50[0].f.b3) {
                    cur = 2;
                } else {
                    sceVu0CopyVector(&v, &((E32_Mdl_EmitMeshVu1B *)a1)[k].x10);
                    v.w = 1.0f;
                    sceVu0ApplyMatrix(&v, mt, &v);
                    t = ((E32_Mdl_EmitMeshVu1B *)a1)[k].x10.w;
                    v.w = t * mt->scale;
                    cur = Gfx_SphereInFrustum(&v);
                }
                if (cur < 0) {
                    continue;
                }
            }
        } else {
            e = &((H_Mdl_EmitMeshVu1B *)a1)[k];
        }
        if (f.f.b5) {
            s8 *base = (s8 *)&fp[e->x4];

            q = (Qword *)GsPkt_Alloc(4);
            tag.q = 0;
            tag.w[0] = 0x30000002;
            tag.w[1] = (u32)model_emit_bss_0042DDC0[(e->x2 << 5) | (f.f.b0 << 4) | (f.f.b1 << 3) |
                                                    (f.f.b4 << 2) | (f.f.b2 << 1) | f.f.b6];
            tag.w[3] = 0x6C028000;
            q[0].q = tag.q;
            tag.q = 0;
            tag.w[0] = 0x30000002;
            tag.w[1] = (u32)model_emit_bss_0042D8C0[e->x2];
            tag.w[3] = 0x6C0200A6;
            q[1].q = tag.q;
            tag.q = 0;
            tag.w[0] = e->x8 | 0x30000000;
            tag.w[1] = (u32)(base + off);
            q[2].q = tag.q;
            tag.q = 0;
            tag.w[0] = 0x10000000;
            tag.w[3] = 0x10000000;
            tag.w[2] = model_emit_sbss_00201F50 | 0x15000000;
            q[3].q = tag.q;
            GsPkt_Commit();
        } else {
            s8 *base = (s8 *)&fp[e->x4];

            q = (Qword *)GsPkt_Alloc(3);
            tag.q = 0;
            tag.w[0] = 0x30000002;
            tag.w[1] = (u32)model_emit_bss_0042DDC0[(e->x2 << 5) | (f.f.b0 << 4) | (f.f.b1 << 3) |
                                                    (f.f.b4 << 2) | (f.f.b2 << 1) | f.f.b6];
            tag.w[3] = 0x6C028000;
            q[0].q = tag.q;
            tag.q = 0;
            tag.w[0] = e->x8 | 0x30000000;
            tag.w[1] = (u32)(base + off);
            q[1].q = tag.q;
            tag.q = 0;
            tag.w[0] = 0x10000000;
            if (cur < 2) {
                tag.w[3] = 0x10000000;
                tag.w[2] = model_emit_sbss_00202008 | 0x15000000;
            } else {
                tag.w[3] = 0x10000000;
                tag.w[2] = model_emit_sbss_00201F4C | 0x15000000;
            }
            q[2].q = tag.q;
            GsPkt_Commit();
        }
    }
}

void Mdl_EmitPolys(Obj_Mdl_EmitPolys *a0, E16 *a1, u8 *a2, u32 cnt, s32 off, MdlDrawFlags f) {
    E16 *e;
    u32 i;
    u8 *ad;
    Qword *p;
    Qword q;
    s32 idx = D_00222A18[0];

    if (idx == -1) {
        p = (Qword *)GsPkt_Alloc(cnt * 2 + 1);
        for (i = 0; i < cnt; i++) {
            if ((*(Obj_Mdl_EmitPolys *volatile *)&a0)->f.b1) {
                e = (E16 *)&((E32_Mdl_EmitPolys *)a1)[i];
            } else {
                e = &a1[i];
            }
            ad = a2 + e->x4 * 16;
            q.q = 0;
            q.w[0] = 0x30000002;
            q.w[1] = (u32)&model_emit_bss_0042DDC0[e->x2 << 5 | f.f.b0 << 4 | f.f.b1 << 3 |
                                                   f.f.b4 << 2 | f.f.b2 << 1 | f.f.b6];
            if (i != 0) {
                q.w[2] = model_emit_sbss_00202008 | 0x15000000;
            }
            q.w[3] = 0x6C028000;
            p[0].q = q.q;
            q.q = 0;
            q.w[0] = e->x8 | 0x30000000;
            q.w[1] = (u32)(ad + off);
            p[1].q = q.q;
            p += 2;
            if (i == cnt - 1) {
                q.q = 0;
                q.w[0] = 0x10000000;
                q.w[3] = 0x10000000;
                q.w[2] = model_emit_sbss_00202008 | 0x15000000;
                p[0].q = q.q;
                p++;
            }
        }
        GsPkt_Commit();
    } else if (idx < (s32)cnt) {
        e = a0->f.b1 ? (E16 *)&((E32_Mdl_EmitPolys *)a1)[idx] : &a1[idx];
        p = (Qword *)GsPkt_Alloc(3);
        ad = a2 + e->x4 * 16;
        q.q = 0;
        q.w[0] = 0x30000002;
        q.w[1] = (u32)&model_emit_bss_0042DDC0[e->x2 << 5 | f.f.b0 << 4 | f.f.b1 << 3 |
                                               f.f.b4 << 2 | f.f.b2 << 1 | f.f.b6];
        q.w[3] = 0x6C028000;
        p[0].q = q.q;
        q.q = 0;
        q.w[0] = e->x8 | 0x30000000;
        q.w[1] = (u32)(ad + off);
        p[1].q = q.q;
        q.q = 0;
        q.w[0] = 0x10000000;
        q.w[3] = 0x10000000;
        q.w[2] = model_emit_sbss_00202008 | 0x15000000;
        p[2].q = q.q;
        GsPkt_Commit();
    }
}

void Mdl_SetBlendMode(MdlDrawMode a) {
    switch ((a.a5 ? 2 : 0) | (a.a6 ? 1 : 0)) {
    case 0:
        GsPkt_BeginAD();
        GsPkt_SetReg(0x47, ((u64)model_emit_sdata_00201CBC[a.c1] << 4) | 0x5000D);
        GsPkt_SetReg(0x49, 0);
        GsPkt_EndAD();
        break;
    case 1:
        GsPkt_BeginAD();
        GsPkt_SetReg(0x47, 0x51001);
        GsPkt_SetReg(0x49, 0);
        GsPkt_EndAD();
        break;
    case 2:
        GsPkt_BeginAD();
        GsPkt_SetReg(0x47, ((u64)model_emit_sdata_00201CBC[a.c1] << 4) | 0x3000D);
        GsPkt_SetReg(0x49, 0);
        GsPkt_EndAD();
        break;
    case 3:
        GsPkt_BeginAD();
        GsPkt_SetReg(0x47, 0x31001);
        GsPkt_SetReg(0x49, 0);
        GsPkt_EndAD();
        break;
    }
}

void Mdl_SetDrawFlag(s32 o_in, s32 v, s32 f_in) {
    Obj_Mdl_SetDrawFlag *o = (Obj_Mdl_SetDrawFlag *)o_in;
    int f = (int)f_in;

    o->v = v;
    o->f = f;
}

void Mdl_BindTexture(
        MdlRes *a0, A1_Mdl_BindTexture *a1, A2_Mdl_BindTexture *a2, s32 a3, F_Mdl_BindTexture *f) {
    Qword tag1;
    Vec p;
    Qword tag2;
    union {
        u64 d;
        u32 w[2];
        u8 b[8];
    } n;
    union {
        u32 w;
        u8 b[4];
    } m;
    Qword *q;

    if (D_00222A51[0].f.b6) {
        a2 = D_00222790;
    }
    if (f->b7) {
        f->b2 = 1;
        f->b3 = 0;
        f->b6 = 0;
    }
    if (!D_00222A50[0].f.b2) {
        q = (Qword *)GsPkt_Alloc(1);
        tag1.q = 0;
        tag1.w[1] = (u32)((s8 *)a2 + a3);
        tag1.w[0] = 0x30000002;
        tag1.w[3] = 0x6D040054;
        q->q = tag1.q;
        GsPkt_Commit();
    } else {
        q = (Qword *)GsPkt_Alloc(1);
        tag2.q = 0;
        tag2.w[1] = (u32)((s8 *)a2 + a3);
        tag2.w[0] = 0x30000001;
        tag2.w[3] = 0x6D020054;
        q->q = tag2.q;
        GsPkt_Commit();
    }
    f->b1 = 0;
    f->b0 = a2->g1;
    if (f->b7) {
        GsPkt_BeginAD();
        GsPkt_SetReg(0x42, 0x44);
        GsPkt_EndAD();
    } else {
        f->b2 = a2->g2;
        if (f->b2) {
            GsPkt_BeginAD();
            GsPkt_SetReg(0x42, (u64)a2->A | ((u64)a2->B << 2) | ((u64)a2->C << 4) |
                                       ((u64)a2->D << 6) | ((u64)a2->fix << 32));
            GsPkt_EndAD();
        }
    }
    if (f->b6) {
        GsPkt_BeginAD();
        GsPkt_SetReg(0x42, 0x44);
        GsPkt_EndAD();
    }
    if (a1->g4) {
        f->b5 = 0;
        if (a2->x28 != (u64)-1) {
            if (a2->x38 == 0) {
                if (a0->x2C) {
                    a2->x38 = (Tex *)Tex_Find(a2->x28, (s32 **)(a0->x2C));
                }
                if (a2->x38 == 0 && a0->b4) {
                    a2->x38 = (Tex *)Tex_Find(a2->x28, (s32 **)(a0->basei));
                }
                if (a2->x38 == 0) {
                    a2->x38 = (Tex *)Tex_FindByHash(a2->x28);
                }
            }
            if (a2->x38) {
                Tex_Bind(a2->x38);
                if (a2->x38->t == 3) {
                    a2->x38 = 0;
                }
                f->b1 = 1;
            }
        }
        if (!f->c0) {
            if (a2->x30 != (u64)-1) {
                n.d = a2->x30;
                if (n.w[0] ==
                        (texture_find_rodata_001FB8F8[0] | (texture_find_rodata_001FB8F8[1] << 8) |
                                (texture_find_rodata_001FB8F8[2] << 16) |
                                (texture_find_rodata_001FB8F8[3] << 24))) {
                    p.x = 0.000244140625f * a2->x;
                    p.y = 0.000244140625f * a2->y;
                    p.z = 0.000244140625f * a2->z;
                    p.w = 0.0f;
                    m.b[3] = n.b[4] - '0';
                    m.b[2] = n.b[5] - '0';
                    m.b[1] = n.b[6] - '0';
                    m.b[0] = n.b[7] - '0';
                    if (Fx_DrawSprites(m.w, model_layer_sbss_00201FF0, &p)) {
                        f->b5 = 1;
                    }
                }
            }
        }
    }
    if (f->b3 != a2->g3) {
        f->b3 = a2->g3;
        GsPkt_BeginAD();
        GsPkt_SetReg(0x49, f->b3);
        GsPkt_EndAD();
    }
}

/* texture_load */

MdlRes **Tex_LoadArchive(s32 p_in, s32 *r_in) {
    Pool *p = (Pool *)p_in;
    Res **r = (Res **)r_in;
    s32 size;
    MdlRes **h;
    Hdr_texture_load *hdr;

    hdr = (Hdr_texture_load *)((s8 *)*r + 0x10);
    hdr = (Hdr_texture_load *)((s32)hdr + 0x10 + ((*r)->f1C + 0xF & ~0xF));
    size = hdr->fB * 8 +
           (hdr->fE * 4 + (hdr->fA * 0x50 + (hdr->f6 * 4 + (hdr->f0 * 16 + 0x40 + hdr->f2 * 8))));
    h = (MdlRes **)Pool_Alloc((void *)(p->f0), size);
    if (h == 0) {
        return 0;
    }
    Pool_ArrayAppend(p->f4, h);
    memset(*h, 0, size);
    ((Res **)(*h)->base) = r;
    (*h)->meshCount = hdr->f0;
    (*h)->motionCount = hdr->f2;
    (*h)->x18 = hdr->f6;
    (*h)->x1C = hdr->fA;
    (*h)->x1E = hdr->fE;
    (*h)->x20 = hdr->fB;
    (*h)->x1A = hdr->f8;
    (*h)->refCountu = 0;
    (*h)->x2C = 0;
    (*h)->flags = 0;
    (*h)->kind = hdr->fC.type;
    (*h)->b6 = 0;
    if (hdr->fC.type == 1 && !hdr->fD.a && !hdr->fD.b) {
        (*h)->b6 = 1;
    }
    (*h)->b3 = 0;
    Mdl_Relocate(*r, *h);
    return h;
}

/* tex_load_animated */

static inline void *chunkData(Hdr_tex_load_animated *h) {
    Sub_tex_load_animated *s = &h->sub;

    return (void *)((s32)(s + 1) + ((s->size + 15) & ~15));
}

void Tex_LoadAnimated(
        PoolContext pool, Hdr_tex_load_animated **sourceHandle, Blk ***a2, s32 **a3, s32 **a4) {
    s8 *entry;
    s32 sourceAddress;
    u32 i;
    u32 j;
    Hdr_tex_load_animated *chunk;
    Hdr_tex_load_animated *child;
    Blk *texture;
    Info *info;
    Hdr_tex_load_animated *animation;
    Hdr_tex_load_animated *root;
    s32 **o1;
    s32 **o2;
    Blk ***o0;
    const s8 *d1;
    const s8 *d2;
    const s8 *d3;
    s32 size;

    sourceAddress = (s32)sourceHandle;
    i = 0;
    root = *(Hdr_tex_load_animated **)sourceAddress;
    chunk = (Hdr_tex_load_animated *)((s8 *)root + root->off);
    if (i < root->cnt) {
        o0 = a2;
        o1 = a3;
        o2 = a4;
        d1 = texture_find_rodata_001FB901;
        d2 = texture_find_rodata_001FB902;
        d3 = texture_find_rodata_001FB903;
        do {
            switch (chunk->magic) {
            case 0x494F5453: /* STOI */
                child = (Hdr_tex_load_animated *)((s8 *)chunk + chunk->off);
                for (j = 0; j < chunk->cnt;
                        j++, child = (Hdr_tex_load_animated *)((s8 *)child + child->next)) {
                    switch (child->magic) {
                    case 0x4D415453: /* STAM */
                        animation = (Hdr_tex_load_animated *)Node_FindById(
                                (void *)(child), (s32)(texture_find_rodata_001FB900[0] |
                                                         (*d1 << 8) | (*d2 << 16) | (*d3 << 24)));
                        info = (Info *)chunkData(child);
                        size = info->x0 * 16 + 0x40 + info->x2 * 8 + info->x6 * 4 +
                               info->xA * 0x50 + info->xE * 4;
                        texture = (MdlRes **)Pool_Alloc((void *)(pool->poolId), size);
                        entry = (s8 *)texture;
                        Pool_ArrayAppend(pool->textures, entry);
                        memset(texture->obj, 0, size);
                        texture->obj->basei = sourceAddress;
                        texture->obj->meshCount = info->x0;
                        texture->obj->motionCount = info->x2;
                        texture->obj->x18 = info->x6;
                        texture->obj->x1C = info->xA;
                        texture->obj->x1E = info->xE;
                        texture->obj->x1A = info->x8;
                        texture->obj->refCountu = 0;
                        texture->obj->x2C = 0;
                        texture->obj->flags = 0;
                        texture->obj->kind = info->xC_3;
                        texture->obj->b6 = 0;
                        if (info->xC_3 == 1 && info->xD_0 == 0 && info->xD_2 == 0) {
                            texture->obj->b6 = 1;
                        }
                        texture->obj->b3 = 0;
                        texture->obj->b5 = 1;
                        Mdl_Relocate(child, texture->obj);
                        **o0 = texture;
                        if (animation != NULL) {
                            **o1 = animation->sub.x8;
                            **o2 = (s32)chunkData(animation) -
                                   (s32) * (Hdr_tex_load_animated **)sourceAddress;
                        } else {
                            **o1 = 0;
                            **o2 = 0;
                        }
                        o1++;
                        o2++;
                        o0++;
                    }
                }
            }
            i++;
            chunk = (Hdr_tex_load_animated *)((s8 *)chunk + chunk->next);
        } while (i < root->cnt);
    }
}

/* texture_find */

s32 Tex_FindAnim(s32 arg0_in) {
    S *arg0 = (S *)arg0_in;
    s32 v = (s32)(Hdr_tex_load_animated *)Node_FindById((void *)((void *)*arg0->p),
            (s32)(texture_find_rodata_001FB900[0] | (texture_find_rodata_001FB901[0] << 8) |
                    (texture_find_rodata_001FB902[0] << 0x10) |
                    (texture_find_rodata_001FB903[0] << 0x18)));

    if (v == 0) {
        return 0;
    }
    return v - *arg0->p;
}

/* .rodata */
const s8 texture_find_rodata_001FB8F8[8] = "TXFN";
const s8 texture_find_rodata_001FB900[8] = "TANI";

/* model_load */
/* a view of MdlRes, not merged */
typedef union {
    u64 w;
    struct {
        u8 b0 : 1;
        u8 b1 : 1;
        u8 b2 : 1;
        u8 b3 : 1;
        u8 b4 : 1;
        u8 b5 : 1;
        u8 b6 : 1;
        u8 b7 : 1;
    } f;
} F;

Blk *Mdl_LoadChunk(s32 *a0, s32 a1, Hdr_Mdl_LoadChunk *hdr) {
    Blk *b;
    Info *info;
    s32 size;
    Sub_model_load *sub;

    b = NULL;
    switch (hdr->magic) {
    case 0x4D415453:
        sub = &hdr->sub;
        info = (Info *)((s32)(sub + 1) + ((sub->size + 15) & ~15));
        size = info->x0 * 16 + 0x40 + info->x2 * 8 + info->x6 * 4 + info->xA * 0x50 + info->xE * 4;
        b = (MdlRes **)Pool_Alloc((void *)(*a0), size);
        Pool_ArrayAppend(a0 + 1, b);
        memset(b->obj, 0, size);
        b->obj->basei = a1;
        b->obj->meshCount = info->x0;
        b->obj->motionCount = info->x2;
        b->obj->x18 = info->x6;
        b->obj->x1C = info->xA;
        b->obj->x1E = info->xE;
        b->obj->x1A = info->x8;
        b->obj->refCountu = 0;
        b->obj->x2C = 0;
        b->obj->flags = 0;
        b->obj->kind = info->xC_3;
        b->obj->b6 = 0;
        if (info->xC_3 == 1 && info->xD_0 == 0 && info->xD_2 == 0) {
            b->obj->b6 = 1;
        }
        b->obj->b3 = 0;
        b->obj->b5 = 1;
        Mdl_Relocate(hdr, b->obj);
    }
    return b;
}

void Mdl_Free(s32 *a0, MdlRes **a1) {
    MdlRes *h;
    s8 **q;
    El *p;
    s32 i;

    h = *a1;
    q = h->bases;
    p = (El *)(*q + h->materials);
    h->refCount--;
    if ((*a1)->refCount <= 0) {
        if ((*a1)->x2Cp && (*a1)->b3) {
            Pool_Free((void *)(*a0), (void *)((*a1)->x2Cp));
        }
        for (i = 0; i < (*a1)->x1A; i++, p++) {
            if (p->x38) {
                Tex_Release((void *)(p->x38));
            }
            if (p->x3C) {
                Tex_Release((void *)(p->x3C));
            }
        }
        Pool_FreeChunk(a0 + 1, a1);
        if (!(*a1)->b5) {
            Pool_Free((void *)(*a0), (void *)(q));
        }
    }
}

#define DATA(h) ((u8 *)((s32)(h) + 0x10) + (((h)->c + 15) & ~15))

s32 Mdl_Relocate(Ch *c, MdlRes *o) {
    u16 *q;
    u32 j;
    Ch *sub;
    u32 i;
    H_Mdl_Relocate *h;
    u8 *d;
    u16 *p;
    u32 k;
    H_Mdl_Relocate *h2;
    u8 *d2;

    switch (c->x0) {
    case 0x4D415453:
        h = &c->h;
        sub = (Ch *)((u8 *)c + c->off);
        sceVu0CopyVector(&o->v, (Vec *)(DATA(h) + 0x10));
        model_load_bss_0042D8B4[0] = *o->basep;
        model_load_bss_0042D89C[0] = (MdlMesh *)((s32)o + 0x40);
        model_load_bss_0042D880[0] = 0;
        model_load_bss_0042D884[0] = 0;
        model_load_bss_0042D888[0] = 0;
        model_load_bss_0042D88C[0] = 0;
        model_load_bss_0042D890[0] = 0;
        model_load_bss_0042D894[0] = 0;
        model_load_bss_0042D898[0] = 0;
        model_load_bss_0042D8A0[0] = (E8 *)(model_load_bss_0042D89C[0] + o->meshCount);
        model_load_bss_0042D8A4[0] = (s32 *)(model_load_bss_0042D8A0[0] + o->motionCount);
        model_load_bss_0042D8A8[0] = (E50 *)(model_load_bss_0042D8A4[0] + o->x18);
        model_load_bss_0042D8AC[0] = (s32 *)(model_load_bss_0042D8A8[0] + o->x1C);
        d = (u8 *)(model_load_bss_0042D8AC[0] + o->x1E);
        model_load_bss_0042D8B8[0] = 0;
        model_load_bss_0042D8B0[0] = (E8 *)d;
        for (i = 0; i < c->xE; i++) {
            Mdl_Relocate(sub, o);
            sub = (Ch *)((u8 *)sub + sub->x4);
        }
        break;
    case 0x4C54414D:
        h = &c->h;
        o->materials = (s32)DATA(h) - model_load_bss_0042D8B4[0];
        break;
    case 0x4C444F4D:
        sub = (Ch *)((u8 *)c + c->off);
        model_load_bss_0042D8B8[0] = 1;
        for (i = 0; i < c->xE; i++) {
            Mdl_Relocate(sub, o);
            sub = (Ch *)((u8 *)sub + sub->x4);
        }
        model_load_bss_0042D8B8[0] = 0;
        break;
    case 0x58524D57:
        h = &c->h;
        d = DATA(h);
        if (model_load_bss_0042D8B8[0]) {
            (&model_load_bss_0042D89C[0][model_load_bss_0042D880[0]])->worldMtx =
                    (s32)d - model_load_bss_0042D8B4[0];
        }
        break;
    case 0x58524D4C:
        h = &c->h;
        d = DATA(h);
        if (model_load_bss_0042D8B8[0]) {
            (&model_load_bss_0042D89C[0][model_load_bss_0042D880[0]])->localMtx =
                    (s32)d - model_load_bss_0042D8B4[0];
        }
        break;
    case 0x4D4F4547:
        h = &c->h;
        h2 = (H_Mdl_Relocate *)((u8 *)h + h->a);
        d = DATA(h);
        d2 = DATA(h2);
        (*(MdlMesh **)model_load_bss_0042D89C)[model_load_bss_0042D880[0]].geom =
                (s32)d - model_load_bss_0042D8B4[0];
        (&model_load_bss_0042D89C[0][model_load_bss_0042D880[0]])->material =
                (s32)d2 - model_load_bss_0042D8B4[0];
        model_load_bss_0042D880[0]++;
        break;
    case 0x4D494E41:
        sub = (Ch *)((u8 *)c + c->off);
        for (i = 0; i < c->xE; i++) {
            Mdl_Relocate(sub, o);
            sub = (Ch *)((u8 *)sub + sub->x4);
        }
        break;
    case 0x51455341:
        h = &c->h;
        sub = (Ch *)((u8 *)c + c->off);
        (*(E8 **)model_load_bss_0042D8A0)[model_load_bss_0042D884[0]].x0 =
                (s32)DATA(h) - model_load_bss_0042D8B4[0];
        (&model_load_bss_0042D8A0[0][model_load_bss_0042D884[0]])->x4 = model_load_bss_0042D888[0];
        for (i = 0; i < c->xE; i++) {
            Mdl_Relocate(sub, o);
            sub = (Ch *)((u8 *)sub + sub->x4);
        }
        model_load_bss_0042D884[0]++;
        break;
    case 0x5F4B5254:
        h = &c->h;
        (*(s32 **)model_load_bss_0042D8A4)[model_load_bss_0042D888[0]] =
                (s32)DATA(h) - model_load_bss_0042D8B4[0];
        model_load_bss_0042D888[0]++;
        break;
    case 0x4C425441:
        h = &c->h;
        o->x28 = (s32)DATA(h) - model_load_bss_0042D8B4[0];
        break;
    case 0x494D5453:
    case 0x49435453:
    case 0x494F5453:
    case 0x49535453:
    case 0x4D495453:
    case 0x4D455453:
    case 0x4D584653:
        break;
    case 0x45545453:
        sub = (Ch *)((u8 *)c + c->off);
        for (i = 0; i < c->xE; i++) {
            if (sub->xC) {
                Mdl_Relocate(sub, o);
            }
            sub = (Ch *)((u8 *)sub + sub->x4);
        }
        break;
    case 0x6154584D:
        h = &c->h;
        (*(E8 **)model_load_bss_0042D8B0)[model_load_bss_0042D898[0]].x0 =
                (s32)DATA(h) - model_load_bss_0042D8B4[0];
        (&model_load_bss_0042D8B0[0][model_load_bss_0042D898[0]])->x4 = (u32)c->h.c8 >> 16;
        (&model_load_bss_0042D8B0[0][model_load_bss_0042D898[0]])->x6 = c->h.c8 & 0xFFF;
        model_load_bss_0042D898[0]++;
        break;
    case 0x43494454:
        o->b4 = 1;
        break;
    case 0x4D544948:
        sub = (Ch *)((u8 *)c + c->off);
        for (i = 0; i < c->xE; i++) {
            Mdl_Relocate(sub, o);
            sub = (Ch *)((u8 *)sub + sub->x4);
        }
        break;
    case 0x47544948:
        h = &c->h;
        d = DATA(h);
        h2 = (H_Mdl_Relocate *)((u8 *)h + h->a);
        d2 = DATA(h2);
        (*(E50 **)model_load_bss_0042D8A8)[model_load_bss_0042D88C[0]].x0 =
                (s32)d - model_load_bss_0042D8B4[0];
        (&model_load_bss_0042D8A8[0][model_load_bss_0042D88C[0]])->x4 =
                (s32)d2 - model_load_bss_0042D8B4[0];
        p = (u16 *)d;
        for (k = 0; k < 8; k++) {
            if (*p == 0) {
                (*(E50 **)model_load_bss_0042D8A8)[model_load_bss_0042D88C[0]].x10[k] = 0;
            } else {
                (*(E50 **)model_load_bss_0042D8A8)[model_load_bss_0042D88C[0]].x10[k] =
                        (s32)(d + 0xA0) - model_load_bss_0042D8B4[0] + p[8] * 32;
            }
            p++;
        }
        model_load_bss_0042D88C[0]++;
        break;
    case 0x58424248:
        h = &c->h;
        d = DATA(h);
        (&model_load_bss_0042D8A8[0][model_load_bss_0042D890[0]])->x8 =
                (s32)d - model_load_bss_0042D8B4[0];
        q = (u16 *)d;
        for (j = 0; j < 8; j++) {
            if (*q == 0) {
                (*(E50 **)model_load_bss_0042D8A8)[model_load_bss_0042D890[0]].x30[j] = 0;
            } else {
                (*(E50 **)model_load_bss_0042D8A8)[model_load_bss_0042D890[0]].x30[j] =
                        (s32)(d + 0x120) - model_load_bss_0042D8B4[0] + q[8] * 32;
            }
            q++;
        }
        model_load_bss_0042D890[0]++;
        break;
    case 0x4547414B:
    case 0x4D47414B:
        sub = (Ch *)((u8 *)c + c->off);
        for (i = 0; i < c->xE; i++) {
            Mdl_Relocate(sub, o);
            sub = (Ch *)((u8 *)sub + sub->x4);
        }
        break;
    case 0x4747414B:
        h = &c->h;
        (*(s32 **)model_load_bss_0042D8AC)[model_load_bss_0042D894[0]] =
                (s32)DATA(h) - model_load_bss_0042D8B4[0];
        model_load_bss_0042D894[0]++;
        break;
    }
    return 1;
}

void Mdl_ReleaseTexAnims(MdlRes **arg0) {
    MdlRes *o;
    s32 i;
    E_Mdl_ReleaseTexAnims *e;

    o = *arg0;
    i = 0;
    e = (E_Mdl_ReleaseTexAnims *)((u8 *)(s32)((u8 *)((s32)((u8 *)((s32)((u8 *)((s32)((u8 *)o +
                                                                                       0x40) +
                                                                                o->meshCount * 16) +
                                                                        o->motionCount * 8)) +
                                                           o->x18 * 4)) +
                                              o->x1C * 0x50) +
                                  o->x1E * 4);
    for (; i < o->x20; i++) {
        TexAnim_Release(e->x4, o->basei);
        e++;
    }
}

void Mdl_RegisterTexAnims(Hdr_Mdl_RegisterTexAnims **arg0) {
    Hdr_Mdl_RegisterTexAnims *h;
    s32 base;
    s32 i;
    Ent_model_load *e;
    s8 *d;

    i = 0;
    h = *arg0;
    base = *h->base;
    d = (s8 *)(h + 1);
    d = (s8 *)((B16 *)d + h->n14);
    e = (Ent_model_load *)(d + h->n16 * 8 + h->n18 * 4 + h->n1C * 0x50 + h->n1E * 4);
    for (; i < h->count; i++, e++) {
        if (((u64)((s64)h->flags << 0x3B) >> 0x3F) != 0) {
            TexAnim_Register(e->w, e->h, base + e->a, h->base);
        } else {
            TexAnim_Register(e->w, e->h, base + e->a, 0);
        }
    }
}

void Mdl_GetSectionPtrs(u8 *arg0, u8 *arg1) {
    M2C_FIELD(arg1, u8 **, 0) = (u8 *)(arg0 + 0x40);
    M2C_FIELD(arg1, u8 **, 4) =
            (u8 *)(M2C_FIELD(arg1, u8 **, 0) + (M2C_FIELD(arg0, u16 *, 0x14) * 0x10));
    M2C_FIELD(arg1, u8 **, 8) =
            (u8 *)(M2C_FIELD(arg1, u8 **, 4) + (M2C_FIELD(arg0, u16 *, 0x16) * 8));
    M2C_FIELD(arg1, u8 **, 0xC) =
            (u8 *)(M2C_FIELD(arg1, u8 **, 8) + (M2C_FIELD(arg0, u16 *, 0x18) * 4));
    M2C_FIELD(arg1, u8 **, 0x10) =
            (u8 *)(M2C_FIELD(arg1, u8 **, 0xC) + (M2C_FIELD(arg0, u16 *, 0x1C) * 0x50));
    M2C_FIELD(arg1, u8 **, 0x14) =
            (u8 *)(M2C_FIELD(arg1, u8 **, 0x10) + (M2C_FIELD(arg0, u16 *, 0x1E) * 4));
}

void Mdl_SetBoneRotation(MdlInst *obj, s16 a1, f32 a, f32 b, f32 c) {
    f32 v;
    s8 *r;
    s8 *p;
    s8 *q;
    s32 i;
    s32 stride;

    v = -1.0f * (obj->x1C + b);
    if (v < 0.0f) {
        p = obj->datas;
        Mdl_Animate(p + sfx_all_sbss_00201F2C * (obj->boneCount * 0x140 + 0x200), obj, obj->x4b,
                obj->boneCount, obj->motion, obj->frame);
        stride = obj->boneCount * 0x140 + 0x200;
        q = p + stride;
        r = p + sfx_all_sbss_00201F2C * stride;
        for (i = 0; i < obj->boneCount + 1; i++) {
            sceVu0CopyMatrix(p + 0x180, r + 0x140);
            sceVu0CopyMatrix(q + 0x180, r + 0x140);
            r += 0x140;
            p += 0x140;
            q += 0x140;
        }
    }
    obj->frame = v;
    obj->prevFrame = v;
    obj->x20 = obj->frame;
    *(s32 *)&obj->motion = a1;
    obj->x14 = a;
    obj->x18 = b;
    obj->x1C = c;
    obj->k2 = 0;
}

void Mdl_Nop(void) {}

void Mdl_UpdateBoneMatrices(MdlInst *h, Mtx *a1, s32 a2) {
    MdlBone *b;
    s32 i;
    MdlBone *e;
    s32 k;
    F f;
    F par;

    if (h == 0) {
        return;
    }
    b = (MdlBone *)((s32)((s32)h + 0x40 + a2 * (h->boneCount * 0x140 + 0x200)) + 0xC0);
    k = (u8)h->x24hi;
    if (k) {
        h->x24hi = k + 0xFF;
    }
    sceVu0CopyMatrix(b, a1);
    sceVu0AddVector(&b->m.m[3], &b->m.m[3], &h->x30);
    b->scale = Mtx_MaxAxisScale(b);
    f.w = b->x138;
    f.f.b5 = 0;
    f.f.b2 = 0;
    if (f.f.b4) {
        f.f.b5 = 1;
    }
    if (f.f.b1) {
        f.f.b2 = 1;
    }
    b->x138 = f.w;
    for (i = 1; i < h->boneCount + 1; i++) {
        e = &b[i];
        f.w = e->x138;
        par.w = b[e->parent].x138;
        f.f.b5 = 0;
        f.f.b2 = 0;
        if (f.f.b4) {
            f.f.b5 = 1;
        }
        if (f.f.b1) {
            f.f.b2 = 1;
        }
        if (!f.f.b6) {
            sceVu0MulMatrix(e, &b[e->parent], &e->base);
            if (par.f.b5) {
                f.f.b5 = 1;
            }
            if (par.f.b2) {
                f.f.b2 = 1;
            }
            e->x138 = f.w;
        } else {
            sceVu0MulMatrix(e, &e->x40, &e->base);
            e->x138 = f.w;
        }
        e->scale = Mtx_MaxAxisScale(e);
    }
}

void Mdl_UpdateBoneMatricesCur(void *arg0, void *arg1) {
    Mdl_UpdateBoneMatrices(((void *)arg0), (void *)arg1, sfx_all_sbss_00201F2C);
}

/* mtx_max_axis_scale */
f32 Mtx_MaxAxisScale(Vec *m) {
    Vec r;

    VU0_MAX_AXIS_SCALE(&r, m);
    return r.x;
}

/* model_animate */
/* A MdlFrame in steps of a bone, from its start (not from its bones). */
/* a view of MdlInst, not merged */
/* a view of MdlInst, not merged */

E_Mdl_GetFrameData *Mdl_GetFrameData(O_Mdl_GetFrameData *o) {
    s32 k = sfx_all_sbss_00201F2C;
    Hd_model_animate *h;
    E_Mdl_GetFrameData *e;

    if (o == NULL || (h = o->h) == NULL) {
        return NULL;
    }
    e = (E_Mdl_GetFrameData *)((s32)h + 0x40 + k * (h->n * 0x140 + 0x200));
    e->off = o->p - (u8 *)h;
    return e;
}

inline s8 *get(H_Mdl_ResetBones *h, s32 sel) {
    O_Mdl_ResetBones *o;
    s8 *p;

    if (h == NULL || (o = h->o) == NULL) {
        return NULL;
    }
    p = (s8 *)((s32)o->data + sel * (o->n * 0x140 + 0x200));
    *(s32 *)(p + 0xB0) = h->base - (s32)o;
    return p;
}

void Mdl_ResetBones(MdlInst *h) {
    P_model_animate **pp;
    s32 i;
    s8 *b;
    s8 *a;

    a = get(h, sfx_all_sbss_00201F2C);
    b = get(h, !sfx_all_sbss_00201F2C);
    if (a == NULL || b == NULL) {
        return;
    }
    if (h == NULL || ((O_Mdl_ResetBones *)h->res) == NULL) {
        return;
    }
    pp = ((O_Mdl_ResetBones *)h->res)->pp;
    if (pp == NULL || *pp == NULL) {
        return;
    }
    for (i = 0; i < (*pp)->cnt + 1; i++) {
        sceVu0CopyMatrix(a + 0x140, b + 0x140);
        sceVu0CopyMatrix(a + 0xC0, b + 0xC0);
        b += 0x140;
        a += 0x140;
    }
}

void Mdl_RunMotionEvents(MdlInst *o, s32 idx, f32 t0, f32 t1, CB cb) {
    u8 *tbl;
    u8 *fp;
    s32 i;
    u8 *p;
    u32 cnt;
    u32 a;
    u32 b;
    u8 *end;
    u32 j;
    E_Mdl_RunMotionEvents *e;
    s32 base;
    Q_model_animate *q;
    f32 s;
    f32 en;

    q = *((Q_model_animate **)o->res);
    base = *q->base;
    tbl = (u8 *)((s32)q + 0x40 + q->n14 * 16);
    b = idx;
    fp = tbl + q->n16 * 8;
    if (q->n16 != 0) {
        tbl += (b & 0xFFFF) * 8;
        fp += *(u16 *)(tbl + 4) * 4;
        for (i = 0; i < o->boneCount; i++) {
            e = (E_Mdl_RunMotionEvents *)(base + ((s32 *)fp)[i + o->firstMesh]);
            a = e->a;
            b = e->b;
            cnt = e->n;
            p = (u8 *)e + 0x10;
            if (a != 0) {
                p += e->c;
            }
            if (b != 0) {
                p += e->d;
            }
            if (cnt != 0) {
                end = p + cnt * 16;
                for (j = 0; j < cnt; j++, p += 16) {
                    s = 0.00041666668f * ((s32 *)p)[0];
                    en = 0.00041666668f * ((s32 *)p)[1];
                    if (!(t0 <= t1) && !(t0 <= s) && t1 <= en) {
                        cb(o, idx, i, p, t0, end, t1 <= s);
                    }
                }
            }
        }
    }
}

void Mdl_BlendMotion(MdlInst *obj, u16 a1, s32 start, s32 count, f32 f, f32 g) {
    s8 buf[0x13F80];
    FrameStep *src;
    s32 i;

    if (g == 1.0f) {
        Mdl_Animate((void *)((s32)obj->datas +
                             sfx_all_sbss_00201F2C * (obj->boneCount * 0x140 + 0x200)),
                obj, start, count, a1, f);
        return;
    }
    src = (FrameStep *)((s32)obj->datas + sfx_all_sbss_00201F2C * (obj->boneCount * 0x140 + 0x200));
    memcpy(buf, src, obj->boneCount * 0x140 + 0x200);
    Mdl_Animate(buf, obj, start, count, a1, f);
    for (i = start; i < start + count; i++) {
        Mtx_Lerp(src + i + 1, src + i + 1, (FrameStep *)buf + i + 1, g);
    }
}

void Mdl_AnimateCur(MdlInst *a, u16 b, u8 c_in, u8 d_in, f32 f) {
    s32 c = (s32)c_in;
    s32 d = (s32)d_in;

    Mdl_Animate((u8 *)((s32)a + 0x40) + sfx_all_sbss_00201F2C * (a->boneCount * 0x140 + 0x200), a,
            c, d, b, f);
}

void Mdl_AnimateSel(MdlInst *obj, u16 a1, s32 sel, f32 f) {
    Mdl_Animate((void *)((s32)obj->datas + sel * (obj->boneCount * 0x140 + 0x200)), obj, obj->x4b,
            obj->boneCount, a1, f);
}

void Mdl_AnimateWrap(MdlInst *h, u16 a, f32 f) {
    Mdl_Animate((void *)((u8 *)((s32)h + 0x40) +
                         sfx_all_sbss_00201F2C * (h->boneCount * 0x140 + 0x200)),
            h, h->x4b, h->boneCount, a, f);
}

extern Mtx mdl_create_instance_data_001F2340[];

#define WRAP(x)                                                                     \
    ((((3.1415927f + (x)) - 6.2831855f * (s32)(0.15915494f * (3.1415927f + (x)))) + \
             ((3.1415927f + (x)) < 0.0f ? 6.2831855f : 0.0f)) -                     \
            3.1415927f)
#define BONE(i) (&((MdlFrame *)out)->bones[(i) + 1])

/* d = Hermite curve through p0 and p1 with tangents t0 and t1, at u */
static inline void Key_Hermite(Vec *d, Vec *p0, Vec *p1, Vec *t0, Vec *t1, f32 u) {
    Vec c;
    f32 u2 = u * u;
    f32 u3 = u2 * u;

    c.x = 1.0f + (2.0f * u3 - 3.0f * u2);
    c.y = -2.0f * u3 + 3.0f * u2;
    c.z = u + (u3 - 2.0f * u2);
    c.w = u3 - u2;
    VU0_VECTOR_BLEND4(d, p0, p1, t0, t1, &c);
}

/* Poses bones start .. start + count - 1 for motion `id` at time t (key times are in 1/2400 s):
 * the bone's key track, a Hermite curve between the two keys around t made into a
 * scale * rotX * rotZ * rotY * translation matrix (blended from the bone's other matrix while
 * t < 0), or its bind matrix when it has no keys; then its morph-weight track.
 * The bone loop is left unoptimised (bounds re-read from the parameter slots on every pass,
 * nothing hoisted or strength-reduced) though the loops inside it are optimised: once
 * CodeWarrior has deleted an empty loop, the loop around it is out of the later loop passes.
 * The empty loop is the one over the track's events at the end. */
void Mdl_Animate(void *out, MdlInst *obj, u8 start, u8 count, u16 id, f32 t) {
    MotKey key[2];
    Vec pos;
    Vec rot;
    Vec scl;
    Mtx m;
    V3 mv[2][7];
    s32 k = 0;
    f32 scale = 0.0f;
    MdlRes *mot;
    s32 base;
    u8 *tbl;
    MdlMotion *ids;
    s32 *offs;
    s32 dbase;
    s32 i;
    s32 flags = 0;
    MotTrack *rec;
    s32 flags2;
    u32 j;
    s32 n;
    u8 *p;
    s32 nm;
    s32 *p0;
    s32 *p1;
    MotKeyH *h0;
    MotKeyH *h1;
    f32 t0;
    f32 t1;
    f32 u;
    f32 dt;
    f32 f;
    u32 nv;
    u32 v;
    s32 *q0;
    s32 *q1;
    MotKeyH *g0;
    MotKeyH *g1;
    f32 *w;
    f32 s;

    mot = *obj->res;
    base = *mot->basep;
    tbl = (u8 *)mot + 0x40;
    ids = (MdlMotion *)(tbl + mot->meshCount * 16);
    offs = (s32 *)(ids + mot->motionCount);
    ids += id;
    dbase = base + mot->x28;
    offs += ids->firstTrack;
    switch (mot->x3Cb & 7) {
    case 0:
        break;
    case 1:
        scale = 1.0f;
        break;
    case 2:
        scale = 0.0625f;
        break;
    }
    for (i = start; i < start + count; i++) {
        rec = (MotTrack *)(base + offs[i]);
        n = rec->nkeys;
        nm = rec->nmorph;
        p = (u8 *)rec + 0x10;
        if (n != 0) {
            t0 = 0.0f;
            t1 = t0;
            p0 = NULL;
            p1 = NULL;
            switch (rec->type) {
            case 0:
            case 1:
                for (k = 0; k < n; k++) {
                    if (0.00041666668f * ((s32 *)p)[k] > t) {
                        k--;
                        break;
                    }
                }
                if (k == n) {
                    p1 = NULL;
                    p0 = (s32 *)p + n - 1;
                    t0 = 0.00041666668f * *p0;
                    t1 = t0;
                    k--;
                } else if (k < 0) {
                    p0 = NULL;
                    p1 = (s32 *)p;
                    k = 0;
                    t1 = 0.00041666668f * *p1;
                    t0 = t1;
                } else {
                    p0 = &((s32 *)p)[k];
                    p1 = p0 + 1;
                    t0 = 0.00041666668f * *p0;
                    t1 = 0.00041666668f * *p1;
                }
                flags = (p0 != NULL) | ((p1 != NULL) << 1);
                break;
            case 2:
            case 3:
                for (k = 0; k < n; k++) {
                    if (0.00041666668f * ((MotKeyH *)p)[k].time > t) {
                        k--;
                        break;
                    }
                }
                if (k == n) {
                    h1 = NULL;
                    h0 = (MotKeyH *)p + n - 1;
                    t0 = 0.00041666668f * h0->time;
                    t1 = t0;
                    k--;
                } else if (k < 0) {
                    h0 = NULL;
                    h1 = (MotKeyH *)p;
                    k = 0;
                    t1 = 0.00041666668f * h1->time;
                    t0 = t1;
                } else {
                    h0 = &((MotKeyH *)p)[k];
                    h1 = h0 + 1;
                    t0 = 0.00041666668f * h0->time;
                    t1 = 0.00041666668f * h1->time;
                }
                flags = (h0 != NULL) | ((h1 != NULL) << 1);
                break;
            }
            switch (rec->type) {
            case 0:
                if (p0 != NULL) {
                    MotKeyF *src = (MotKeyF *)((s32 *)p + n) + k;

                    key[0].v[0].x = src->v[0].x;
                    key[0].v[0].y = src->v[0].y;
                    key[0].v[0].z = src->v[0].z;
                    key[0].v[1].x = src->v[1].x;
                    key[0].v[1].y = src->v[1].y;
                    key[0].v[1].z = src->v[1].z;
                    key[0].v[2].x = src->v[2].x;
                    key[0].v[2].y = src->v[2].y;
                    key[0].v[2].z = src->v[2].z;
                    key[0].v[3].x = src->v[3].x;
                    key[0].v[3].y = src->v[3].y;
                    key[0].v[3].z = src->v[3].z;
                    key[0].v[4].x = src->v[4].x;
                    key[0].v[4].y = src->v[4].y;
                    key[0].v[4].z = src->v[4].z;
                    key[0].v[5].x = src->v[5].x;
                    key[0].v[5].y = src->v[5].y;
                    key[0].v[5].z = src->v[5].z;
                    key[0].v[6].x = src->v[6].x;
                    key[0].v[6].y = src->v[6].y;
                    key[0].v[6].z = src->v[6].z;
                }
                if (p1 != NULL) {
                    MotKeyF *src = (MotKeyF *)((s32 *)p + n) + (k + 1);

                    key[1].v[0].x = src->v[0].x;
                    key[1].v[0].y = src->v[0].y;
                    key[1].v[0].z = src->v[0].z;
                    key[1].v[1].x = src->v[1].x;
                    key[1].v[1].y = src->v[1].y;
                    key[1].v[1].z = src->v[1].z;
                    key[1].v[2].x = src->v[2].x;
                    key[1].v[2].y = src->v[2].y;
                    key[1].v[2].z = src->v[2].z;
                    key[1].v[3].x = src->v[3].x;
                    key[1].v[3].y = src->v[3].y;
                    key[1].v[3].z = src->v[3].z;
                    key[1].v[4].x = src->v[4].x;
                    key[1].v[4].y = src->v[4].y;
                    key[1].v[4].z = src->v[4].z;
                    key[1].v[5].x = src->v[5].x;
                    key[1].v[5].y = src->v[5].y;
                    key[1].v[5].z = src->v[5].z;
                    key[1].v[6].x = src->v[6].x;
                    key[1].v[6].y = src->v[6].y;
                    key[1].v[6].z = src->v[6].z;
                }
                break;
            case 1:
                if (p0 != NULL) {
                    MotKeyS *src = (MotKeyS *)((s32 *)p + n) + k;

                    key[0].v[0].x = src->v[0].x * scale;
                    key[0].v[0].y = src->v[0].y * scale;
                    key[0].v[0].z = src->v[0].z * scale;
                    key[0].v[1].x = src->v[1].x * scale;
                    key[0].v[1].y = src->v[1].y * scale;
                    key[0].v[1].z = src->v[1].z * scale;
                    key[0].v[2].x = src->v[2].x * scale;
                    key[0].v[2].y = src->v[2].y * scale;
                    key[0].v[2].z = src->v[2].z * scale;
                    key[0].v[3].x = src->v[3].x / 4096.0f;
                    key[0].v[3].y = src->v[3].y / 4096.0f;
                    key[0].v[3].z = src->v[3].z / 4096.0f;
                    key[0].v[4].x = src->v[4].x / 4096.0f;
                    key[0].v[4].y = src->v[4].y / 4096.0f;
                    key[0].v[4].z = src->v[4].z / 4096.0f;
                    key[0].v[5].x = src->v[5].x / 4096.0f;
                    key[0].v[5].y = src->v[5].y / 4096.0f;
                    key[0].v[5].z = src->v[5].z / 4096.0f;
                    key[0].v[6].x = src->v[6].x / 4096.0f;
                    key[0].v[6].y = src->v[6].y / 4096.0f;
                    key[0].v[6].z = src->v[6].z / 4096.0f;
                }
                if (p1 != NULL) {
                    MotKeyS *src = (MotKeyS *)((s32 *)p + n) + (k + 1);

                    key[1].v[0].x = src->v[0].x * scale;
                    key[1].v[0].y = src->v[0].y * scale;
                    key[1].v[0].z = src->v[0].z * scale;
                    key[1].v[1].x = src->v[1].x * scale;
                    key[1].v[1].y = src->v[1].y * scale;
                    key[1].v[1].z = src->v[1].z * scale;
                    key[1].v[2].x = src->v[2].x * scale;
                    key[1].v[2].y = src->v[2].y * scale;
                    key[1].v[2].z = src->v[2].z * scale;
                    key[1].v[3].x = src->v[3].x / 4096.0f;
                    key[1].v[3].y = src->v[3].y / 4096.0f;
                    key[1].v[3].z = src->v[3].z / 4096.0f;
                    key[1].v[4].x = src->v[4].x / 4096.0f;
                    key[1].v[4].y = src->v[4].y / 4096.0f;
                    key[1].v[4].z = src->v[4].z / 4096.0f;
                    key[1].v[5].x = src->v[5].x / 4096.0f;
                    key[1].v[5].y = src->v[5].y / 4096.0f;
                    key[1].v[5].z = src->v[5].z / 4096.0f;
                    key[1].v[6].x = src->v[6].x / 4096.0f;
                    key[1].v[6].y = src->v[6].y / 4096.0f;
                    key[1].v[6].z = src->v[6].z / 4096.0f;
                }
                break;
            case 2:
            case 3:
                if (h0 != NULL) {
                    Mdl_DecodeVertsScaled(key[0].v, rec->type, (u16 *)h0,
                            (u16 *)((s32)((MotKeyH *)p + n) + h0->off), (void *)dbase, scale);
                }
                if (h1 != NULL) {
                    Mdl_DecodeVertsScaled(key[1].v, rec->type, (u16 *)h1,
                            (u16 *)((s32)((MotKeyH *)p + n) + h1->off), (void *)dbase, scale);
                }
                break;
            }
            if (flags == 3) {
                u = (t - t0) / (t1 - t0);
                dt = 30.0f * (t1 - t0);
                sceVu0ScaleVector(&key[1].v[1], &key[1].v[1], dt);
                sceVu0ScaleVector(&key[0].v[2], &key[0].v[2], dt);
                sceVu0ScaleVector(&key[1].v[4], &key[1].v[4], dt);
                sceVu0ScaleVector(&key[0].v[5], &key[0].v[5], dt);
                Key_Hermite(&pos, &key[0].v[0], &key[1].v[0], &key[0].v[2], &key[1].v[1], u);
                Key_Hermite(&rot, &key[0].v[3], &key[1].v[3], &key[0].v[5], &key[1].v[4], u);
                sceVu0InterVector(&scl, &key[1].v[6], &key[0].v[6], u);
            } else if (flags == 1) {
                sceVu0CopyVector(&pos, &key[0].v[0]);
                sceVu0CopyVector(&rot, &key[0].v[3]);
                sceVu0CopyVector(&scl, &key[0].v[6]);
            } else if (flags == 2) {
                sceVu0CopyVector(&pos, &key[1].v[0]);
                sceVu0CopyVector(&rot, &key[1].v[3]);
                sceVu0CopyVector(&scl, &key[1].v[6]);
            }
            sceVu0CopyMatrix(&m, mdl_create_instance_data_001F2340);
            m.m[0].x = scl.x;
            m.m[1].y = scl.y;
            m.m[2].z = scl.z;
            sceVu0RotMatrixX(&m, &m, WRAP(rot.x));
            sceVu0RotMatrixZ(&m, &m, WRAP(rot.z));
            sceVu0RotMatrixY(&m, &m, WRAP(rot.y));
            sceVu0TransMatrix(&m, &m, &pos);
            if (t < 0.0f) {
                f = 1.0f - t / obj->x20;
                switch (obj->curve) {
                case 1:
                    f = f * (2.0f - f);
                    break;
                case 2:
                    f = f * f;
                    break;
                case 3:
                    f = f * (3.0f + f * (f - 3.0f));
                    break;
                case 4:
                    f = f * (f * f);
                    break;
                }
                if (i == 0) {
                    Mtx_LerpNormalize(&m, &m, &BONE(i)->xC0, f);
                } else if (obj->lerpB) {
                    Mtx_LerpNormalizeB(&m, &m, &BONE(i)->xC0, f);
                } else {
                    Mtx_LerpScaledB(&m, &m, &BONE(i)->xC0, f);
                }
            }
            sceVu0CopyMatrix(&BONE(i)->base, &m);
            p += rec->size;
        } else {
            sceVu0CopyMatrix(
                    &BONE(i)->base, (Mtx *)(base + ((MdlMesh *)((i << 4) + (s32)tbl))->localMtx));
        }
        if (nm != 0) {
            t0 = 0.0f;
            q0 = NULL;
            q1 = NULL;
            t1 = t0;
            nv = rec->nvec;
            flags2 = 0;
            for (j = 0; j < nm; j++) {
                w = (f32 *)&BONE(i)->x110;
                sceVu0CopyVector(&BONE(i)->x110, mdl_create_instance_data_001F2340);
                sceVu0CopyVector(&BONE(i)->x120, mdl_create_instance_data_001F2340);
                w[4] = 0.0f;
                switch (rec->type) {
                case 0:
                case 1: {
                    s32 *tm = (s32 *)p;

                    for (k = 0; k < nm; k++) {
                        if (0.00041666668f * tm[k] > t) {
                            k--;
                            break;
                        }
                    }
                    if (k == nm) {
                        q1 = NULL;
                        q0 = tm + nm - 1;
                        t0 = 0.00041666668f * *q0;
                        t1 = t0;
                    } else if (k < 0) {
                        q0 = NULL;
                        q1 = tm;
                        t1 = 0.00041666668f * *q1;
                        t0 = t1;
                    } else {
                        q0 = &tm[k];
                        q1 = q0 + 1;
                        t0 = 0.00041666668f * *q0;
                        t1 = 0.00041666668f * *q1;
                    }
                    flags2 = (q0 != NULL) | ((q1 != NULL) << 1);
                    break;
                }
                case 2:
                case 3: {
                    MotKeyH *kh = (MotKeyH *)p;

                    for (k = 0; k < nm; k++) {
                        if (0.00041666668f * kh[k].time > t) {
                            k--;
                            break;
                        }
                    }
                    if (k == nm) {
                        g1 = NULL;
                        g0 = kh + nm - 1;
                        t0 = 0.00041666668f * g0->time;
                        t1 = t0;
                    } else if (k < 0) {
                        g0 = NULL;
                        g1 = kh;
                        t1 = 0.00041666668f * g1->time;
                        t0 = t1;
                    } else {
                        g0 = &kh[k];
                        g1 = g0 + 1;
                        t0 = 0.00041666668f * g0->time;
                        t1 = 0.00041666668f * g1->time;
                    }
                    flags2 = (g0 != NULL) | ((g1 != NULL) << 1);
                    break;
                }
                }
                switch (rec->type) {
                case 0:
                    if (q0 != NULL) {
                        f32 *src = (f32 *)((s32 *)p + nm) + k * nv * 3;
                        u32 v;

                        for (v = 0; v < nv; v++) {
                            mv[0][v].x = src[0];
                            mv[0][v].y = src[1];
                            mv[0][v].z = src[2];
                            src += 3;
                        }
                    }
                    if (q1 != NULL) {
                        f32 *src = (f32 *)((s32 *)p + nm) + (k + 1) * nv * 3;
                        u32 v;

                        for (v = 0; v < nv; v++) {
                            mv[1][v].x = src[0];
                            mv[1][v].y = src[1];
                            mv[1][v].z = src[2];
                            src += 3;
                        }
                    }
                    break;
                case 1:
                    if (q0 != NULL) {
                        s16 *src = (s16 *)((s32 *)p + nm) + k * nv * 3;
                        u32 v;

                        for (v = 0; v < nv; v++) {
                            mv[0][v].x = 0.00024414062f * src[0];
                            mv[0][v].y = 0.00024414062f * src[1];
                            mv[0][v].z = 0.00024414062f * src[2];
                            src += 3;
                        }
                    }
                    if (q1 != NULL) {
                        s16 *src = (s16 *)((s32 *)p + nm) + (k + 1) * nv * 3;
                        u32 v;

                        for (v = 0; v < nv; v++) {
                            mv[1][v].x = 0.00024414062f * src[0];
                            mv[1][v].y = 0.00024414062f * src[1];
                            mv[1][v].z = 0.00024414062f * src[2];
                            src += 3;
                        }
                    }
                    break;
                case 2:
                case 3:
                    if (g0 != NULL) {
                        Mdl_DecodeVerts(mv[0], nv, rec->type, g0,
                                (u16 *)((s32)((MotKeyH *)p + nm) + g0->off), (void *)dbase);
                    }
                    if (g1 != NULL) {
                        Mdl_DecodeVerts(mv[1], nv, rec->type, g1,
                                (u16 *)((s32)((MotKeyH *)p + nm) + g1->off), (void *)dbase);
                    }
                    break;
                }
                if (flags2 == 3) {
                    f32 u = (t - t0) / (t1 - t0);
                    f32 u2 = u * u;
                    f32 u3 = u2 * u;
                    f32 c0 = 1.0f + (2.0f * u3 - 3.0f * u2);
                    f32 c1 = -2.0f * u3 + 3.0f * u2;
                    f32 c2 = u + (u3 - 2.0f * u2);
                    f32 c3 = u3 - u2;

                    for (v = 0; v < nv; v++) {
                        V3 *a = &mv[0][v];
                        V3 *b = &mv[1][v];

                        w[v + 1] = a->x * c0 + b->x * c1 + a->z * c2 + b->y * c3;
                        w[0] -= w[v + 1];
                    }
                } else if (flags2 == 1) {
                    for (v = 0; v < nv; v++) {
                        w[v + 1] = mv[0][v].x;
                        w[0] -= w[v + 1];
                    }
                } else if (flags2 == 2) {
                    for (v = 0; v < nv; v++) {
                        w[v + 1] = mv[1][v].x;
                        w[0] -= w[v + 1];
                    }
                }
                if (w[0] < 0.0f) {
                    s = 1.0f + w[0];
                    if (s < 0.0f) {
                        s = 0.0f;
                    }
                    for (v = 0; v < nv; v++) {
                        w[v + 1] *= s;
                    }
                    w[0] = fabsf(w[0]);
                }
                if (!(w[0] <= 1.0f)) {
                    w[0] = 1.0f;
                }
            }
        }
        /* the events are Mdl_RunMotionEvents's */
        for (j = 0; j < rec->nevents; j++) {
        }
    }
}
