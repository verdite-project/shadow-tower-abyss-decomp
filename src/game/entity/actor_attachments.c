#include "actor.h"
#include "common.h"
#include "m2c.h"
#include "game/entity.h"
#include "game/mdl.h"
#include "game/enemy.h"
#include "game/player.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "game/math.h"
#include "game/effect.h"

typedef void (*Cb)(Actor *, f32);

typedef struct {
    Vec a, b;
    Mtx m;
    u32 col;
} Buf;

typedef struct {
    Vec *p;
} __attribute__((aligned(16))) PV;
typedef struct {
    u8 r : 7;
    u8 b7 : 1;
} F7;
extern Mtx matrix_from_data_001F2170;
extern s32 map_sbss_00201E80;
extern F7 D_00222A51[];
void Mdl_AnimateWrap(MdlInst *, u16, f32);
void Mdl_AnimateCur(MdlInst *, u16, u8, u8, f32);
void Mdl_BlendMotion(MdlInst *, u16, u8, u8, f32, f32);
s32 Enemy_GetParamPtr290(void *);
s32 Enemy_IsDead(Actor *);
u16 Enemy_GetMaxHp(Actor *);
void Enemy_Kill(Actor *, s32);
void EnemyScr_Event200COnHit(Actor *, s32, u8);
f32 *Enemy_GetPositionPtr(Actor *);
void Mdl_RunMotionEvents(MdlInst *, u16, f32, f32, void *);
u8 Enemy_Get81(void *);
s32 Enemy_GetCollider(void *, u8, void *, void *);
void Draw_ShadowDisc(ActorPart *);
u8 Enemy_IsAiDisabled(void);
s32 Ent_GetTypeByte(Actor *);
u8 EnemyScr_Event2001(Actor *, s32);
Actor *ActorList_Next(s32 *it);
void Mdl_ResetBones(MdlInst *);
/* Actor_UpdateAttachments__ */

void Actor_UpdateAttachments(Actor *a0, f32 f) {
    ActorCtl *s;
    u32 i;
    ActorPartDef *pt;
    ActorPart *e;
    ActorBody *b;
    Vec v;
    void (*cb)(Actor *, f32);

    b = a0->body;
    s = &b->ctl;
    if (*(u16 *)(*((s8 **)b->ctl.model) + 0x16) == 0) {
        return;
    }
    if (a0->unk_5B7.f.b6) {
        f = 0.0f;
    }
    cb = *(void (**)(Actor *, f32))((s8 *)a0 + 0x538);
    if (cb != 0) {
        cb(a0, f);
        return;
    }
    EnemyScr_Event2012(a0, f);
    Enemy_UpdateMotion(a0, f);
    Mdl_AnimateWrap(s->inst, s->inst->motion, s->inst->frame);
    for (i = 0; i < (u32)a0->part_count; i++) {
        pt = Enemy_GetPartValue(a0, i);
        e = Enemy_GetPart(a0, i);
        {
            f32 w = e->unk_150;
            s16 id;
            f32 g;
            s32 a;
            s32 b2;

            if (w != 0.0f) {
                id = e->id;
                g = e->unk_144;
                a = pt->unk_2A;
                b2 = pt->unk_2B;
                if (w == 1.0f) {
                    Mdl_AnimateCur(s->inst, id, a, b2, g);
                } else {
                    Mdl_BlendMotion(s->inst, id, a, b2, g, 1.0f - w);
                }
            }
        }
    }
    sceVu0SubVector(&v, s->frame + 0x2B0, &s->body->unk_A0);
    sceVu0CopyVector(&s->body->unk_A0, s->frame + 0x2B0);
    sceVu0CopyMatrix(s->frame + 0x280, ((s8 *)s->body) + 0x60);
    Actor_UpdateBones(a0);
    sceVu0ApplyMatrix(&s->unk_A0, &s->unk_60.m[0], &v);
    sceVu0AddVector(&s->pos, &s->pos, &s->unk_A0);
}

#define FF(p, o) (*(f32 *)((s8 *)(p) + (o)))

void Actor_UpdatePhysics(Actor *a, f32 g) {
    s32 i;
    ActorCtl *S;
    u8 r;
    f32 k;

    S = &a->body->ctl;
    r = Enemy_Get5B2b6w2(a);
    k = 3920.0f * g;
    S->unk_50.y += k;
    if (r == 0) {
        Vec v;

        sceVu0ScaleVector(&v, &S->unk_50, g);
        sceVu0AddVector(&S->pos, &v, &S->pos);
    } else if (r == 1) {
        Vec v;

        sceVu0ScaleVector(&v, &S->unk_50, g);
        sceVu0AddVector(&S->pos, &v, &S->pos);
    } else if (r == 2) {
        Vec v;

        S->unk_50.y = 0.0f;
        sceVu0ScaleVector(&v, &S->unk_50, g);
        sceVu0AddVector(&S->pos, &v, &S->pos);
    } else {
        u8 t = 0;
        f32 m = 2.0f;
        f32 b = 0.0f;
        f32 *p;

        EnemyScr_Event2023(a, &t, &m, &b);
        switch (t) {
        case 0:
            b += FF(a, 0x644);
            b += FF(Enemy_GetParamPtr290(a), 0x18);
            break;
        case 1:
            b += FF(a, 0x684);
            b += FF(Enemy_GetParamPtr290(a), 0x18);
            break;
        case 2:
            b += FF(a, 0x664);
            b += FF(Enemy_GetParamPtr290(a), 0x18);
            break;
        case 3:
            p = (f32 *)Enemy_GetModelData((Actor *)(a));
            if (p) {
                b += p[1];
            }
            b += FF(Enemy_GetParamPtr290(a), 0x18);
            break;
        case 4:
            p = (f32 *)Enemy_GetModelData((Actor *)(a));
            if (p) {
                b += p[1];
            }
            break;
        }
        b -= S->pos.y;
        m *= g;
        if (!(b <= m)) {
            b = m;
        }
        if (b < -m) {
            b = -m;
        }
        S->pos.y += b;
        S->unk_50.y = 0.0f;
    }
    if (!(S->pos.y <= 20000.0f)) {
        S->pos.y = 20000.0f;
        S->unk_50.y = 0.0f;
    }
    Enemy_SyncPosition(a);
    if (!(Enemy_GetHeightAboveFloor(a) <= 2000.0f) && !Ent_IsNull0(a)) {
        if (!Enemy_IsDead(a)) {
            Enemy_AddHp(a, -Enemy_GetMaxHp(a) - 1);
            Enemy_Kill(a, 0);
            EnemyScr_Event200COnHit(a, 0, Enemy_GetHpPercent(a));
        }
        Enemy_Get5B3b2(a);
        Enemy_SetStateResetTimer(a, 1);
    }
    for (i = 0; i < a->unk_80; i++) {
        u8 id;
        ActorPart *e;
        u8 n;
        ActorPartDef *p;
        Vec v;
        Mtx M;
        Mtx M2;
        Vec V;

        id = a->pad_520[i];
        p = Enemy_GetPartValue(a, id);
        e = Enemy_GetPart(a, id);
        n = p->unk_2A;
        e->unk_D0.y += k * 0.25f;
        sceVu0ScaleVector(&v, &e->unk_D0, g);
        sceVu0AddVector(&e->unk_A0, &v, &e->unk_A0);
        sceVu0CopyMatrix(&M, &matrix_from_data_001F2170);
        M.m[0].x = e->unk_C0.x;
        M.m[1].y = e->unk_C0.y;
        M.m[2].z = e->unk_C0.z;
        Quat_ToMatrixB(&M2, &e->unk_130);
        sceVu0MulMatrix(&e->unk_E0, &e->unk_E0, &M2);
        sceVu0ApplyMatrix(&V, &e->unk_E0, &e->unk_120);
        sceVu0MulMatrix(&M, &M, &e->unk_E0);
        sceVu0AddVector(&M.m[3], &e->unk_A0, &V);
        sceVu0CopyMatrix(S->frame + (n + 1) * 0x140 + 0x100, &M);
        if (!(e->unk_A0.y - Enemy_GetPositionPtr(a)[1] <= 5000.0f)) {
            Enemy_HidePart(a, id);
            e->unk_A0.y = 5000.0f + Enemy_GetPositionPtr(a)[1];
        }
    }
}

void Actor_UpdateCollision(Actor *a, s32 skip, f32 dt) {
    ActorCtl *b;
    Vec v;

    b = &a->body->ctl;
    if (!Ent_IsNull0(a) && skip) {
        return;
    }
    Enemy_Set5B6b2(a, 0);
    Enemy_Set5B6b3(a, 0);
    if (a->attack) {
        Mdl_RunMotionEvents(
                b->inst, b->inst->motion, b->inst->frame, b->inst->prev_frame, a->attack);
    } else {
        Mdl_RunMotionEvents(b->inst, b->inst->motion, b->inst->frame, b->inst->prev_frame,
                Combat_DispatchAttack);
    }
    if (!Ent_IsNull0(a)) {
        Actor_OffsetColliders(a, &b->unk_A0);
        Actor_ResolveActorCollision(a, dt);
    }
    if (!Ent_IsNull0(a) && ((&map_sbss_00201E80)[2] || (&map_sbss_00201E80)[3])) {
        if (a->collide) {
            a->collide(a, dt);
        } else {
            Actor_ResolveWallCollision(a, dt);
            Actor_ResolveGround(a, dt);
        }
    }
    if (!skip) {
        if (a->update) {
            a->update(a, dt);
        } else {
            Enemy_UpdateAI(a, dt);
        }
    }
    if (Ent_IsNull0(a)) {
        sceVu0SubVector(&v, &b->pos, &b->base->unk_10);
        Actor_OffsetColliders(a, &v);
        Actor_ResolveActorCollisionB(a, dt);
        sceVu0CopyVector(&v, &b->pos);
        if (a->collide) {
            a->collide(a, dt);
        }
        b->base->area = 0;
        if (b->unk_D0.hit) {
            Actor_ProcessHitEvents(a);
        }
        if (a->update_move) {
            a->update_move(a, dt);
        }
        sceVu0SubVector(&v, &b->pos, &v);
        Actor_OffsetColliders(a, &v);
    } else {
        b->base->area = 0;
        Actor_ProcessHitEvents(a);
        if (a->update_move) {
            a->update_move(a, dt);
        } else {
            Actor_UpdateAttachedColliders(a);
        }
    }
    if (a->animate) {
        if (Ent_IsNull0(a)) {
            Player_UpdateArmBones(a);
        }
    } else {
        Enemy_UpdateSfxTransform(a);
    }
    sceVu0CopyVector(b->body, &b->pos);
    sceVu0CopyVector(&b->body->unk_40, &b->unk_50);
}

void Actor_UpdateTransform(Actor *a, f32 f, s32 flag) {
    Mtx M;
    PV P;
    PV Q;
    Vec V;
    Buf L1;
    Mtx M3;
    Buf L2;
    ActorCtl *s;
    u8 i;
    u8 n;
    ActorPartDef *e;
    u32 j;
    ActorPart *g;
    Vec *b;

    s = &a->body->ctl;
    if (!Ent_IsNull0(a) && flag) {
        return;
    }
    Actor_UpdatePhysics(a, f);
    if ((*((Rec18 **)s->model))->x16 == 0) {
        return;
    }
    Actor_UpdateAttachments(a, f);
    n = Enemy_Get81(a);
    for (i = 0; i < n; i++) {
        P.p = 0;
        Q.p = 0;
        if ((u8)Enemy_GetCollider(a, i, &P.p, &Q.p)) {
            e = Enemy_GetPartValue(a, a->unk_82[i]);
            sceVu0CopyMatrix(&M, s->frame + (e->unk_2A + 1) * 0x140 + 0xC0);
            sceVu0CopyVector(Q.p, P.p);
            sceVu0CopyVector(&V, &e->unk_A0);
            V.w = 1.0f;
            sceVu0ApplyMatrix(P.p, &M, &V);
            P.p->w = e->unk_A0.w * s->scale[1];
            Q.p->w < 0.0f ? sceVu0CopyVector(Q.p, P.p) : (void)0;
            if (D_00222A51[0].b7 && !Ent_IsNull0(a)) {
                sceVu0CopyMatrix(&L1.m, &matrix_from_data_001F2170);
                L1.col = 0x4000FF00;
                sceVu0CopyVector(&L1.a, Q.p);
                sceVu0SubVector(&L1.b, P.p, Q.p);
                L1.b.w = sqrtf(sceVu0InnerProduct(&L1.b, &L1.b));
                sceVu0Normalize(&L1.b, &L1.b);
                Draw_ShadowDisc(&L1);
            }
        } else {
            if (P.p) {
                P.p->w = -100.0f;
            }
            if (Q.p) {
                Q.p->w = -100.0f;
            }
        }
    }
    for (j = 0; j < (u32)a->part_count; j++) {
        e = Enemy_GetPartValue(a, j);
        if (e->unk_2D.f.b5) {
            sceVu0CopyVector(&s->parts[j].unk_20.m[0], &s->parts[j].unk_0);
            sceVu0CopyVector(&s->parts[j].unk_20.m[1], &s->parts[j].unk_10);
            g = &s->parts[j];
            b = &g->unk_10;
            sceVu0CopyMatrix(&M3, s->frame + (e->unk_2A + 1) * 0x140 + 0xC0);
            sceVu0CopyVector(&g->unk_0, &e->unk_0);
            g->unk_0.w = 1.0f;
            sceVu0CopyVector(b, &e->unk_10);
            b->w = 1.0f;
            sceVu0ApplyMatrix(&g->unk_0, &M3, &g->unk_0);
            sceVu0ApplyMatrix(b, &M3, b);
            sceVu0SubVector(b, b, &g->unk_0);
            b->w = 0.0f;
            f = sqrtf(sceVu0InnerProduct(b, b));
            sceVu0Normalize(b, b);
            g->unk_0.w = e->unk_0.w * s->scale[1];
            b->w = f;
            if (D_00222A51[0].b7 && !Ent_IsNull0(a) && !(Enemy_GetPart(a, j)->unk_160.b & 1) &&
                    j != s->body->unk_B7 && j != s->body->unk_B6) {
                sceVu0CopyMatrix(&L2.m, &matrix_from_data_001F2170);
                L2.col = 0x40FFFFFF;
                sceVu0CopyVector(&L2.a, &g->unk_0);
                sceVu0CopyVector(&L2.b, b);
                Draw_ShadowDisc(&L2);
            }
        }
    }
}

void Combat_UpdateAttackWrap(
        s32 arg0, s32 arg1, s32 arg2, Arg_PlayerProc_Collide *arg3, s32 arg4, s32 arg5) {
    Combat_UpdateAttack((void *)arg0, arg1, (void *)arg2, arg3, arg4, arg5);
}

void Actor_Translate(s8 *arg0, s32 arg1_in) {
    f32 *arg1 = (f32 *)arg1_in;
    f32 *a[4];
    f32 *b[4];
    u8 i;
    u8 n;

    sceVu0AddVector((f32 *)(arg0 + 0x620), (f32 *)(arg0 + 0x620), arg1);
    sceVu0AddVector((f32 *)(arg0 + 0x640), (f32 *)(arg0 + 0x640), arg1);
    sceVu0AddVector((f32 *)(arg0 + 0x660), (f32 *)(arg0 + 0x660), arg1);
    sceVu0AddVector((f32 *)(arg0 + 0x680), (f32 *)(arg0 + 0x680), arg1);
    n = Enemy_Get81(arg0);
    for (i = 0; i < n; i++) {
        a[0] = 0;
        b[0] = 0;
        if ((u8)Enemy_GetCollider(arg0, i, a, b)) {
            sceVu0AddVector(a[0], a[0], arg1);
            sceVu0AddVector(b[0], b[0], arg1);
        }
    }
}

void Combat_ProcessHitWrap(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Combat_ProcessHit(arg0, (void *)arg1, arg2, arg3);
}

u8 Actor_IsFlag1Clear(s32 arg0, s32 arg1, ActorPart *s) {
    return !(s->unk_160.b & 1);
}

static inline u8 can(Actor *a0, Actor *a2) {
    if (Ent_IsNull0(a0)) {
        if (Ent_IsNull0(a2)) {
            return 0;
        }
        return 1;
    }
    return EnemyScr_Event2001(a0, Ent_GetTypeByte(a2));
}

u8 Actor_CanTarget(FxInstance *a0, Actor *a1) {
    u8 ok;
    Actor *o;
    u8 r;

    ok = 1;
    o = (Actor *)Sfx_GetOwner(a0);
    if (o && o->unk_5A0.f.b0 && o->unk_5A0.f.b2) {
        if (Enemy_IsAiDisabled()) {
            r = 0;
        } else {
            r = can(o, a1);
        }
        ok = r;
    }
    return ok;
}

void Actor_UpdateAllVisibility(void) {
    s32 it = 0;
    Actor *o;

    for (o = ActorList_Next(&it); o; o = ActorList_Next(&it)) {
        Mdl_ResetBones((MdlInst *)(((s32)o->body->ctl.inst_handle)));
    }
}
