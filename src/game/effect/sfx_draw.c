#include "game/gfx.h"
#include "game/effect.h"
#include "game/data.h"
#include "sdk/libvu0.h"
#include "game/map_object.h"

typedef struct {
    u8 pad[0xA];
    u8 b0 : 1;
    u8 pad0B;
    f32 pad0C[14];
    f32 x44;
} M;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 rest : 3;
    u8 pad[3];
} F4;

typedef struct {
    u8 pad[4];
    F4 x4;
} S;

typedef struct {
    u8 pad[0xC];
    Rec18 ****xC;
    u8 pad10[0x1D];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 pad2E[0x32];
} N;

typedef struct {
    f32 x0, x4, x8;
    s32 xC;
    u8 pad10[0x18];
    u8 x28, x29, x2A, x2B;
    u8 pad2C[4];
} NS;

typedef struct {
    Vec v[10];
} __attribute__((aligned(16))) V10;
typedef struct {
    u8 pad[0x10];
    V10 v;
    u8 padB0[0x10];
    u8 xC0[0x30];
    Vec xF0;
} O;
typedef struct {
    u8 pad[0x20];
    f32 x20, x24, x28, x2C;
} R;
/* a view of Actor, not merged */
typedef struct {
    u8 pad[0x518];
    s8 *x518;
} Act;
extern N *sfx_all_sbss_00201FD0;
extern FxParticle *sfx_system_sbss_00201FC0;
extern FxLink *sfx_system_sbss_00201FD4;
extern Act *player_sbss_002022E4;
extern s8 matrix_from_data_001F2160[];
extern Vec matrix_from_data_001F2130;
extern Vec matrix_from_data_001F2140;
extern Vec matrix_from_data_001F2150;
void *Mdl_GetFrameData(void *);
void Mdl_SetLayerForBounds(Vec *, u32, s32);
void Mdl_AnimateWrap(Rec18 ***, f32, s32);
void Fx_GetWorldMatrix(FxParticle *, Mtx *);
void Mdl_UpdateBoneMatricesCur(void *, void *);
void Mdl_DrawLitWrap(O *, s32, Rec18 *, u8 *, s32, s32);
void Mdl_DrawMeshesB(Rec18 *, Rec18 ***, O *, u32);
static inline O *getO(N *n) {
    if (n) {
        return (O *)Mdl_GetFrameData((void *)(n->xC));
    }
    return 0;
}

void Sfx_DrawMesh(FxInstance *e, Reca *sub, M *m, S *s) {
    u16 idx;
    s32 k;
    N *n;
    FxParticle *b;
    NS *ns;
    O *o;
    f32 f;
    f32 lo, hi, a, c;
    union {
        u32 w;
        F4 f;
    } w;
    Vec v;
    V10 lt;
    Vec q;
    Qword tag;
    Mtx m2;
    Mtx m1;
    Qword *pk;
    f32 d, t, g;

    idx = sub->x8;
    if (m->x44 == 0.0f && !e->b2) {
        return;
    }
    goto cond;
body: {
    k = idx;
    n = &sfx_all_sbss_00201FD0[k];
    b = &sfx_system_sbss_00201FC0[k];
    ns = (NS *)n + sfx_all_sbss_00201F2C;
    o = getO(n);
    if (o && n->xC && ns->xC && o && n->b2) {
        w.w = *(u32 *)&s->x4;
        if (w.f.b4) {
            sceVu0AddVector(&v, ***n->xC, &o->xF0);
            Mdl_SetLayerForBounds(&v, w.w, 5);
        }
        GsPkt_BeginAD();
        GsPkt_SetReg(0, 0x5D);
        GsPkt_SetReg(0x1B, 0x58);
        GsPkt_SetReg(0x1A, 0);
        GsPkt_SetReg(0x42, 0x44);
        GsPkt_SetReg(0x49, 0);
        GsPkt_Flush();
        f = u2f(ns->x2B) / 127.0f;
        if (!m->b0) {
            R *r;

            q.x = ns->x0;
            q.y = ns->x4;
            q.z = ns->x8;
            q.w = 1.0f;
            r = (R *)Map_GetDefaultLight();
            lo = r->x20;
            hi = r->x24;
            a = r->x28;
            c = r->x2C;
            d = Vec_Distance((player_sbss_002022E4 != 0 && player_sbss_002022E4->x518 != 0)
                                     ? player_sbss_002022E4->x518 + 0x1C0
                                     : matrix_from_data_001F2160,
                    &q);
            t = (d - lo) / (hi - lo);
            if (1.0f < t) {
                t = 1.0f;
            }
            if (0.0f < t) {
                g = c - a;
                g = a + t * g;
                g = 1.0f - g;
            } else {
                g = 1.0f;
            }
            f *= 0.05f + g;
        }
        if (1.0f < f) {
            f = 1.0f;
        }
        lt.v[0].x = 0.0f;
        lt.v[0].y = 0.0f;
        lt.v[0].z = f;
        lt.v[0].w = 0.0f;
        sceVu0CopyVector(&lt.v[1], &matrix_from_data_001F2130);
        sceVu0CopyVector(&lt.v[2], &matrix_from_data_001F2140);
        sceVu0CopyVector(&lt.v[3], &matrix_from_data_001F2150);
        sceVu0CopyVector(&lt.v[4], &zero_vec_003139A0);
        sceVu0CopyVector(&lt.v[5], &zero_vec_003139A0);
        sceVu0CopyVector(&lt.v[6], &zero_vec_003139A0);
        sceVu0CopyVector(&lt.v[7], &zero_vec_003139A0);
        sceVu0CopyVector(&lt.v[8], &zero_vec_003139A0);
        lt.v[9].x = 1.0f;
        lt.v[9].y = 1.0f;
        lt.v[9].z = 1.0f;
        lt.v[9].w = 1.0f;
        o->v = lt;
        pk = (Qword *)GsPkt_Alloc(2);
        tag.q = 0;
        tag.w[0] = 0x10000001;
        tag.w[1] = 0;
        tag.w[3] = 0x6C010056;
        pk[0].q = tag.q;
        tag.w[0] = 4096.0f * u2f(ns->x28);
        tag.w[1] = 4096.0f * u2f(ns->x29);
        tag.w[2] = 4096.0f * u2f(ns->x2A);
        tag.w[3] = 4096.0f * u2f(ns->x2B);
        pk[1].q = tag.q;
        GsPkt_Commit();
        if (n->xC && (***n->xC)->x16) {
            Mdl_AnimateWrap(*n->xC, 0.033333335f * b->x84, 0);
        }
        sceVu0UnitMatrix(&m1);
        m1.m[0].x = b->x70 * e->x180;
        m1.m[1].y = b->x74 * e->x180;
        m1.m[2].z = b->x78 * e->x180;
        Fx_GetWorldMatrix(b, &m2);
        sceVu0MulMatrix(&m2, &m2, &m1);
        Mdl_UpdateBoneMatricesCur(*n->xC, &m2);
        Mdl_DrawLitWrap(o, 0, ***n->xC, o->xC0, 0, 0);
        Mdl_DrawMeshesB(***n->xC, *n->xC, o, *(u32 *)&s->x4);
        GsPkt_CloseChain();
    }
    idx = sfx_system_sbss_00201FD4[k].sibling;
}
cond:
    if (idx != 0xFFFF) {
        goto body;
    }
    Gfx_ResetBlendState();
}
