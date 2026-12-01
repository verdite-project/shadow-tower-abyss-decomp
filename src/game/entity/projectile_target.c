#include "game/math.h"
#include "m2c.h"
#include "game/effect.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "game/map.h"
#include "game/entity.h"

typedef struct {
    u8 p[0xA8];
    s32 xA8;
} S;

typedef struct {
    u8 pad[0x138];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
} R;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
} F;

extern Vec matrix_from_data_001F2160;
extern Mtx matrix_from_data_001F2170;

Actor *ActorList_Next(s32 *);
s32 Enemy_IsBusy(s8 *);
void Proj_SpawnAttack(FxInstance *, Actor *, u8, s32);

static inline Vec *pos(s8 *o) {
    return o ? (Vec *)(*(s8 **)(o + 0x518) + 0x90) : &matrix_from_data_001F2160;
}

s8 *Proj_FindBestTarget(Vec *a0, Vec *a1, f32 best_, f32 ang, f32 k_) {
    s32 it;
    Vec d;
    s8 *cur;
    s8 *bestObj;
    f32 kk;
    f32 bb;
    f32 dist;
    f32 dp;
    f32 h;

    kk = k_;
    bb = best_;
    it = 0;
    cur = ActorList_Next(&it);
    bestObj = NULL;
    if (cur != NULL) {
        h = 0.5f * ang;
        do {
            if (*(u16 *)cur != 0 && !Enemy_IsBusy(cur)) {
                sceVu0SubVector(&d, pos(cur), a0);
                d.z = 0.0f;
                d.w = 1.0f;
                dist = sqrtf(sceVu0InnerProduct(&d, &d));
                sceVu0Normalize(&d, &d);
                dp = sceVu0InnerProduct(a1, &d);
                if (!(h < fabsf(dp))) {
                    dist = dist * ((PI - kk * fabsf(dp)) / PI);
                    if (dist < bb) {
                        bb = dist;
                        bestObj = cur;
                    }
                }
            }
            cur = ActorList_Next(&it);
        } while (cur != NULL);
    }
    return bestObj;
}

s8 *Proj_FindNearestEnemy(void *pos, f32 d) {
    s32 it;
    s8 *e;
    s8 *r;
    f32 t;

    it = 0;
    e = ActorList_Next(&it);
    r = NULL;
    while (e != NULL) {
        if (*(u16 *)e != 0 && Enemy_IsBusy(e) == 0) {
            t = Vec_Distance(
                    e ? (void *)(*(s8 **)(e + 0x518) + 0x90) : &matrix_from_data_001F2160, pos);
            if (t < d) {
                d = t;
                r = e;
            }
        }
        e = ActorList_Next(&it);
    }
    return r;
}

static inline s32 cur_Proj_AttachToBone(FxParticle *o) {
    s32 *p = o->inst->owner;

    return p ? *p : 0;
}

void Proj_AttachToBone(FxParticle *o) {
    Vec v;
    s32 c;
    u8 f = o->unk_60[0];

    c = cur_Proj_AttachToBone(o);
    if (c && Actor_GetBoneWorldMatrix(c, f, &o->m)) {
        sceVu0CopyVector(&v, &o->inst->nodes[o->node].sample.v[0].x);
        v.w = 1.0f;
        sceVu0ApplyMatrix(o, &o->m, &v);
        sceVu0CopyVector(&o->m.m[3], &matrix_from_data_001F2160);
    }
}

void Proj_AttachToBoneB(s8 *o) {
    Vec v;
    u8 b;
    s32 *p;
    s32 q;

    b = (u32) * (f32 *)(o + 0x60);
    p = *(s32 **)(*(s8 **)(o + 0x90) + 0x170);
    q = p ? *p : 0;
    if (q && Actor_GetBoneWorldMatrix(q, b, o + 0xC0)) {
        sceVu0CopyVector(&v, *(s8 **)(o + 0x90) + *(u16 *)(o + 0x94) * 0x80 + 0x2C0);
        v.w = 1.0f;
        sceVu0ApplyMatrix(o, o + 0xC0, &v);
        sceVu0CopyVector(o + 0xF0, &matrix_from_data_001F2160);
    }
}

void Proj_ReleaseEffect(S *a) {
    volatile s32 t;
    s32 x;

    t = a->xA8;
    x = t;
    if (x != 0) {
        Sfx_RequestStop((FxInstance *)x);
        a->xA8 = 0;
    }
}

static inline s32 cur_Proj_UpdateHoming(FxParticle *o) {
    s32 *p = o->inst->owner;

    return p ? *p : 0;
}

static inline s32 e10(u16 t) {
    return t == 0x10;
}

static inline s32 e1031(u16 t) {
    return t == 0x10 || t == 0x31;
}

static inline s32 chk(FxParticle *o) {
    s32 s;
    R *r;
    u16 a;
    u16 t;
    s32 n1, n2, n3;

    s = cur_Proj_UpdateHoming(o);
    if (s == 0) {
        return 0;
    }
    r = (void *)Actor_GetBone(s, (u32)o->unk_50.y);
    if (r == 0 || r->b6) {
        return 0;
    }
    a = *(u16 *)s;
    t = *(u16 *)(s + 0x6D0);
    n1 = 0;
    if (a == 0x2F && !e10(t) != 0) {
        n1 = 1;
    }
    n2 = 0;
    if (a == 0x43 && !e1031(t) != 0) {
        n2 = 1;
    }
    n1 += n2;
    n3 = 0;
    if (a == 0x6C && !e10(t) != 0) {
        n3 = 1;
    }
    n1 += n3;
    return !(n1 != 0);
}

void Proj_UpdateHoming(FxParticle *o, f32 dt) {
    f32 ang;
    f32 f;
    volatile f32 at;
    s32 idx;
    volatile s32 t1;
    volatile s32 t2;
    Vec v110;
    MtxF m;
    Vec vC0;
    Vec vB0;
    Vec vA0;
    MtxF m60;
    s32 c;
    f32 k;
    f32 lim;
    Actor *s0;
    s8 *e;
    s32 id;
    ActorPart *s3;

    if (!chk(o)) {
        o->life = o->b1 = 0;
        return;
    }
    Mtx_FromTransform(
            (Vec *)&o->m, (void *)Actor_GetBone(cur_Proj_UpdateHoming(o), (u32)o->unk_50.y));
    sceVu0CopyVector(o, &o->m.m[3]);
    sceVu0CopyVector(&o->m.m[3], &matrix_from_data_001F2160);
    sceVu0ApplyMatrix(&v110, &o->m, &o->inst->nodes[o->node].sample.v[0].x);
    sceVu0AddVector(&o->pos, &o->pos, &v110);
    o->pos.w = 1.0f;
    c = 0;
    if (player_sbss_002022E4 != 0 && player_sbss_002022E4->body != 0) {
        c = 1;
    }
    Vec_GetYawPitchBetween(o, (Vec *)&o->m.m[2],
            c ? &player_sbss_002022E4->body->ctl.pos : &matrix_from_data_001F2160, &ang, 0);
    at = atan2f(o->m.m[2].x, o->m.m[2].z);
    ang += at;
    if (PI < fabsf(ang - o->unk_B0.y)) {
        if (ang < o->unk_B0.y) {
            k = TWO_PI;
        } else {
            k = -TWO_PI;
        }
        ang += k;
    }
    ang -= o->unk_B0.y;
    lim = dt * (o->unk_50.x ? 0.0174499992f * o->unk_50.x : 0.0f);
    if (lim < fabsf(ang)) {
        ang = lim * (f32)(ang < 0.0f ? -1 : 1);
    }
    o->unk_B0.y = ang = ang + o->unk_B0.y;
    o->unk_B0.x += o->unk_60[0] * dt;
    f = atan2f(o->unk_B0.x, 190.0f);
    sceVu0RotMatrixX(&m, &matrix_from_data_001F2170, WRAP(f));
    sceVu0RotMatrixY(&m, &m, WRAP(ang));
    sceVu0CopyMatrix(&o->m, &m);
    sceVu0ScaleVector(&vB0, &o->m.m[1], 10000.0f);
    sceVu0AddVector(&vB0, &vB0, &o->pos);
    if (Map_LineTest(o, &vB0, 3, 6, 0, &vC0)) {
        f = Vec_Distance(o, &vC0);
    } else {
        f = -1.0f;
    }
    sceVu0ScaleVector(&vA0, &o->m.m[1], f);
    sceVu0AddVector(&vA0, &vA0, &o->pos);
    s0 = player_sbss_002022E4;
    if (Proj_FindTarget(o, &vA0, s0, &idx, 0, o->unk_50.z)) {
        Proj_SpawnAttack(o->inst, s0, idx, 0x2B);
        o->life = o->b1 = 0;
        id = (s32)o->unk_60[3];
        if (id != 0) {
            e = (s8 *)Sfx_Spawn(id, 0, 1, 0);
            if (e != 0) {
                s3 = &s0->parts[idx];
                sceVu0CopyMatrix(&m60, &matrix_from_data_001F2170);
                sceVu0CopyVector(m60.m[3], &s3->unk_A0);
                Sfx_SetTransform(e, s0 ? &s0->body->m : &matrix_from_data_001F2170);
            }
        }
    }
    if (o->unk_A8 == 0) {
        t1 = (s32)(s8 *)Sfx_Spawn((s32)o->unk_60[2], 0, 0, 0);
        o->unk_A8 = (s32)t1;
    }
    if (o->unk_A8 != 0) {
        t2 = (s32)o->unk_A8;
        Sfx_SetPosition((s8 *)t2, &vC0);
    }
    o->scale.y = Vec_Distance(&vC0, o);
}

static inline u8 *target(FxParticle *o) {
    u8 **p = (u8 **)o->inst->owner;

    return p != 0 ? *p : 0;
}

static inline s32 is10(u16 v) {
    return v == 0x10;
}

static inline s32 is10or31(u16 v) {
    return v == 0x10 || v == 0x31;
}

static inline s32 ok(FxParticle *o) {
    u8 *s;
    u8 *e;
    u16 type;
    s32 a;
    s32 c;
    u16 sub;
    s32 b;

    s = target(o);
    if (s == 0) {
        return 0;
    }
    e = (void *)Actor_GetBone((s32)s, (u32)o->unk_50.y);
    if (e == 0 || ((F *)(e + 0x138))->b6) {
        return 0;
    }
    type = *(u16 *)s;
    sub = *(u16 *)(s + 0x6D0);
    a = 0;
    if (type == 0x2F && !is10(sub) != 0) {
        a = 1;
    }
    b = 0;
    if (type == 0x43 && !is10or31(sub) != 0) {
        b = 1;
    }
    a = a + b;
    c = 0;
    if (type == 0x6C) {
        if (!is10(sub) != 0) {
            c = 1;
        } else {
            c = c;
        }
    }
    return !(a + c);
}

void Proj_Update(FxParticle *o) {
    volatile f32 ang;
    Rec40c t;
    u8 *e;

    if (!ok(o)) {
        o->life = (f32)(u32)(o->b1 = 0);
        return;
    }
    e = (void *)Actor_GetBone((s32)(target(o)), (u32)o->unk_50.y);
    o->unk_50.w = 1.0f;
    o->unk_B0.x = o->unk_60[1];
    o->unk_A8 = 0;
    Mtx_FromTransform(&t, e);
    o->unk_B0.y = ang = atan2f(t.f[8], t.f[10]);
    Proj_UpdateHoming(o, 0.0f);
}
