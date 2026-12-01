#include "game/fx.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "game/math.h"

typedef union {
    s16 h;
    Flags8 f;
} S;

extern Vec matrix_from_data_001F2140;
extern Vec matrix_from_data_001F2150;
extern Vec matrix_from_data_001F2160;

S FxTable_GetEntry(u16);
void FxTable_CallB(u16, FxParticle *, f32);
void Fx_GetWorldMatrix(FxParticle *, Mtx *);
void Fx_GetWorldPos(FxParticle *, Vec *);
void Fx_EvalCurveVec(f32, void *, void *, FxMod *, s8 *, f32, s32);
void Fx_EvalCurve(f32, void *, void *, FxMod *, s8 *, f32, s32);
void Fx_UpdateChildrenEx(FxParticle *, s8, s32, f32);
s32 Attack_TraceProjectile(FxParticle *, f32);

static inline FxEmitter *ent(FxInstance **t, u16 *i) {
    return (*t)->emitters[*i];
}

static inline u32 cv(f32 x, s32 s) {
    x = 255.0f * x / 255.0f;
    return (u32)x << s;
}

static inline void uv(FxPrim *r, FxParticle *o, FxEmitter *a, u8 kk) {
    u16 cols;
    u16 rows;
    u16 col;
    u16 row;
    s32 n;
    u16 tw;
    u16 th;
    u16 nf;

    tw = a->x20;
    th = a->x22;
    nf = a->x24;
    cols = (u16)(1 << a->x12w) / tw;
    rows = (u16)(1 << a->x12h) / th;
    n = o->frame;
    if (nf) {
        n %= nf * 2;
    }
    if (kk == 2 && nf <= n) {
        n = nf * 2 - n - 1;
    }
    col = n % cols;
    row = (n / cols) % rows;
    r->uv[0] = 0.5f + col * tw;
    r->uv[1] = 0.5f + row * th;
    r->uv[2] = (col + 1) * tw - 0.5f;
    r->uv[3] = (row + 1) * th - 0.5f;
}

s32 Fx_UpdateEmitter(FxParticle *o, FxPrim *r, f32 dt) {
    Vec prev;
    Mtx m1;
    Vec v1C0;
    Vec v1B0;
    Mtx m2;
    Vec v160;
    Vec v150;
    Vec v140;
    Vec v130;
    Vec pos;
    Mtx m3;
    Mtx m4;
    S fl;
    S tmp;
    FxInstance *t;
    u16 bits;
    FxMod *base;
    s8 *fr;
    s32 neg;
    FxEmitter *a;
    FxParticle *p;
    f32 tm;
    f32 tot;
    s32 ret;
    s32 k;
    u16 cols;
    u16 rows;
    u16 col;
    u16 row;
    s32 n;
    f32 ang;
    f32 c;
    s8 ch;
    s32 packedColor;
    u32 channel;
    u8 kk;
    s32 kq;
    u16 tw;
    u16 th;
    u16 nf;

    a = o->inst->emitters[o->node];
    t = *(FxInstance *volatile *)&o->inst;
    tmp = FxTable_GetEntry(a->proc);
    fl = tmp;
    if (o->dead) {
        return 1;
    }
    if (o->b4) {
        if (u2f(a->period) * 0.033333335f < o->time) {
            o->time = 0.0f;
            o->emitted[0] = 0;
            o->emitted[1] = 0;
            o->emitted[2] = 0;
            o->emitted[3] = 0;
            o->emitted[4] = 0;
            o->emitted[5] = 0;
            o->emitted[6] = 0;
            o->emitted[7] = 0;
        }
        if (o->inst->stop == 1) {
            return 1;
        }
    } else {
        o->life -= dt;
        if (o->life < 0.0f) {
            return 1;
        }
    }
    p = (o->parent == 0xFFFF) ? NULL : &sfx_system_sbss_00201FC0[o->parent];
    if (p != NULL && p->dead) {
        if (o->local) {
            Fx_GetWorldMatrix(o, &m1);
            Fx_GetWorldPos(o, &v1C0);
            sceVu0CopyVector(&o->pos, &m1.m[3]);
            sceVu0CopyVector(&o->vel, &v1C0);
            sceVu0CopyMatrix(&o->m, &m1);
            sceVu0CopyVector(&o->m.m[3], &matrix_from_data_001F2160);
            o->local = 0;
        }
        if (o->b6) {
            return 1;
        }
        o->parent = 0xFFFF;
    }
    base = a->mods;
    fr = (s8 *)&base[a->x4];
    fr = a->b1 ? fr + 0x40 : fr;
    fr = a->b2 ? fr + 0xA0 : fr;
    tm = o->time;
    neg = !(0.0f < a->rate.v);
    tot = u2f(a->period);
    bits = a->x2A;
    if (bits & 0x1) {
        Fx_EvalCurveVec(tm, &o->scale, &a->x74, base, fr, tot, neg);
    }
    if (bits & 0x2) {
        Fx_EvalCurveVec(tm, o->unk_30, &a->x84, base, fr, tot, neg);
    }
    if (bits & 0x8) {
        Fx_EvalCurveVec(tm, &o->color, &a->x9C, base, fr, tot, neg);
    }
    if (bits & 0x80) {
        Fx_EvalCurveVec(tm, &o->accel.x, &a->xC4, base, fr, tot, neg);
    }
    if (bits & 0x100) {
        Fx_EvalCurveVec(tm, &o->unk_50, &a->xD4, base, fr, tot, neg);
    }
    if (bits & 0x10) {
        Fx_EvalCurve(tm, &o->color.w, &a->xAC, base, fr, tot, neg);
    }
    if (bits & 0x20) {
        Fx_EvalCurve(tm, &o->drag, &a->xB4, base, fr, tot, neg);
    }
    if (bits & 0x40) {
        Fx_EvalCurve(tm, &o->frame, &a->xBC, base, fr, tot, neg);
    }
    if (bits & 0x200) {
        Fx_EvalCurve(tm, &o->unk_60[0], &a->xE4, base, fr, tot, neg);
    }
    if (bits & 0x400) {
        Fx_EvalCurve(tm, &o->unk_60[1], &a->xEC, base, fr, tot, neg);
    }
    if (bits & 0x800) {
        Fx_EvalCurve(tm, &o->unk_60[2], &a->xF4, base, fr, tot, neg);
    }
    if (bits & 0x1000) {
        Fx_EvalCurve(tm, &o->unk_60[3], &a->xFC, base, fr, tot, neg);
    }
    if (bits & 0x4) {
        Fx_EvalCurve(tm, &o->unk_30[3], &a->x94, base, fr, tot, neg);
        o->unk_30[3] = DegToRad(o->unk_30[3]);
    }
    FxTable_CallB(a->proc, o, dt);
    if (!t->b16) {
        return 0;
    }
    if (!fl.f.f.b1 && a->type != 2) {
        c = t->scale;
        r->size[0] = o->scale.x * c;
        r->size[1] = o->scale.y * c;
    }
    k = fl.f.f.b0;
    if (!k && o->unk_30[3] != 0.0f) {
        o->angle += o->unk_30[3] * dt;
        o->angle = Angle_Wrap2Pi(o->angle);
    }
    if (!k) {
        sceVu0CopyVector(&prev, &o->pos);
        if (o->accel.x || o->accel.y || o->accel.z) {
            if (0.999f < o->m.m[2].y || o->m.m[2].y < -0.999f) {
                sceVu0CopyVector(&v1B0, (Vec *)&o->accel.x);
            } else {
                sceVu0ApplyMatrix(&m2.m[2], &o->m, &matrix_from_data_001F2150);
                sceVu0OuterProduct(&m2.m[0], &matrix_from_data_001F2140, &m2.m[2]);
                sceVu0CopyVector(&m2.m[1], &matrix_from_data_001F2140);
                sceVu0CopyVector(&m2.m[3], &matrix_from_data_001F2160);
                sceVu0ApplyMatrix(&v1B0, &m2, (Vec *)&o->accel.x);
            }
            sceVu0ScaleVector(&v160, &v1B0, dt);
            sceVu0AddVector(&o->vel, &v160, &o->vel);
        }
        sceVu0ScaleVector(&v150, &o->vel, -0.01f * o->drag);
        sceVu0AddVector(&o->vel, &v150, &o->vel);
        sceVu0ScaleVector(&v140, &o->vel, dt);
        sceVu0AddVector(&o->pos, &v140, &o->pos);
    }
    if (!fl.f.f.b2 && a->b3) {
        sceVu0SubVector(&v130, &o->pos, &prev);
        if (sqrtf(sceVu0InnerProduct(&v130, &v130)) != 0.0f) {
            Mtx_LookDir(&o->m, v130.x, v130.y, v130.z);
        }
    }
    if (o->local) {
        Fx_GetWorldMatrix(o, &m3);
        sceVu0CopyVector(&pos, &m3.m[3]);
    } else {
        sceVu0CopyVector(&pos, &o->pos);
    }
    r->x = pos.x;
    r->y = pos.y;
    r->z = pos.z;
    if (a->type != 2) {
        ang = TWO_PI - o->angle;
        if ((s32)(0.31830987f * ang) % 2) {
            r->angle = -Angle_Wrap2PiB(ang);
            r->b12 = 0;
        } else {
            r->angle = Angle_Wrap2PiB(ang);
            r->b12 = 1;
        }
    }
    kq = a->x12k;
    if (kq) {
        kk = kq;
        uv(r, o, a, kk);
    }
    if (!(t->alpha == 1.0f) || o->b3 || (a->x2A & 0x18)) {
        packedColor = cv(t->alpha * (o->color.w * t->header->values[4].v), 24);
        packedColor |= cv(o->color.z, 16);
        channel = cv(o->color.y, 8);
        packedColor = channel | packedColor;
        channel = cv(o->color.x, 0);
        r->rgba = channel | packedColor;
    }
    if (t->b2) {
        ch = t->nodes[o->node].child;
        if (ch) {
            Fx_UpdateChildrenEx(o, ch, 0, dt);
        }
    }
    ret = a->b1 ? Attack_TraceProjectile(o, dt) : 0;
    if (o->local) {
        Fx_GetWorldMatrix(o, &m4);
        sceVu0CopyVector(&o->unk_100, &m4.m[3]);
    } else {
        sceVu0CopyVector(&o->unk_100, &o->pos);
    }
    o->time += dt;
    return ret;
}

Vec matrix_from_data_001F2140 = { 0.0f, 1.0f, 0.0f, 0.0f };
Vec matrix_from_data_001F2150 = { 0.0f, 0.0f, 1.0f, 0.0f };
