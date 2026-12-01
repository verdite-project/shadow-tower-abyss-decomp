#include "m2c.h"
#include "game/data.h"
#include "game/enemy.h"
#include "sdk/libvu0.h"
#include "game/model.h"

typedef struct {
    u8 id;
    u8 spd;
    u16 x : 5;
    u16 y : 5;
} Rec;

/* a view of MdlInst, not merged */
typedef struct {
    u8 pad[8];
    u32 id;
    f32 f;
    u8 pad10[0xC];
    f32 x1C;
} Mdl;

/* a view of ActorCtl, not merged */
typedef struct {
    u8 pad[0xC];
    s32 *pC;
    u8 pad10[8];
    s8 *p18;
    u8 pad1C[4];
    Rec *p20;
    u8 pad24[4];
    Mdl *p28;
} Sub;

typedef struct {
    u8 pad[0x140];
    s16 id;
    u8 p142[2];
    f32 f144;
    f32 f148;
    u8 p14C[4];
    f32 f150;
} Ent;

typedef struct {
    u8 pad0[0x140];
    u16 x140;
    u8 pad142[2];
    f32 x144;
    f32 x148;
    u8 pad14C[4];
    f32 x150;
} Ent_0013CBC0;

typedef struct {
    u8 pad0[0xC];
    f32 xC;
    f32 x10;
    f32 x14;
} Q_0013CBC0;

f32 Mdl_GetMotionLength(MdlRes *, u16);
s32 Rand_Next(void);
u8 EnemyScr_Event2005Turn(Actor *, s16);
u8 EnemyScr_Event2003React(Actor *, s16);
s32 Enemy_IsDead(Actor *);
void Enemy_Set5B3b7(Actor *, int);
s32 MapColl_SphereCastAll(void *, void *, void *, u8, u8);
s32 MapColl_SphereCast(void *, void *, void *, u16, u8, u8);
s32 MapColl_CapsuleCastAll(void *, void *, void *, s32, s32);
s32 MapColl_CapsuleCast(void *, void *, void *, u16, s32, s32);

void Enemy_AttachEffect(Actor *a, u8 slot, s16 id, s8 dx, s8 dy, u8 flags) {
    f32 scale;
    f32 x;
    f32 y;
    Sub *s;
    Mdl *m;
    Ent *e;
    Rec *r;
    u32 i;

    scale = 1.0f;
    if ((u8)Enemy_Get5B5mF(a) & 4) {
        scale = 0.75f;
    }
    if (id == -1) {
        return;
    }
    if (id >= 1000 && slot != 0xFF) {
        e = (Ent *)Enemy_GetPart(a, slot);
        e->f150 = 1.0f;
        e->id = (*(u8 **)((s8 *)a + 0x514))[id * 4 - 4000];
        e->f148 = scale * (u2f((*(u8 **)((s8 *)a + 0x514))[id * 4 - 3999]) * 0.0078125f);
        e->f144 = 0;
        return;
    }
    i = (u16)id;
    s = &a->body->ctl;
    r = &s->p20[i];
    x = 0.033333335f * (f32)(dx + r->x);
    y = 0.033333335f * (f32)(dy + r->y);
    if (flags & 2) {
        x = 0.0f;
        s->p28->x1C = 0;
    } else if (flags & 1) {
        m = s->p28;
        if (m->id == r->id && !(m->f < Mdl_GetMotionLength((void *)(*s->pC), r->id))) {
            x = 0.0f;
            m->x1C = 0;
        }
    }
    Mdl_SetBoneRotation(s->p28, s->p20[i].id, scale * (u2f(s->p20[i].spd) * 0.0078125f), x, y);
    sceVu0CopyVector(s->p18 + 0xA0, &zero_vec_003139A0);
}

/* Enemy_SetMotion through Enemy_UpdateMotion: one translation unit. Enemy_SetMotion
   is static here, so CodeWarrior knows which registers it keeps and its
   callers do not reload them (Enemy_StartIdleMotion, Enemy_UpdateMotion). */

static void Enemy_SetMotion(void *p, s16 v, s8 b, s8 c, s32 d) {
    Actor *a = p;

    a->x6D2 = v;
    a->x6D4 = b;
    a->x6D5 = c;
    a->x6D6 = d;
    if ((v >= 8 && v < 12) || (v >= 16 && v < 19) || (v >= 40 && v < 44) || (v >= 48 && v < 51)) {
        a->flags5B5.f.b6 = 1;
    } else {
        a->flags5B5.f.b6 = 0;
    }
}

void Enemy_SelectMotion(Actor *a, u8 kind, s16 v, s32 a3) {
    s16 id = -1;

    switch (kind) {
    case 0:
        if (v == 0 && (a->x6B4[a->flags5B0.f.b0] & 0x400)) {
            v = !((Rand_Next() & 3) != 0);
        }
        id = (a->flags5B0.f.b0 << 5) + (v | a->flags5B0.f.b2);
        break;
    case 1:
        id = (a->flags5B0.f.b0 << 5) + 2;
        break;
    case 2:
        id = (a->flags5B0.f.b0 << 5) + 3;
        break;
    case 3:
        id = v + ((a->flags5B0.f.b0 << 5) + 4) + a->flags5B0.f.b1 * 2;
        break;
    case 4:
        if (a->a3 < 4) {
            id = a->a3 + ((a->flags5B0.f.b0 << 5) + 8);
        } else {
            id = (a->a3 - 4) + ((a->flags5B0.f.b0 << 5) + 0x10);
        }
        break;
    case 7:
        id = (a->flags5B0.f.b0 << 5) + 0x14;
        break;
    case 8:
        id = (a->flags5B0.f.b0 << 5) + 0x15;
        break;
    case 9:
        id = (a->flags5B0.f.b0 << 5) + 0x16;
        break;
    case 13:
        id = (a->flags5B0.f.b0 << 5) + 0x1A;
        break;
    case 14:
        id = (a->flags5B0.f.b0 << 5) + 0x1B;
        break;
    case 15:
        id = (a->flags5B0.f.b0 << 5) + 0x1C;
        break;
    case 16:
        id = (a->flags5B0.f.b0 + 0xA0) + v * 2;
        break;
    case 0xFF:
        id = v;
        break;
    }
    if (id != -1) {
        Enemy_SetMotion(a, id, 5, 0, a3);
    }
}

s32 Enemy_StartIdleMotion(Actor *o) {
    if (Enemy_Get5B1b5(o) == 0) {
        Enemy_SetMotion(o, (o->flags5B0.b & 1) * 32 + 0x13, 0, 0, 2);
        Enemy_Set5B1b5(o, 1);
    }
    return 0;
}

u8 Enemy_TryStartMoveMotion(Actor *o) {
    u8 r;
    s16 k = (o->d4 & 3) + (o->flags5B0.f.b0 * 32 + 12);

    r = EnemyScr_Event2009Move(o, k);
    if (!r) {
        Enemy_SetMotion(o, k, 0, 0, 2);
    }
    Enemy_Set5B1b5(o, 1);
    return r;
}

u8 Enemy_TryStartTurnMotion(Actor *a) {
    u8 r;
    s16 v;

    v = (a->flags5B0.f.b0 << 5) + 0x19;
    if ((u8)Enemy_Get5B2b6w2(a) == 2) {
        v = (a->flags5B0.f.b0 << 5) + 0x17;
        a->flags5B6.f.b0 = 1;
    } else if ((u8)Enemy_Get5B2b6w2(a) == 1) {
        v = (a->flags5B0.f.b0 << 5) + 0x17;
    }
    r = EnemyScr_Event2005Turn(a, v);
    if (r == 0) {
        Enemy_SetMotion(a, v, 0, 0, 2);
    }
    Enemy_Set5B1b5(a, 1);
    return r;
}

u8 Enemy_TryStartAttackMotion(Actor *a, u8 b, u8 c) {
    u8 r;
    s16 v;

    if (b == 0xFF) {
        v = (a->flags5B0.f.b0 << 5) + 0x18;
    } else {
        v = Enemy_GetPartAngle(a, b);
        v += (s16)(a->flags5B0.f.b0 + 2 + c * 2);
    }
    r = EnemyScr_Event2004Attack(a, v, (u8)b);
    if (r == 0) {
        Enemy_SetMotion(a, v, 0, 0, 2);
    }
    Enemy_Set5B1b5(a, 1);
    return r;
}

u8 Enemy_TryStartReactMotion(Actor *a, u8 b) {
    s16 v;
    u8 r;

    if ((u8)Enemy_Get5B2b6w2(a) == 2) {
        v = a->flags5B0.f.b0 * 32 + 0x17;
    } else if ((u8)Enemy_Get5B2b6w2(a) == 1) {
        v = a->flags5B0.f.b0 * 32 + 0x17;
    } else if (b == 0xFF) {
        v = a->flags5B0.f.b0 * 32 + 0x18;
    } else {
        v = Enemy_GetPartAngle(a, b);
        v += a->flags5B0.b & 1;
    }
    r = EnemyScr_Event2003React(a, v);
    if (r == 0) {
        Enemy_SetMotion(a, v, 0, 0, 2);
    }
    Enemy_Set5B1b5(a, 1);
    if ((u8)Enemy_Get5B2b6w2(a) == 2) {
        a->flags5B6.f.b0 = 1;
    }
    return r;
}

static inline void jump(Actor *a, f32 dt) {
    Vec t;
    ActorCtl *p = &a->body->ctl;

    p->x50.y = 333.2f * (u2f(*(u16 *)(a->unk4B0 + 0x246)) / 4096.0f);
    sceVu0ScaleVector(&t, &p->x50, dt);
    sceVu0AddVector(&p->pos, &t, &p->pos);
    Enemy_Set5B2b6w2(a, 1);
}

void Enemy_UpdateMotion(Actor *a, f32 dt) {
    u8 i;
    u32 j;
    Ent_0013CBC0 *e;
    f32 rem;
    f32 over;
    f32 lim;
    f32 t;
    Q_0013CBC0 **s;
    f32 *pc;

    rem = dt;
    if ((u8)Enemy_Get5B2b6w2(a) == 2) {
        if (a->flags5B6.f.b0) {
            jump(a, dt);
            a->flags5B6.f.b0 = 0;
        }
    } else {
        a->flags5B6.f.b0 = 0;
    }
    if ((u8)Enemy_Get5B2b6w2(a) == 1 && Enemy_Get5B2b5(a)) {
        Enemy_Set5B2b6w2(a, 0);
        Enemy_SetMotion(a,
                Enemy_IsDead(a) ? (s16)((a->flags5B0.f.b0 << 5) + 0x1F)
                                : (s16)((a->flags5B0.f.b0 << 5) + 0x1E),
                5, 0, 2);
        Enemy_Set5B1b5(a, 1);
    }
    for (i = 0; (rem > 0.0f) && i < 4; i++) {
        if (a->x6D2 >= 0) {
            if (a->x6D0 < 0) {
                a->x6D6u = 2;
            }
            Enemy_AttachEffect(a, 0xFF, a->x6D2, a->x6D4, a->x6D5, a->x6D6u);
            a->x6D0 = a->x6D2;
            a->x6D2 = -1;
        }
        if (Enemy_Get5B5b7(a)) {
            Enemy_Set5B5b7(a, 0);
            Enemy_Set5B1b3IfUnlocked(a, 0);
            Enemy_Set5B1b4IfUnlocked(a, 0);
        } else if (Enemy_Get5B1b3(a)) {
            Enemy_Set5B5b7(a, 0);
            Enemy_Set5B1b3IfUnlocked(a, 0);
            Enemy_Set5B1b4IfUnlocked(a, 0);
        } else if (Enemy_Get5B1b4(a) && !a->flags5B0.f.b7) {
            Enemy_Set5B5b7(a, 0);
            Enemy_Set5B1b3IfUnlocked(a, 0);
            Enemy_Set5B1b4IfUnlocked(a, 0);
        } else {
            over = 0.0f;
            lim = Enemy_PlayModelAnim(a, Enemy_GetModelField8(a));
            s = &a->body->ctl.inst;
            (*s)->x10 = (*s)->xC;
            (*s)->xC = (*s)->xC + rem * (*s)->x14;
            pc = &(*s)->xC;
            if (!((*s)->xC <= lim)) {
                over = (*s)->xC - lim;
                (*s)->xC = lim;
            }
            rem = over;
            Enemy_Set5B5b7(a, 0);
            Enemy_Set5B1b3IfUnlocked(a, 0);
            Enemy_Set5B1b4IfUnlocked(a, 0);
        }
        if (!(rem <= 0.0f)) {
            Enemy_Set5B1b5(a, 0);
            Enemy_Set5B3b7(a, 0);
            if ((u8)Enemy_Get5B2b6w2(a) == 2) {
                jump(a, dt);
            }
            if ((u8)Enemy_Get5B2b6w2(a) == 1) {
                Enemy_SetMotion(a, (a->flags5B0.f.b0 << 5) + 0x1D, 5, 0, 1);
                Enemy_Set5B1b5(a, 1);
            } else if (!a->flags5B0.f.b7) {
                if (!Enemy_IsDead(a) && !(u8)EnemyScr_Event2002(a)) {
                    rem = 0.0f;
                }
            } else {
                if (!(u8)EnemyScr_Event2016(a)) {
                    rem = 0.0f;
                }
            }
        }
    }
    if (!a->flags5B0.f.b7 && !(rem <= 0.0f) && Enemy_IsDead(a)) {
        Enemy_Set5B2b0(a, 1);
        Enemy_SetStateResetTimer(a, 1);
    }
    for (j = 0; j < a->partCount; j++) {
        e = (Ent *)Enemy_GetPart(a, j);
        if (e->x150 != 0.0f) {
            lim = Mdl_GetMotionLength((void *)(**(s32 **)&a->body->ctl.model), e->x140);
            t = e->x144;
            t += dt * e->x148;
            if (!(t <= lim)) {
                t -= lim;
            }
            e->x144 = t;
        }
    }
}

void Enemy_Clear5B7b7(Actor *o) {
    int v = 0;

    o->flags5B7.f.b7 = v;
}

u64 Enemy_Get5B7b7(Actor *arg0) {
    return (u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B7) << 0x38) >> 0x3F;
}

void Enemy_ResetVectors(void *o_in, u8 unused1) {
    Actor *o = (Actor *)o_in;
    f32 a[4];
    f32 b[4];
    f32 c[4];
    f32 d[4];

    sceVu0CopyVector(a, &o->x660);
    sceVu0CopyVector(b, &o->x670);
    sceVu0CopyVector(c, &o->body->ctl.body->pos.x);
    sceVu0CopyVector(d, ((f32 *)o->body->ctl.body) + 8);
}

s32 Enemy_RaycastMapA(O *o, Out *out, Rec20B *v, u8 m2, u8 m1) {
    Rec20B c;
    u16 i;

    c = *v;
    if (m1 & 1) {
        MapColl_SphereCastAll((void *)(o), (void *)(out), (void *)(&c), m2, 0);
    }
    if ((m1 & 2) && o != 0) {
        for (i = 0; i < o->n; i++) {
            MapColl_SphereCast((void *)(o), (void *)(out), (void *)(&c), i, m2, 0);
        }
    }
    return out->x24;
}

s32 Enemy_RaycastMapB(
        Obj_Enemy_RaycastMapB *o, Res_Enemy_RaycastMapB *res, Rec20B *ray, s32 a3, u8 f) {
    Rec20B r;
    u16 j;

    r = *ray;
    if (f & 1) {
        MapColl_CapsuleCastAll(o, res, &r, a3, 1);
        if (res->hit) {
            return res->hit;
        }
    }
    if ((f & 2) && o) {
        for (j = 0; j < o->n; j++) {
            MapColl_CapsuleCast(o, res, &r, j, a3, 1);
            if (!(res->hit != 0) == 0) {
                return res->hit;
            }
        }
    }
    return res->hit;
}

s32 Enemy_RaycastMapC(s8 *o, Word16 *res, Ray_Enemy_RaycastMapC *src, s32 mode, u8 fl) {
    Ray_Enemy_RaycastMapC ray;
    u16 i;

    ray = *src;
    if (fl & 1) {
        MapColl_CapsuleCastAll(o, res, &ray, mode, 0);
    }
    if ((fl & 2) && o != NULL) {
        for (i = 0; i < *(u16 *)(o + 0x6E); i++) {
            MapColl_CapsuleCast(o, res, &ray, i, mode, 0);
        }
    }
    return res->w[9];
}
