#include "game/effect.h"
#include "sdk/libvu0.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/player.h"
#include "game/collision.h"

typedef union {
    u128 q[4];
    f32 f[16];
    s32 w[16];
} M;

typedef struct {
    Vec a;
    Vec b;
} Ray;

typedef struct {
    u8 pad[0xC];
    s32 xC;
} C;

typedef struct {
    u8 pad[0xC];
    union {
        s32 w;
        Flags8 f;
    } c;
} Ent;

typedef struct {
    u8 pad[0xC];
    Flags8 c;
    Flags8 d;
} S;

extern Vec matrix_from_data_001F2140;

s32 Attack_TestActor(FxParticle *o, Actor *a, Ray *ray, AttackHit *out);
u64 Attack_GetFlagB2(void *arg0);
s32 Attack_IsActive(Actor *o);
s32 Attack_IsNull(u16 *arg0);
u8 Attack_GetHitMask(FxParticle *o);
u8 Attack_GetCollFlags(S *a);
u8 *Attack_GetParams(FxParticle *a);
void Fx_GetWorldMatrix(FxParticle *, Mtx *);
void Seg_Init(Float8 *, f32 *, f32 *, f32);
s32 Map_RaycastCapsule(Vec *, Vec *, u8, s32, M *);
s32 Map_RaycastNearest(Rec20E *, u8, s32, Rec40c *);
u8 Enemy_IsBusy(Actor *);
s32 Attack_Ricochet(void *, void *);
s32 Attack_SpawnHitEffect(FxParticle *, Actor *, u8, AttackHit *, s32);
s32 Actor_IsFlag1Clear(FxInstance *, Actor *, s8 *, ActorPartDef *);

static inline FxEmitter *ent(FxInstance **t, u16 *i) {
    return (*t)->emitters[*i];
}

static inline u8 mask(FxParticle *o) {
    u8 m = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        C *c = (C *)Attack_GetParams((void *)o) + i;

        if (c->xC) {
            m |= Attack_GetCollFlags((void *)c);
        }
    }
    return m;
}

s32 Attack_TraceProjectile(FxParticle *o, f32 unused1) {
    s32 ret;
    Ray ray;
    M best;
    Vec pos;
    M h2;
    M h1;
    AttackHit bres;
    Mtx m;
    Vec v160;
    AttackHit res;
    Rec20 seg;
    AttackHit r;
    FxEmitter *e;
    s32 i1;
    u8 m1;
    s32 r3;
    s32 i2;
    u16 *pi;
    FxInstance **pt;
    u8 m2;
    s32 h;
    f32 min;
    s32 idx;
    u8 fl;
    Actor *a;
    Actor *ba;

    pi = &o->node;
    pt = &o->inst;
    if (!ent(pt, pi)->b1) {
        return 0;
    }
    ret = 0;
    if (o->local) {
        Fx_GetWorldMatrix(o, &m);
        sceVu0CopyVector(&pos, &m.m[3]);
    } else {
        sceVu0CopyVector(&pos, &o->pos);
    }
    e = ent(pt, pi);
    Seg_Init((Float8 *)(&ray), (f32 *)(&o->unk_100), (f32 *)(&pos),
            (&e->mods[e->x4].x4 + e->x5)[1 + e->x6 * 3]);
    m1 = 0;
    for (i1 = 0; i1 < 4; i1++) {
        C *c = (C *)Attack_GetParams((void *)o) + i1;

        if (c->xC) {
            m1 |= Attack_GetCollFlags((void *)c);
        }
    }
    r3 = Map_RaycastCapsule(&o->unk_100, &pos, m1, 0, &h2);
    m2 = 0;
    for (i2 = 0; i2 < 4; i2++) {
        C *c = (C *)Attack_GetParams((void *)o) + i2;

        if (c->xC) {
            m2 |= Attack_GetCollFlags((void *)c);
        }
    }
    h = Map_RaycastNearest((Rec20E *)(&ray), m2, (s32)(0), (Rec40c *)(&h1));
    if (h && r3) {
        min = Vec_Distance(&h1, &o->unk_100);
        best = *(min < Vec_Distance(&h2, &o->unk_100) ? &h1 : &h2);
    } else if (r3) {
        best = h2;
    } else if (h) {
        best = h1;
    } else {
        best.w[9] = 0;
    }
    min = 5.0f;
    idx = -1;
    fl = Attack_GetHitMask((void *)o);
    ba = 0;
    for (a = ActorList_NextB(); a; a = ActorList_NextTargetable()) {
        if (Attack_IsNull((void *)a) && !(fl & 1)) {
            continue;
        }
        if (Attack_IsActive((void *)a) && !(fl & 2)) {
            continue;
        }
        if (Attack_GetFlagB2(a) && !(fl & 8)) {
            continue;
        }
        if (!Actor_CanTarget(o->inst, a)) {
            continue;
        }
        if (Enemy_IsBusy(a)) {
            continue;
        }
        Enemy_CopyPosition(a, &v160);
        sceVu0CopyVector(&seg.p, &v160);
        seg.p.y -= u2f(a->def->height);
        seg.p.w = u2f(a->def->radius);
        sceVu0CopyVector(&seg.d, &matrix_from_data_001F2140);
        seg.d.w = u2f(a->def->height);
        Seg_ClosestPoints((void *)(&res), (void *)(&ray), (void *)(&seg));
        if (res.s.hit) {
            s32 k;

            r.s.hit = 0;
            k = Attack_TestActor((void *)o, (void *)a, &ray, &r);
            if (k != -1 && r.s.a.w < min) {
                idx = k;
                ba = a;
                min = r.s.a.w;
                bres = r;
            }
        }
    }
    if (idx != -1) {
        if (best.w[9] && best.f[3] < min) {
            if (Attack_Ricochet((void *)(o), (void *)(&best))) {
                ret = 1;
            }
        } else {
            if (Attack_SpawnHitEffect(o, ba, idx, &bres, 2)) {
                ret = 1;
            }
        }
    } else if (best.w[9]) {
        if (Attack_Ricochet((void *)(o), (void *)(&best))) {
            ret = 1;
        }
    }
    return ret;
}

s32 Attack_TestActor(FxParticle *o, Actor *a, Ray *ray, AttackHit *out) {
    s32 ret;
    s32 i;
    f32 best;
    s8 *seg;
    ActorPartDef *ai;
    AttackHit r;

    best = 5.0f;
    ret = -1;
    out->s.hit = 0;
    for (i = 0; i < a->part_count; i++) {
        seg = (s8 *)&a->parts[i];
        ai = a->part_defs[i];
        if (!ai->unk_2D.f.b5) {
            continue;
        }
        if (a->id != 0 && ai->kind == 1) {
            continue;
        }
        if (a->id != 0 && ai->kind == 2) {
            continue;
        }
        if (!Actor_IsFlag1Clear(o->inst, a, seg, ai)) {
            continue;
        }
        Seg_ClosestPoints((void *)(&r), (void *)(ray), (void *)(seg));
        if (r.s.hit == 0) {
            continue;
        }
        if (r.s.a.w < best) {
            ret = i;
            best = r.s.a.w;
            *out = r;
        }
    }
    return ret;
}

u64 Attack_GetFlagB2(void *arg0) {
    return (u64)((s64)M2C_FIELD(M2C_FIELD(arg0, void **, 0x4B0), u8 *, 0x2AD) << 0x3D) >> 0x3F;
}

s32 Attack_IsActive(Actor *o) {
    return o->id != 0 && !o->def->unk_2AD.b2;
}

s32 Attack_IsNull(u16 *arg0) {
    return *arg0 == 0;
}

static inline u8 bits(Ent *e) {
    u8 m = 0;

    if (e->c.w == 0) {
        return 0;
    }
    if (e->c.f.f.b0) {
        m |= 1;
    }
    if (e->c.f.f.b1) {
        m |= 2;
    }
    if (e->c.f.f.b2) {
        m |= 4;
    }
    if (e->c.f.f.b3) {
        m |= 8;
    }
    return m;
}

u8 Attack_GetHitMask(FxParticle *o) {
    u8 r;
    s32 i;
    FxEmitter *t;
    Ent *e;

    r = 0;
    t = o->inst->emitters[o->node];
    {
        s32 a = t->x4 * 20;

        e = (Ent *)(t->x6 * 12 + (t->x5 * 4 + (a + (s32)t)) + 0x108);
    }
    for (i = 0; i < 4; i++) {
        r |= bits(&e[i]);
    }
    return r;
}

u8 Attack_GetCollFlags(S *a) {
    u8 r = 0;

    if (a->c.f.b4) {
        r |= 2;
    }
    if (a->c.f.b5) {
        r |= 4;
    }
    if (a->c.f.b6) {
        r |= 8;
    }
    if (a->c.f.b7) {
        r |= 0x10;
    }
    if (a->d.f.b0) {
        r |= 0x20;
    }
    if (a->d.f.b1) {
        r |= 0x40;
    }
    if (a->d.f.b2) {
        r |= 0x80;
    }
    return r;
}

u8 *Attack_GetParams(FxParticle *a) {
    FxEmitter *t = a->inst->emitters[a->node];
    s32 x = t->x4 * 0x14;

    return (u8 *)(t->x6 * 0xC + (t->x5 * 4 + (x + (s32)t)) + 0x108);
}
