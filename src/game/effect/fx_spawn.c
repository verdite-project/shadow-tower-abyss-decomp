#include "m2c.h"
#include "game/data.h"
#include "game/effect.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "game/math.h"

typedef struct {
    u128 a, b, c;
} Q3;

typedef struct {
    f32 x0, x4, x8;
    s32 xC;
    s32 x10, x14, x18;
    u8 pad1C[4];
    u16 x20, x22, x24;
    u8 pad26[2];
    u8 x28, x29, x2A, x2B;
    u16 f2C : 10;
    u16 f2C_a : 1;
    u16 f2C_b : 1;
    u16 f2C_c : 1;
    u16 f2C_d : 1;
    u16 f2C_e : 2;
    u8 e0 : 1;
    u8 e1 : 1;
    u8 e2 : 6;
    u8 pad2F;
} E;

typedef struct {
    s32 *x0;
    u8 pad[0x1C];
} G;

extern FxParticle *sfx_system_sbss_00201FC0;
extern E *sfx_all_sbss_00201FD0;
extern G sfx_all_bss_0042D7E0;
extern Vec matrix_from_data_001F2160;
extern Mtx matrix_from_data_001F2170;

void Fx_EvalTrack(s8 *dst, FxHeader *a, f32 t);
u16 Rand_Next(void);
void Fx_GetWorldMatrix(FxParticle *, Mtx *);
void Fx_GetWorldPos(FxParticle *, Vec *);
MdlInst **Mdl_CreateInstance(s32 *, MdlRes **, s32, s32);
void Fx_EvalCurveVec(s8 *, f32, void *, FxMod *, FxMod *, f32, s32);
void Fx_EvalCurve(s8 *, f32, void *, FxMod *, FxMod *, f32, s32);

static inline f32 radA(f32 x) {
    return x ? 0.01745f * x : 0.0f;
}

static inline f32 radB(f32 x) {
    f32 r = 0.0f;

    if (x == r) {
    } else {
        r = 0.01745f * x;
        return r;
    }
    return r;
}

#define BLK(RR, TV)                                                                            \
    {                                                                                          \
        FxShape buf;                                                                           \
        Vec v260;                                                                              \
        Vec v250;                                                                              \
        Vec v240;                                                                              \
        Vec v230;                                                                              \
        Vec v220;                                                                              \
        Vec v210;                                                                              \
        Vec v200;                                                                              \
        Vec v1F0;                                                                              \
        Vec v1E0;                                                                              \
        Vec v1D0;                                                                              \
        fp = m->header;                                                                        \
        u = m->time;                                                                           \
        p = &buf;                                                                              \
        if (fp->curveMask) {                                                                   \
            buf = m->shape;                                                                    \
            Fx_EvalTrack(p, fp, u);                                                            \
        } else {                                                                               \
            p = &m->shape;                                                                     \
        }                                                                                      \
        if (m->b15) {                                                                          \
            p = (FxShape *)&m->x150;                                                           \
            t = 1.5259022e-05f * (f32)(u32)Rand_Next();                                        \
            sceVu0ScaleVector(&v260, &p->r[1], p->r[1].w * t);                                 \
            sceVu0AddVector(&v260, &v260, p);                                                  \
            Fx_RandomInSphere(RR, p->r[0].w, 1.0f);                                            \
            sceVu0AddVector(RR, RR, &v260);                                                    \
            RR->w = 1.0f;                                                                      \
        } else {                                                                               \
            switch (fp->shape) {                                                               \
            case 0:                                                                            \
                Fx_RandomInSphere(RR, p->x60, p->x68);                                         \
                RR->x += p->x40.x;                                                             \
                RR->y += p->x40.y;                                                             \
                RR->z += p->x40.z;                                                             \
                break;                                                                         \
            case 1:                                                                            \
                TV = 1.5259022e-05f * (f32)(u32)Rand_Next();                                   \
                v250.x = p->x40.x + TV * (p->x50.x - p->x40.x);                                \
                v250.y = p->x40.y + TV * (p->x50.y - p->x40.y);                                \
                v250.z = p->x40.z + TV * (p->x50.z - p->x40.z);                                \
                Fx_RandomInSphere(                                                             \
                        RR, p->x60 + TV * (p->x64 - p->x60), p->x68 + TV * (p->x6C - p->x68)); \
                sceVu0AddVector(RR, RR, &v250);                                                \
                break;                                                                         \
            case 2:                                                                            \
                ra = -1.0f + 2.0f * (1.5259022e-05f * (f32)(u32)Rand_Next());                  \
                rb = -1.0f + 2.0f * (1.5259022e-05f * (f32)(u32)Rand_Next());                  \
                rc = -1.0f + 2.0f * (1.5259022e-05f * (f32)(u32)Rand_Next());                  \
                sceVu0CopyVector(&v230, &p->r[0]);                                             \
                sceVu0CopyVector(&v220, &p->r[1]);                                             \
                sceVu0CopyVector(&v210, &p->r[2]);                                             \
                sceVu0CopyVector(&v200, &p->r[3]);                                             \
                sceVu0CopyVector(&v240, &v200);                                                \
                sceVu0ScaleVector(&v1F0, &v230, ra);                                           \
                sceVu0AddVector(&v240, &v1F0, &v240);                                          \
                sceVu0ScaleVector(&v1E0, &v220, rb);                                           \
                sceVu0AddVector(&v240, &v1E0, &v240);                                          \
                sceVu0ScaleVector(&v1D0, &v210, rc);                                           \
                sceVu0AddVector(&v240, &v1D0, &v240);                                          \
                Fx_RandomInSphere(RR, p->x60, p->x68);                                         \
                sceVu0AddVector(RR, RR, &v240);                                                \
                break;                                                                         \
            }                                                                                  \
            RR->w = 1.0f;                                                                      \
        }                                                                                      \
        sceVu0AddVector(o, o, RR);                                                             \
    }

s32 Fx_SpawnParticle(
        s32 id0, s32 a1, FxParticle *par, FxInstance *m, FxEmitter *a, FxNode *h, FxSample *v) {
    Vec r1;
    Mtx m3B0;
    Vec r2;
    Vec v390;
    Vec v380;
    Mtx m340;
    Vec v330;
    Mtx m2F0;
    FxParticle *o;
    s32 i;
    E *e;
    s32 ret;
    f32 s;
    f32 k;
    f32 w;
    f32 x;
    FxHeader *fp;
    FxShape *p;
    f32 t;
    f32 u;
    f32 ra, rb, rc;
    u16 id;

    id = id0;
    o = &sfx_system_sbss_00201FC0[id];
    if (a->type == 2 && sfx_all_bss_0042D7E0.x0[4] < 2) {
        return 0;
    }
    o->x20 = a->xC4.v[0];
    o->x24 = a->xC4.v[1];
    o->x28 = a->xC4.v[2];
    o->x2C = 0.0f;
    o->x30 = a->x84.v[0];
    o->x34 = a->x84.v[1];
    o->x38 = a->x84.v[2];
    o->x3C = 0.0f;
    o->x3C = radA(a->x94.v);
    o->x40 = a->x9C.v[0];
    o->x44 = a->x9C.v[1];
    o->x48 = a->x9C.v[2];
    o->x4C = 0.0f;
    o->x4C = a->xAC.v;
    o->x50 = a->xD4.v[0];
    o->x54 = a->xD4.v[1];
    o->x58 = a->xD4.v[2];
    o->x5C = 0.0f;
    o->x60 = a->xE4.v;
    o->x64 = a->xEC.v;
    o->x68 = a->xF4.v;
    o->x6C = a->xFC.v;
    o->x70 = a->x74.v[0];
    o->x74 = a->x74.v[1];
    o->x78 = a->x74.v[2];
    o->x7C = 0.0f;
    o->x80 = a->xB4.v;
    o->x84 = a->xBC.v;
    o->life = a->rate.v;
    o->emitted[0] = 0;
    o->emitted[1] = 0;
    o->emitted[2] = 0;
    o->emitted[3] = 0;
    o->emitted[4] = 0;
    o->emitted[5] = 0;
    o->emitted[6] = 0;
    o->emitted[7] = 0;
    o->active = 1;
    o->b1 = 1;
    o->dead = 0;
    o->b3 = 0;
    o->b4 = m->emitters[a1]->rate.v == 0.0f;
    o->local = a->local;
    o->b6 = a->b5;
    o->b7 = a->b6;
    o->time = 0.0f;
    o->node = a1;
    o->inst = m;
    o->id = id0;
    o->parent = par ? par->id : 0xFFFF;
    o->sound = -1;
    if (o->local) {
        sceVu0CopyVector(o, v);
        if (par == 0) {
            if (o->b7) {
                sceVu0AddVector(o, o, &matrix_from_data_001F2160);
            } else {
                BLK((&r1), ra)
            }
        }
        o->pos.w = 1.0f;
        sceVu0CopyMatrix(&o->m, &matrix_from_data_001F2170);
    } else {
        if (par) {
            Fx_GetWorldMatrix(par, &m3B0);
            v->v[0].w = 1.0f;
            sceVu0ApplyMatrix(o, &m3B0, v);
            Fx_GetWorldMatrix(par, &o->m);
        } else {
            sceVu0CopyVector(o, v);
            if (!o->b7) {
                BLK((&r2), x)
            }
            o->pos.w = 1.0f;
            sceVu0ApplyMatrix(o, m, o);
            sceVu0CopyMatrix(&o->m, m);
        }
        sceVu0CopyVector(&o->m.m[3], &matrix_from_data_001F2160);
    }
    o->life = v->x24;
    w = v->x28;
    k = v->v[1].w;
    v330.x = 1.5259022e-05f * (f32)(u32)Rand_Next() - 0.5f;
    v330.y = 1.5259022e-05f * (f32)(u32)Rand_Next() - 0.5f;
    v330.z = 1.5259022e-05f * (f32)(u32)Rand_Next() - 0.5f;
    v330.w = 0.0f;
    sceVu0Normalize(&v330, &v330);
    sceVu0OuterProduct(&v330, &v330, &v->v[1]);
    s = 1.5259022e-05f * (f32)(u32)Rand_Next();
    if (1.0f != w && !(s <= 0.01f)) {
        s = powf(s, w);
    }
    s *= radB(k);
    Mtx_AxisAngle(&m340, &v330, s);
    sceVu0ApplyMatrix(&o->vel, &m340, &v->v[1]);
    o->vel.w = 0.0f;
    sceVu0ApplyMatrix(&o->vel, &o->m, &o->vel);
    if (par && !o->local) {
        Fx_GetWorldPos(par, &v390);
        sceVu0ScaleVector(&v380, &v390, 0.01f * v->x2C);
        sceVu0AddVector(&o->vel, &v380, &o->vel);
    }
    if (a->type == 1) {
        o->angle = radA(o->x38);
        x = 0.0f;
        if (x < o->x34) {
            x = radA(o->x34);
            o->angle = o->angle + x * (1.5259022e-05f * (f32)(u32)Rand_Next());
        }
    } else {
        o->angle = 0.0f;
    }
    if (a->proc) {
        FxTable_CallC(a->proc, o);
    }
    if (o->local) {
        Fx_GetWorldMatrix(o, &m2F0);
        sceVu0CopyVector(&o->x100, &m2F0.m[3]);
    } else {
        sceVu0CopyVector(&o->x100, o);
    }
    if (a->type == 2) {
        ret = (s32)Mdl_CreateInstance(
                (s32 *)(&sfx_all_bss_0042D7E0), (MdlRes **)(h->x10), (s32)(-1), (s32)(-1));
        fx_spawn_sbss_00201FDC++;
        for (i = 0; i < 2; i++) {
            e = &((E(*)[2])sfx_all_sbss_00201FD0)[id][i];
            e->x0 = o->pos.x;
            e->x4 = o->pos.y;
            e->x8 = o->pos.z;
            e->x18 = 0;
            e->x14 = 0;
            e->x10 = 0;
            e->x20 = o->x70;
            e->x22 = o->x74;
            e->x24 = o->x78;
            e->x28 = o->x40;
            e->x29 = o->x44;
            e->x2A = o->x48;
            e->x2B = o->x4C * m->header->values[4].v;
            e->f2C_a = 1;
            e->e0 = 1;
            e->xC = ret;
            e->f2C &= ~0x20;
        }
    } else {
        for (i = 0; i < 2; i++) {
            e = &((E(*)[2])sfx_all_sbss_00201FD0)[id][i];
            *(Q3 *)e = *(Q3 *)&h->x20;
            if (i != sfx_all_sbss_00201F2C) {
                e->e1 = 1;
                e->f2C_b = 0;
            } else {
                e->e1 = 0;
                e->f2C_b = 1;
                Fx_UpdateEmitter(o, e, 0.0f);
            }
            e->e0 = 0;
        }
    }
    if (a->b2) {
        Attack_TriggerSfxEvent(o, 2);
    }
    return 1;
}

void Fx_EvalTrack(s8 *dst, FxHeader *a, f32 t) {
    FxMod *base;
    FxMod *fr;
    u16 fl;

    base = a->mods;
    fl = a->curveMask;
    fr = &base[a->modCount];
    if (fl & 0x1) {
        Fx_EvalCurveVec(dst, t, &a->vecs[0], base, fr, 0.0f, 0);
    }
    if (fl & 0x2) {
        Fx_EvalCurveVec(dst + 0x10, t, &a->vecs[1], base, fr, 0.0f, 0);
    }
    if (fl & 0x4) {
        Fx_EvalCurveVec(dst + 0x20, t, &a->vecs[2], base, fr, 0.0f, 0);
    }
    if (fl & 0x8) {
        Fx_EvalCurveVec(dst + 0x30, t, &a->vecs[3], base, fr, 0.0f, 0);
    }
    if (fl & 0x10) {
        Fx_EvalCurveVec(dst + 0x40, t, &a->vecs[4], base, fr, 0.0f, 0);
    }
    if (fl & 0x20) {
        Fx_EvalCurveVec(dst + 0x50, t, &a->vecs[5], base, fr, 0.0f, 0);
    }
    if (fl & 0x40) {
        Fx_EvalCurve(dst + 0x60, t, &a->values[0], base, fr, 0.0f, 0);
    }
    if (fl & 0x80) {
        Fx_EvalCurve(dst + 0x64, t, &a->values[1], base, fr, 0.0f, 0);
    }
    if (fl & 0x100) {
        Fx_EvalCurve(dst + 0x68, t, &a->values[2], base, fr, 0.0f, 0);
    }
    if (fl & 0x200) {
        Fx_EvalCurve(dst + 0x6C, t, &a->values[3], base, fr, 0.0f, 0);
    }
    if (fl & 0x400) {
        Fx_EvalCurve(dst + 0x70, t, &a->values[4], base, fr, 0.0f, 0);
    }
}

Vec matrix_from_data_001F2160 = { 0.0f, 0.0f, 0.0f, 1.0f };

Mtx matrix_from_data_001F2170 = { 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 1.0f };
