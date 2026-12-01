#include "m2c.h"
#include "game/item.h"
#include "common.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/player.h"
#include "game/save.h"
#include "game/ui.h"
#include "game/script.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/math.h"
#include "game/entity.h"
#include "game/core.h"
#include "game/sound.h"
#include "game/effect.h"

InventoryEntry *Inventory_GetEntry(s16);

typedef struct {
    u8 pad[0x10];
    u8 tbl[1][0x100];
} T;

typedef struct {
    u8 pad[0x10010];
    Vec tbl[1];
} Obj;

typedef struct {
    u8 pad[0x10010];
    Vec s[1];
} Big;

typedef struct {
    u8 pad[0xC];
    f32 xC;
} Q;

typedef struct {
    Q *p;
    s32 pad[2];
} QP __attribute__((aligned(16)));

typedef struct {
    u8 pad0[0x34];
    u16 x34;
    u16 x36;
    u8 x38;
    u8 x39;
    u8 x3A;
    u8 x3B;
    u8 pad3C[4];
} T_EnemyCmd_FindSpawnPoint;

typedef struct {
    u8 pad0[0x24];
    s32 x24;
    u8 pad28[0x18];
} Buf;

typedef struct {
    u8 pad[2];
    u8 x2;
} C_EnemyCmd_Nop;

typedef struct {
    char p[0x154];
    s32 x154;
} S_EnemyCmd_PlaySe;

/* a view of ScriptCmd, not merged */
typedef struct {
    char p[8];
    u16 x8;
    char p2[6];
    u8 x10;
} A_EnemyCmd_Nop;

typedef struct {
    u8 b[12];
    f32 v;
} T_EnemyCmd_ShakeCamera;

extern ScriptSlot *enemy_script_sbss_00201FA8;
extern s32 map_sbss_00201E80;
extern Float2 enemy_script_sdata_00201C50;

u8 Enemy_PickRandomWaypoint(T *arg0, Vec *pos);
u8 Enemy_FindWaypointDir(Obj *o, Vec *pos, u8 a, u8 b);
u8 Enemy_FindNearestWaypoint(Obj *o, Vec *pos);
Vec *Player_GetRotationPtr(void);
void Player_CopyPosition(s8 *);
void sceVu0SubVector(void *, void *, void *);
f32 sceVu0InnerProduct(void *, void *);
void sceVu0CopyVector(void *, void *);
s32 Script_SendEvent(void *, s32, void *);
s32 Script_GetResultU8(void *, u8, s32);
Actor *ActorList_Next(s32 *);
u8 Ent_GetTypeByte(u16 *);
s32 Enemy_IsDead(Actor *);
s32 Rand_Next(void);
void sceVu0Normalize(Vec *, Vec *);
void *Script_GetArgPtr(void *, s32);
u8 Save_GetByte2E(void);
void sceVu0AddVector(Vec *, Vec *, void *);
u64 Player_GetFlag521b5(void);
void sceVu0ScaleVector(f32, Vec *, Vec *);
s32 Enemy_Get81(s8 *);
void Enemy_GetCollider(s8 *, u8, QP *, QP *);
void Enemy_Kill(void *arg0, u8 arg1);
u64 Enemy_Get5B6b4(void *);
s32 Player_GetBody(void);
s8 Player_HoldItem(s16, u8, Vec *, Vec *);
s32 Player_PlaceItem(s16, Vec *, Vec *, s32);
u16 Enemy_GetMaxHp(Actor *);
u16 Enemy_GetCurrentParamIdx(s8 *);
void *PlayerData_Get(void);
s32 Snd_PlaySeAt(s32 a, s32 b, f32 *v);
void *MapObj_FindById(u16, u16);
u8 Msg_ShowWrap(void *, s32);

void *Enemy_Ptr700(void *arg0) {
    return (u8 *)arg0 + 0x700;
}

Vec *Enemy_Ptr6F0(void *arg0) {
    return (u8 *)arg0 + 0x6F0;
}

Vec *Enemy_Ptr6E0(Actor *arg0) {
    return (u8 *)arg0 + 0x6E0;
}

f32 Enemy_GetAngleToPlayer(Actor *a0_in) {
    s8 *a0 = (s8 *)a0_in;
    Vec v;
    f32 y;
    f32 d;
    f32 a;

    y = Player_GetRotationPtr()->y;
    Player_CopyPosition(&v);
    sceVu0SubVector(&v, *(Vec **)(*(s8 **)(a0 + 0x518) + 0x198), &v);
    a = PI + atan2f(v.x, v.z);
    a = WRAP(a);
    y = WRAP(y);
    y = a - y;
    if (y > PI) {
        y -= TWO_PI;
    }
    if (y < -PI) {
        y += TWO_PI;
    }
    y /= PI;
    return y;
}

f32 Enemy_GetYawToPlayer(Actor *a) {
    f32 r;
    f32 d;
    Vec v;

    r = *(f32 *)(*(s8 **)&(s8 *)a->body->ctl.body + 0x24);
    Player_CopyPosition(&v);
    sceVu0SubVector(&v, &v, a->body->ctl.body);
    d = PI + atan2f(v.x, v.z);
    d = WRAP(d) - r;
    if (!(d <= PI)) {
        d -= TWO_PI;
    }
    if (d < -PI) {
        d += TWO_PI;
    }
    d /= PI;
    return d;
}

f32 Enemy_GetDistSqToPlayer(Actor *o) {
    f32 v[4];

    Player_CopyPosition(v);
    sceVu0SubVector(v, v, &o->body->ctl.body->pos.x);
    return sqrtf(sceVu0InnerProduct(v, v));
}

void Enemy_CopyVec690(s8 *obj, s8 *v) {
    sceVu0CopyVector(v, (f32 *)(obj + 0x690));
}

void Enemy_CopyVec680(s8 *obj, s8 *v) {
    sceVu0CopyVector(v, (f32 *)(obj + 0x680));
}

void *Enemy_PtrVec670(void *arg0) {
    return (u8 *)arg0 + 0x670;
}

void Enemy_CopyVec670(s8 *obj, s8 *v) {
    sceVu0CopyVector(v, (f32 *)(obj + 0x670));
}

Vec *Enemy_PtrVec660(s8 *arg0) {
    return (u8 *)arg0 + 0x660;
}

void Enemy_CopyVec660(s8 *obj, s8 *v) {
    sceVu0CopyVector(v, (f32 *)(obj + 0x660));
}

void Enemy_GetRightVector(s8 *o_in, Vec *v_in) {
    Actor *o = (Actor *)o_in;
    f32 *v = (f32 *)v_in;
    f32 a = o->body->ctl.body->rot.y;

    a += 1.5707964f;
    v[0] = -sinf(a);
    v[1] = 0.0f;
    v[2] = -cosf(a);
}

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24], gap at: 0x8. */
void Enemy_GetForwardVector(s8 *arg0, Vec *arg1) {
    f32 temp_f20;

    temp_f20 = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x518), void **, 0x198), f32 *, 0x24);
    M2C_FIELD(arg1, f32 *, 0) = (f32)-sinf(temp_f20);
    M2C_FIELD(arg1, s32 *, 4) = 0;
    M2C_FIELD(arg1, f32 *, 8) = (f32)-cosf(temp_f20);
}

s32 Enemy_GetRotationPtr(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x518), s32 *, 0x198) + 0x20;
}

void Enemy_CopyRotation(void *arg0, s32 arg1) {
    sceVu0CopyVector((void *)arg1,
            (void *)(M2C_FIELD(M2C_FIELD(arg0, void **, 0x518), s32 *, 0x198) + 0x20));
}

s32 Enemy_GetPositionPtr(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x518), s32 *, 0x198);
}

void Enemy_CopyPosition(Actor *arg0, Vec *arg1) {
    sceVu0CopyVector(arg1, (void *)(M2C_FIELD(arg0->body, s32 *, 0x198)));
}

static inline u32 cv(f32 x) {
    return (u32)x;
}

/* An actor's script context. */
#define H(a) (*(a)->script)

u8 EnemyScr_Event2026(Actor *a0, s32 a1, u32 a2, f32 f0, f32 f1, f32 f2, f32 f3) {
    s32 id;

    id = Script_SendEvent(H(a0), 0x2026, a0);
    Script_SetArgU8(H(a0), id, 0, a1);
    if (f0 > 1.0f) {
        f0 = 1.0f;
    }
    if (f0 < 0.0f) {
        f0 = 0.0f;
    }
    Script_SetArgU8(H(a0), id, 1, cv(100.0f * f0));
    if (f1 > 1.2f) {
        f1 = 1.2f;
    }
    Script_SetArgU8(H(a0), id, 2, cv(100.0f * f1));
    if (f2 > 1.2f) {
        f2 = 1.2f;
    }
    Script_SetArgU8(H(a0), id, 3, cv(100.0f * f2));
    Script_SetArgU16(H(a0), id, 4, f3);
    Script_SetArgU8(H(a0), id, 5, a2);
    while ((s8)Script_RunEvent(H(a0), id) != 0) {
    }
    return Script_GetResultU8(H(a0), id, 0);
}

void EnemyScr_Event2025(Actor *a0, s8 *a1, u32 a2, u32 a3, u32 a4) {
    s32 id;

    id = Script_SendEvent(H(a0), 0x2025, a0);
    Script_SetArgS8(H(a0), id, 0, a1[0]);
    Script_SetArgS8(H(a0), id, 1, a1[1]);
    Script_SetArgS8(H(a0), id, 2, a1[2]);
    Script_SetArgS8(H(a0), id, 3, a1[3]);
    Script_SetArgS8(H(a0), id, 4, a1[4]);
    Script_SetArgS8(H(a0), id, 5, a1[5]);
    Script_SetArgS8(H(a0), id, 6, a1[6]);
    Script_SetArgU8(H(a0), id, 7, a2);
    Script_SetArgU8(H(a0), id, 8, a3);
    Script_SetArgU8(H(a0), id, 9, a4);
    while ((s8)Script_RunEvent(H(a0), id) != 0) {
    }
    a1[0] = Script_GetResultS8(H(a0), id, 0);
    a1[1] = Script_GetResultS8(H(a0), id, 1);
    a1[2] = Script_GetResultS8(H(a0), id, 2);
    a1[3] = Script_GetResultS8(H(a0), id, 3);
    a1[4] = Script_GetResultS8(H(a0), id, 4);
    a1[5] = Script_GetResultS8(H(a0), id, 5);
    a1[6] = Script_GetResultS8(H(a0), id, 6);
}

static inline u16 mk_EnemyScr_Event2024GetMove(u16 lo, u16 hi) {
    return (u8)lo | ((u8)hi << 8);
}

u16 EnemyScr_Event2024GetMove(Actor *a0, s32 a1, f32 *px, f32 *py, f32 *pz) {
    s32 h4;
    s32 h5;
    u16 r;

    h5 = Script_SendEvent(H(a0), 0x2024, a0);
    h4 = Script_SendEvent(H(a0), 0x2020, a0);
    Script_SetArgU8(H(a0), h4, 0, 0);
    while ((s8)Script_RunEvent(H(a0), h4) != 0) {
    }
    if ((u8)Script_GetResultU8(H(a0), h4, 0) != 0) {
        Script_SetArgU8(H(a0), h5, 0, 1);
        Script_SetArgU8(H(a0), h5, 1, 1);
        Script_SetArgU8(H(a0), h5, 2, a1);
        Script_SetArgF32(H(a0), h5, 3, ((f32 *)Enemy_GetPositionPtr(a0))[0]);
        Script_SetArgF32(H(a0), h5, 4, ((f32 *)Enemy_GetPositionPtr(a0))[2]);
        Script_SetArgF32(H(a0), h5, 5, ((f32 *)Enemy_GetRotationPtr(a0))[1]);
    } else {
        Script_SetArgU8(H(a0), h5, 0, 8);
        Script_SetArgU8(H(a0), h5, 1, 6);
        Script_SetArgU8(H(a0), h5, 2, a1);
        Script_SetArgF32(H(a0), h5, 3, ((f32 *)Enemy_PtrVec660(a0))[0]);
        Script_SetArgF32(H(a0), h5, 4, ((f32 *)Enemy_PtrVec660(a0))[2]);
        Script_SetArgF32(H(a0), h5, 5, ((f32 *)Enemy_PtrVec670(a0))[1]);
    }
    while ((s8)Script_RunEvent(H(a0), h5) != 0) {
    }
    h4 = (u8)Script_GetResultU8(H(a0), h5, 0);
    r = mk_EnemyScr_Event2024GetMove(h4, (u8)Script_GetResultU8(H(a0), h5, 1));
    if (px) {
        *px = Script_GetResultF32(H(a0), h5, 3);
    }
    if (py) {
        *py = Script_GetResultF32(H(a0), h5, 4);
    }
    if (pz) {
        *pz = Script_GetResultF32(H(a0), h5, 5);
    }
    return r;
}

void EnemyScr_Event2023(Actor *a0, u8 *pa, f32 *pb, f32 *pc) {
    s32 h;

    h = Script_SendEvent(H(a0), 0x2023, a0);
    Script_SetArgU8(H(a0), h, 0, 0);
    Script_SetArgF32(H(a0), h, 1, 2.0f);
    Script_SetArgF32(H(a0), h, 2, 0.0f);
    while ((s8)Script_RunEvent(H(a0), h) != 0) {
    }
    if (pa) {
        *pa = Script_GetResultU8(H(a0), h, 0);
    }
    if (pb) {
        *pb = Script_GetResultF32(H(a0), h, 1);
    }
    if (pc) {
        *pc = Script_GetResultF32(H(a0), h, 2);
    }
}

void EnemyScr_Event2022(Actor *o) {
    s32 h = Script_SendEvent((void *)(*o->script), 0x2022, o);

    while ((s8)(s32)(s8)Script_RunEvent((void *)(*o->script), h)) {
    }
}

s32 EnemyScr_Event2021(Actor *o) {
    s32 h = Script_SendEvent((void *)(*o->script), 0x2021, o);

    Script_SetArgU8((void *)(*o->script), h, 0, 0);
    while ((s8)(s32)(s8)Script_RunEvent((void *)(*o->script), h)) {
    }
    return (u8)Script_GetResultU8((void *)(*o->script), h, 0);
}

s32 EnemyScr_Event2020(Actor *o) {
    s32 h = Script_SendEvent((void *)(*o->script), 0x2020, o);

    Script_SetArgU8((void *)(*o->script), h, 0, 0);
    while ((s8)(s32)(s8)Script_RunEvent((void *)(*o->script), h)) {
    }
    return (u8)Script_GetResultU8((void *)(*o->script), h, 0);
}

#define HB(o) (**(void ***)((o) + 0x4A4))

void EnemyScr_BroadcastMotionEvent(u8 a, u8 b, u32 c, u32 d) {
    s32 it;
    s8 *o;
    s32 h;

    it = 0;
    o = ActorList_Next(&it);
    while (o != NULL) {
        if (!Ent_IsNull0(o) && a == Enemy_GetTargetHandle(o) && b == (u8)Enemy_GetMotionId(o)) {
            h = Script_SendEvent(HB(o), 0x2019, o);
            Script_SetArgU8(HB(o), h, 0, c);
            Script_SetArgU8(HB(o), h, 1, d);
            while ((s8)(s32)(s8)Script_RunEvent(HB(o), h)) {
            }
            return;
        }
        o = ActorList_Next(&it);
    }
}

void EnemyScr_BroadcastFrameEvent(u8 a0, u8 a1, u32 a2, u32 a3) {
    s32 it;
    Actor *cur;
    s32 id;

    it = 0;
    cur = ActorList_Next(&it);
    if (cur != NULL) {
        do {
            if (!Ent_IsNull0(cur) && Enemy_GetTargetHandle(cur) == a0 &&
                    (u8)Enemy_GetMotionFrame(cur) == a1) {
                id = Script_SendEvent(H(cur), 0x2019, cur);
                Script_SetArgU8(H(cur), id, 0, a2);
                Script_SetArgU8(H(cur), id, 1, a3);
                while ((s8)Script_RunEvent(H(cur), id) != 0) {
                }
            }
            cur = ActorList_Next(&it);
        } while (cur != NULL);
    }
}

void EnemyScr_Event2018(Actor *o) {
    s32 h = Script_SendEvent((void *)(*o->script), 0x2018, o);

    while ((s8)(s32)(s8)Script_RunEvent((void *)(*o->script), h)) {
    }
}

void EnemyScr_Event2017OnDeath(Actor *o, s32 d) {
    s32 h = Script_SendEvent((void *)(*o->script), 0x2017, o);

    Script_SetArgU8((void *)(*o->script), h, 0, d);
    while ((s8)(s32)(s8)Script_RunEvent((void *)(*o->script), h)) {
    }
}

u32 EnemyScr_Event2016(Actor *o) {
    s32 h = Script_SendEvent((void *)(*o->script), 0x2016, o);

    Script_SetArgU8((void *)(*o->script), h, 0, 0);
    while ((s8)(s32)(s8)Script_RunEvent((void *)(*o->script), h)) {
    }
    return (u8)Script_GetResultU8((void *)(*o->script), h, 0);
}

u8 EnemyScr_BroadcastQuery(u32 a0, u32 a1) {
    s32 it;
    u8 n;
    Actor *cur;
    s32 k;
    s32 id;
    u8 v;

    n = 0;
    it = 0;
    cur = ActorList_Next(&it);
    if (cur != NULL) {
        do {
            if (!Ent_IsNull0(cur)) {
                k = (u8)Enemy_GetTargetHandle(cur);
                v = Ent_GetTypeByte(cur);
                if (v >= 0x25 && v <= 0x28 && !Enemy_IsDead(cur)) {
                    id = Script_SendEvent(H(cur), 0x2015, cur);
                    Script_SetArgU8(H(cur), id, 0, 0);
                    Script_SetArgU8(H(cur), id, 1, k);
                    Script_SetArgU8(H(cur), id, 2, a0);
                    Script_SetArgU8(H(cur), id, 3, a1);
                    while ((s8)Script_RunEvent(H(cur), id) != 0) {
                    }
                    n += (u8)Script_GetResultU8(H(cur), id, 0);
                }
            }
            cur = ActorList_Next(&it);
        } while (cur != NULL);
    }
    return n;
}

u8 EnemyScr_Event2015(Actor *a0, u32 a1, u32 a2, u32 a3) {
    s32 id;

    id = Script_SendEvent(H(a0), 0x2015, a0);
    Script_SetArgU8(H(a0), id, 0, 0);
    Script_SetArgU8(H(a0), id, 1, a1);
    Script_SetArgU8(H(a0), id, 2, a2);
    Script_SetArgU8(H(a0), id, 3, a3);
    while ((s8)Script_RunEvent(H(a0), id) != 0) {
    }
    return Script_GetResultU8(H(a0), id, 0);
}

u8 EnemyScr_Event2014(Actor *o) {
    s32 h = Script_SendEvent((void *)(*o->script), 0x2014, o);

    Script_SetArgU8((void *)(*o->script), h, 0, 0);
    while ((s8)(s32)(s8)Script_RunEvent((void *)(*o->script), h)) {
    }
    return (u8)Script_GetResultU8((void *)(*o->script), h, 0);
}

static inline u16 mk_EnemyScr_Event2013GetMove(u16 lo, u16 hi) {
    return (u8)lo | ((u8)hi << 8);
}

u16 EnemyScr_Event2013GetMove(s8 *a0_in, s32 a1, s32 *px_in, s32 *py_in, s32 *pz_in) {
    Actor *a0 = (Actor *)a0_in;
    f32 *px = (f32 *)px_in;
    f32 *py = (f32 *)py_in;
    f32 *pz = (f32 *)pz_in;
    s32 h4;
    s32 h5;
    u16 r;

    h5 = Script_SendEvent(H(a0), 0x2013, a0);
    h4 = Script_SendEvent(H(a0), 0x2020, a0);
    Script_SetArgU8(H(a0), h4, 0, 0);
    while ((s8)Script_RunEvent(H(a0), h4) != 0) {
    }
    if ((u8)Script_GetResultU8(H(a0), h4, 0) != 0) {
        Script_SetArgU8(H(a0), h5, 0, 1);
        Script_SetArgU8(H(a0), h5, 1, 1);
        Script_SetArgU8(H(a0), h5, 2, a1);
        Script_SetArgF32(H(a0), h5, 3, ((f32 *)Enemy_GetPositionPtr(a0))[0]);
        Script_SetArgF32(H(a0), h5, 4, ((f32 *)Enemy_GetPositionPtr(a0))[2]);
        Script_SetArgF32(H(a0), h5, 5, ((f32 *)Enemy_GetRotationPtr(a0))[1]);
    } else {
        Script_SetArgU8(H(a0), h5, 0, 8);
        Script_SetArgU8(H(a0), h5, 1, 6);
        Script_SetArgU8(H(a0), h5, 2, a1);
        Script_SetArgF32(H(a0), h5, 3, ((f32 *)Enemy_PtrVec660(a0))[0]);
        Script_SetArgF32(H(a0), h5, 4, ((f32 *)Enemy_PtrVec660(a0))[2]);
        Script_SetArgF32(H(a0), h5, 5, ((f32 *)Enemy_PtrVec670(a0))[1]);
    }
    while ((s8)Script_RunEvent(H(a0), h5) != 0) {
    }
    h4 = (u8)Script_GetResultU8(H(a0), h5, 0);
    r = mk_EnemyScr_Event2013GetMove(h4, (u8)Script_GetResultU8(H(a0), h5, 1));
    if (px) {
        *px = Script_GetResultF32(H(a0), h5, 3);
    }
    if (py) {
        *py = Script_GetResultF32(H(a0), h5, 4);
    }
    if (pz) {
        *pz = Script_GetResultF32(H(a0), h5, 5);
    }
    return r;
}

void EnemyScr_Event2012(Actor *a0, f32 f) {
    s32 id;

    id = Script_SendEvent(H(a0), 0x2012, a0);
    Script_SetArgF32(H(a0), id, 0, f);
    while ((s8)Script_RunEvent(H(a0), id) != 0) {
    }
}

void EnemyScr_Event2011GetWeights(Actor *a0, f32 *p0, f32 *p1, f32 *p2, f32 *p3, f32 *p4) {
    s32 h;
    u32 v0, v1, v2, v3, v4;

    h = Script_SendEvent(H(a0), 0x2011, a0);
    Script_SetArgU8(H(a0), h, 0, 100);
    Script_SetArgU8(H(a0), h, 1, 100);
    Script_SetArgU8(H(a0), h, 2, 100);
    Script_SetArgU8(H(a0), h, 3, 100);
    Script_SetArgU8(H(a0), h, 4, 100);
    while ((s8)Script_RunEvent(H(a0), h) != 0) {
    }
    v0 = (u8)Script_GetResultU8(H(a0), h, 0);
    v1 = (u8)Script_GetResultU8(H(a0), h, 1);
    v2 = (u8)Script_GetResultU8(H(a0), h, 2);
    v3 = (u8)Script_GetResultU8(H(a0), h, 3);
    v4 = (u8)Script_GetResultU8(H(a0), h, 4);
    if (p0) {
        *p0 = v0 / 100.0f;
    }
    if (p1) {
        *p1 = v1 / 100.0f;
    }
    if (p2) {
        *p2 = v2 / 100.0f;
    }
    if (p3) {
        *p3 = v3 / 100.0f;
    }
    if (p4) {
        *p4 = v4 / 100.0f;
    }
    if (((u8)Enemy_Get5B5mF(a0) & 2) && p0) {
        *p0 /= 2.0f;
    }
}

void EnemyScr_Event2010(Actor *o) {
    s32 h = Script_SendEvent((void *)(*o->script), 0x2010, o);

    while ((s8)(s32)(s8)Script_RunEvent((void *)(*o->script), h)) {
    }
}

void EnemyScr_Event200F(Actor *a, s32 a1, f32 x, f32 y, f32 z, f32 w) {
    s32 h;
    u16 p;
    s32 q;

    h = Script_SendEvent((void *)(*a->script), 0x200F, a);
    p = (x < 30000.0f) ? (u16)(u32)x : 30000;
    q = (z < 30000.0f) ? (u16)(u32)z : 30000;
    Script_SetArgU8((void *)(*a->script), h, 0, a1);
    Script_SetArgU16((void *)*a->script, h, 1, p);
    Script_SetArgF32((void *)(*a->script), h, 2, y);
    Script_SetArgF32((void *)(*a->script), h, 3, w);
    Script_SetArgU16((void *)*a->script, h, 4, q);
    while ((s8)(s32)(s8)Script_RunEvent((void *)(*a->script), h)) {
    }
}

void EnemyScr_Event200E(Actor *o, s32 d) {
    s32 h = Script_SendEvent((void *)(*o->script), 0x200E, o);

    Script_SetArgU8((void *)(*o->script), h, 0, d);
    while ((s8)(s32)(s8)Script_RunEvent((void *)(*o->script), h)) {
    }
}

void EnemyScr_Event200DGetStats(Actor *a0, f32 *p0, f32 *p1, f32 *p2, f32 *p3) {
    s32 id;
    u32 a, b, c, d;

    id = Script_SendEvent(H(a0), 0x200D, a0);
    Script_SetArgU8(H(a0), id, 0, 100);
    Script_SetArgU8(H(a0), id, 1, 100);
    Script_SetArgU8(H(a0), id, 2, 100);
    Script_SetArgU8(H(a0), id, 3, 100);
    while ((s8)Script_RunEvent(H(a0), id) != 0) {
    }
    a = (u8)Script_GetResultU8(H(a0), id, 0);
    b = (u8)Script_GetResultU8(H(a0), id, 1);
    c = (u8)Script_GetResultU8(H(a0), id, 2);
    d = (u8)Script_GetResultU8(H(a0), id, 3);
    if (p0) {
        *p0 = u2f(a) / 100.0f;
    }
    if (p1) {
        *p1 = u2f(b) / 100.0f;
    }
    if (p2) {
        *p2 = u2f(c) / 100.0f;
    }
    if (p3) {
        *p3 = u2f(d) / 100.0f;
    }
}

void EnemyScr_Event200COnHit(Actor *a0, s32 a1, s32 a2) {
    s32 id;

    id = Script_SendEvent(H(a0), 0x200C, a0);
    Script_SetArgU8(H(a0), id, 0, a1);
    Script_SetArgU8(H(a0), id, 1, a2);
    while ((s8)Script_RunEvent(H(a0), id) != 0) {
    }
    Enemy_Set5D8(a0, Enemy_GetParam298(a0));
    Enemy_IncCounter6B8(a0);
}

void EnemyScr_Event200B(Actor *o, s32 d) {
    s32 h = Script_SendEvent((void *)(*o->script), 0x200B, o);

    Script_SetArgU8((void *)(*o->script), h, 0, d);
    while ((s8)(s32)(s8)Script_RunEvent((void *)(*o->script), h)) {
    }
    Enemy_IncCounter6B9(o);
}

u8 EnemyScr_Event2009Move(Actor *a0, s32 a1) {
    s32 id;

    id = Script_SendEvent(H(a0), 0x2009, a0);
    Script_SetArgU8(H(a0), id, 0, 0);
    Script_SetArgS16(H(a0), id, 1, a1);
    while ((s8)Script_RunEvent(H(a0), id) != 0) {
    }
    return Script_GetResultU8(H(a0), id, 0);
}

u8 EnemyScr_Event2005Turn(Actor *a0, s32 a1) {
    s32 id;

    id = Script_SendEvent(H(a0), 0x2005, a0);
    Script_SetArgU8(H(a0), id, 0, 0);
    Script_SetArgS16(H(a0), id, 1, a1);
    while ((s8)Script_RunEvent(H(a0), id) != 0) {
    }
    return Script_GetResultU8(H(a0), id, 0);
}

u8 EnemyScr_Event2004Attack(Actor *a0, u8 a1, s32 a2) {
    s32 id;

    id = Script_SendEvent(H(a0), 0x2004, a0);
    Script_SetArgU8(H(a0), id, 0, 0);
    Script_SetArgS16(H(a0), id, 1, a2);
    Script_SetArgU8(H(a0), id, 2, (u8)a2);
    while ((s8)Script_RunEvent(H(a0), id) != 0) {
    }
    return Script_GetResultU8(H(a0), id, 0);
}

u8 EnemyScr_Event2003React(Actor *a0, s32 a1) {
    s32 id;

    id = Script_SendEvent(H(a0), 0x2003, a0);
    Script_SetArgU8(H(a0), id, 0, 0);
    Script_SetArgS16(H(a0), id, 1, a1);
    while ((s8)Script_RunEvent(H(a0), id) != 0) {
    }
    return Script_GetResultU8(H(a0), id, 0);
}

u32 EnemyScr_Event2002(Actor *o) {
    s32 h = Script_SendEvent((void *)(*o->script), 0x2002, o);

    Script_SetArgU8((void *)(*o->script), h, 0, 0);
    while ((s8)(s32)(s8)Script_RunEvent((void *)(*o->script), h)) {
    }
    return (u8)Script_GetResultU8((void *)(*o->script), h, 0);
}

u8 EnemyScr_Event2001(Actor *o, s32 d) {
    s32 h = Script_SendEvent((void *)(*o->script), 0x2001, o);

    Script_SetArgU8((void *)(*o->script), h, 0, d);
    while ((s8)(s32)(s8)Script_RunEvent((void *)(*o->script), h)) {
    }
    return (u8)Script_GetResultU8((void *)(*o->script), h, 0);
}

void EnemyScr_EventInit(Actor *o) {
    s32 h = Script_SendEvent((void *)(*o->script), 0x7FFF, o);

    while ((s8)(s32)(s8)Script_RunEvent((void *)(*o->script), h)) {
    }
}

void EnemyScr_GetScriptPath(u8 arg0, u8 *arg1) {
    s32 temp_16;

    sprintf(arg1, "scr/chrtest_.bin");
    temp_16 = arg0 & 0xFF;
    if (temp_16 == 0x15) {
        sprintf(arg1, "scr/chr0021_.bin");
    }
    if (temp_16 == 0x16) {
        sprintf(arg1, "scr/chr0022_.bin");
    }
    if (temp_16 == 0x17) {
        sprintf(arg1, "scr/chr0023_.bin");
    }
    if (temp_16 == 0x18) {
        sprintf(arg1, "scr/chr0024_.bin");
    }
    if (temp_16 == 0x19) {
        sprintf(arg1, "scr/chr0025_.bin");
    }
    if (temp_16 == 0x1A) {
        sprintf(arg1, "scr/chr0026_.bin");
    }
    if (temp_16 == 0x1B) {
        sprintf(arg1, "scr/chr0027_.bin");
    }
    if (temp_16 == 0x1C) {
        sprintf(arg1, "scr/chr0028_.bin");
    }
    if (temp_16 == 0x1D) {
        sprintf(arg1, "scr/chr0029_.bin");
    }
    if (temp_16 == 0x1E) {
        sprintf(arg1, "scr/chr0030_.bin");
    }
    if (temp_16 == 0x1F) {
        sprintf(arg1, "scr/chr0031_.bin");
    }
    if (temp_16 == 0x20) {
        sprintf(arg1, "scr/chr0032_.bin");
    }
    if (temp_16 == 0x21) {
        sprintf(arg1, "scr/chr0033_.bin");
    }
    if (temp_16 == 0x22) {
        sprintf(arg1, "scr/chr0034_.bin");
    }
    if (temp_16 == 0x23) {
        sprintf(arg1, "scr/chr0035_.bin");
    }
    if (temp_16 == 0x24) {
        sprintf(arg1, "scr/chr0036_.bin");
    }
    if (temp_16 == 0x25) {
        sprintf(arg1, "scr/chr0037_.bin");
    }
    if (temp_16 == 0x26) {
        sprintf(arg1, "scr/chr0038_.bin");
    }
    if (temp_16 == 0x27) {
        sprintf(arg1, "scr/chr0039_.bin");
    }
    if (temp_16 == 0x28) {
        sprintf(arg1, "scr/chr0040_.bin");
    }
    if (temp_16 == 0x29) {
        sprintf(arg1, "scr/chr0041_.bin");
    }
    if (temp_16 == 0x2A) {
        sprintf(arg1, "scr/chr0042_.bin");
    }
    if (temp_16 == 0x2B) {
        sprintf(arg1, "scr/chr0043_.bin");
    }
    if (temp_16 == 0x2C) {
        sprintf(arg1, "scr/chr0044_.bin");
    }
    if (temp_16 == 0x2D) {
        sprintf(arg1, "scr/chr0045_.bin");
    }
    if (temp_16 == 0x2E) {
        sprintf(arg1, "scr/chr0046_.bin");
    }
    if (temp_16 == 0x2F) {
        sprintf(arg1, "scr/chr0047_.bin");
    }
    if (temp_16 == 0x30) {
        sprintf(arg1, "scr/chr0048_.bin");
    }
    if (temp_16 == 0x31) {
        sprintf(arg1, "scr/chr0049_.bin");
    }
    if (temp_16 == 0x32) {
        sprintf(arg1, "scr/chr0050_.bin");
    }
    if (temp_16 == 0x33) {
        sprintf(arg1, "scr/chr0051_.bin");
    }
    if (temp_16 == 0x34) {
        sprintf(arg1, "scr/chr0052_.bin");
    }
    if (temp_16 == 0x35) {
        sprintf(arg1, "scr/chr0053_.bin");
    }
    if (temp_16 == 0x36) {
        sprintf(arg1, "scr/chr0054_.bin");
    }
    if (temp_16 == 0x37) {
        sprintf(arg1, "scr/chr0055_.bin");
    }
    if (temp_16 == 0x38) {
        sprintf(arg1, "scr/chr0056_.bin");
    }
    if (temp_16 == 0x39) {
        sprintf(arg1, "scr/chr0057_.bin");
    }
    if (temp_16 == 0x3A) {
        sprintf(arg1, "scr/chr0058_.bin");
    }
    if (temp_16 == 0x3B) {
        sprintf(arg1, "scr/chr0059_.bin");
    }
    if (temp_16 == 0x3C) {
        sprintf(arg1, "scr/chr0060_.bin");
    }
    if (temp_16 == 0x3D) {
        sprintf(arg1, "scr/chr0061_.bin");
    }
    if (temp_16 == 0x3E) {
        sprintf(arg1, "scr/chr0062_.bin");
    }
    if (temp_16 == 0x3F) {
        sprintf(arg1, "scr/chr0063_.bin");
    }
    if (temp_16 == 0x40) {
        sprintf(arg1, "scr/chr0064_.bin");
    }
    if (temp_16 == 0x41) {
        sprintf(arg1, "scr/chr0065_.bin");
    }
    if (temp_16 == 0x42) {
        sprintf(arg1, "scr/chr0066_.bin");
    }
    if (temp_16 == 0x43) {
        sprintf(arg1, "scr/chr0067_.bin");
    }
    if (temp_16 == 0x44) {
        sprintf(arg1, "scr/chr0068_.bin");
    }
    if (temp_16 == 0x45) {
        sprintf(arg1, "scr/chr0069_.bin");
    }
    if (temp_16 == 0x46) {
        sprintf(arg1, "scr/chr0070_.bin");
    }
    if (temp_16 == 0x47) {
        sprintf(arg1, "scr/chr0071_.bin");
    }
    if (temp_16 == 0x48) {
        sprintf(arg1, "scr/chr0072_.bin");
    }
    if (temp_16 == 0x49) {
        sprintf(arg1, "scr/chr0073_.bin");
    }
    if (temp_16 == 0x51) {
        sprintf(arg1, "scr/chr0081_.bin");
    }
    if (temp_16 == 0x52) {
        sprintf(arg1, "scr/chr0082_.bin");
    }
    if (temp_16 == 0x53) {
        sprintf(arg1, "scr/chr0083_.bin");
    }
    if (temp_16 == 0x5B) {
        sprintf(arg1, "scr/chr0091_.bin");
    }
    if (temp_16 == 0x5C) {
        sprintf(arg1, "scr/chr0092_.bin");
    }
    if (temp_16 == 0x5E) {
        sprintf(arg1, "scr/chr0094_.bin");
    }
    if (temp_16 == 0x5F) {
        sprintf(arg1, "scr/chr0095_.bin");
    }
    if (temp_16 == 0x62) {
        sprintf(arg1, "scr/chr0098_.bin");
    }
    if (temp_16 == 0x65) {
        sprintf(arg1, "scr/chr0101_.bin");
    }
    if (temp_16 == 0x66) {
        sprintf(arg1, "scr/chr0102_.bin");
    }
    if (temp_16 == 0x67) {
        sprintf(arg1, "scr/chr0103_.bin");
    }
    if (temp_16 == 0x68) {
        sprintf(arg1, "scr/chr0104_.bin");
    }
    if (temp_16 == 0x69) {
        sprintf(arg1, "scr/chr0105_.bin");
    }
    if (temp_16 == 0x6B) {
        sprintf(arg1, "scr/chr0107_.bin");
    }
    if (temp_16 == 0x6C) {
        sprintf(arg1, "scr/chr0108_.bin");
    }
    if (temp_16 == 0x6D) {
        sprintf(arg1, "scr/chr0109_.bin");
    }
    if (temp_16 == 0x6E) {
        sprintf(arg1, "scr/chr0110_.bin");
    }
    if (temp_16 == 0x76) {
        sprintf(arg1, "scr/chr0118_.bin");
    }
    if (temp_16 == 0x77) {
        sprintf(arg1, "scr/chr0119_.bin");
    }
    if (temp_16 == 0x78) {
        sprintf(arg1, "scr/chr0120_.bin");
    }
    if (temp_16 == 0x7A) {
        sprintf(arg1, "scr/chr0122_.bin");
    }
    if (temp_16 == 0x7B) {
        sprintf(arg1, "scr/chr0123_.bin");
    }
    if (temp_16 == 0x7C) {
        sprintf(arg1, "scr/chr0124_.bin");
    }
    if (temp_16 == 0x7D) {
        sprintf(arg1, "scr/chr0125_.bin");
    }
    if (temp_16 == 0x7E) {
        sprintf(arg1, "scr/chr0126_.bin");
    }
    if (temp_16 == 0x7F) {
        sprintf(arg1, "scr/chr0127_.bin");
    }
    if (temp_16 == 0xBE) {
        sprintf(arg1, "scr/chr0200_.bin");
    }
    if (temp_16 == 0xBF) {
        sprintf(arg1, "scr/chr0200_.bin");
    }
    if (temp_16 == 0xC0) {
        sprintf(arg1, "scr/chr0200_.bin");
    }
    if (temp_16 == 0xC1) {
        sprintf(arg1, "scr/chr0200_.bin");
    }
    if (arg1 != NULL) {
        M2C_FIELD(arg1, s8 *, 0xB) = 0x42;
    }
}

u8 Enemy_PickWaypointToward(s8 *a, s8 *b, s8 *c) {
    f32 v[4];

    sceVu0SubVector(v, c, b);
    Enemy_PickRandomWaypoint(a, (Vec *)c);
}

u8 Enemy_PickRandomWaypoint(T *arg0, Vec *pos) {
    u8 buf[16];
    u8 r;
    u8 n;
    u8 i;
    u8 j;
    u8 c;

    r = Enemy_FindNearestWaypoint((Obj *)arg0, pos);
    if (r != 0xFF) {
        buf[0] = r;
        i = 0;
        n = 1;
        for (; i < 0xFF; i++) {
            c = arg0->tbl[r][i];
            if (c != 0xFF) {
                for (j = 0; j < n; j++) {
                    if (buf[j] == c) {
                        break;
                    }
                }
                if (j == n) {
                    buf[n++] = c;
                }
            }
        }
        r = buf[(u8)((u32)Rand_Next() % n)];
    }
    return r;
}

s32 Enemy_PickWaypointDir(s8 *a, s8 *b, Vec *c, u8 d, u8 e) {
    f32 v[4];

    sceVu0SubVector(v, c, b);
    Enemy_FindWaypointDir(a, (Vec *)v, d, e);
}

static inline Vec *get_Enemy_FindWaypointDir(Obj *o, u8 i) {
    Vec *p = &o->tbl[i];

    if (o->tbl[i].w <= 0.0f) {
        p = 0;
    }
    return p;
}

static inline u8 inner(Obj *o, Vec *pos, u8 a, u8 b) {
    Vec d;
    Vec e;
    Vec f;
    f32 len;
    f32 w;
    u8 r;
    Vec *p;

    if (a == b) {
        return 1;
    }
    if (a != 0xFF && b != 0xFF) {
        sceVu0SubVector(&d, get_Enemy_FindWaypointDir(o, b), get_Enemy_FindWaypointDir(o, a));
        sceVu0SubVector(&e, pos, get_Enemy_FindWaypointDir(o, a));
        len = sqrtf(sceVu0InnerProduct(&d, &d));
        sceVu0Normalize(&d, &d);
        {
            f32 t = sceVu0InnerProduct(&d, &e);

            if (!(t < 0.0f) && t <= len) {
                return 1;
            }
        }
        r = 0;
        if (a != 0xFF) {
            p = get_Enemy_FindWaypointDir(o, a);
            w = p->w;
            sceVu0SubVector(&f, p, pos);
            if (sqrtf(sceVu0InnerProduct(&f, &f)) - w < 0.0f) {
                r = 1;
            }
        }
        return r;
    }
    return 1;
}

u8 Enemy_FindWaypointDir(Obj *o, Vec *pos, u8 a, u8 b) {
    return inner(o, pos, a, b);
}

u8 Enemy_IsWaypointReachable(Big *b, Vec *p1, Vec *p2, u8 idx) {
    Vec a;
    Vec d;
    Vec *s;
    f32 r;
    u8 hit;

    sceVu0SubVector(&a, p2, p1);
    hit = 0;
    if (idx != 0xFF) {
        s = &b->s[idx];
        if (b->s[idx].w <= 0.0f) {
            s = NULL;
        }
        r = s->w;
        sceVu0SubVector(&d, s, &a);
        if (sqrtf(sceVu0InnerProduct(&d, &d)) - r < 0.0f) {
            hit = 1;
        }
    }
    return hit;
}

u8 Enemy_PickNearestWaypointToward(s8 *a, s8 *b, Vec *c) {
    f32 v[4];

    sceVu0SubVector(v, c, b);
    Enemy_FindNearestWaypoint(a, v);
}

static inline Vec *get_Enemy_FindNearestWaypoint(Obj *o, u8 i) {
    Vec *p = &o->tbl[i];

    if (o->tbl[i].w <= 0.0f) {
        p = 0;
    }
    return p;
}

static inline s32 ok(Obj *o, u8 i) {
    return o->tbl[i].w > 0.001f;
}

static inline u8 next(Obj *o, u8 *it) {
    u8 r = 0xFF;
    u8 i = *it;

    while (i < 0xFF) {
        if (ok(o, i)) {
            r = i++;
            break;
        }
        i++;
    }
    *it = i;
    return r;
}

u8 Enemy_FindNearestWaypoint(Obj *o, Vec *pos) {
    Vec d;
    u8 best;
    u8 it;
    u8 i;
    f32 bd;
    f32 w;
    f32 dist;
    Vec *p;

    best = 0xFF;
    bd = -100000.0f;
    it = 0;
    i = next(o, &it);
    while (i != 0xFF) {
        p = get_Enemy_FindNearestWaypoint(o, i);
        w = p->w;
        sceVu0SubVector(&d, p, pos);
        dist = sqrtf(sceVu0InnerProduct(&d, &d)) - w;
        if (best == 0xFF || dist < bd) {
            best = i;
            bd = dist;
        }
        i = next(o, &it);
    }
    return best;
}

u8 Waypoint_GetLink(s8 *arg0_in, u8 arg1_in, u8 arg2_in) {
    s32 arg0 = (s32)arg0_in;
    s32 arg1 = (s32)arg1_in;
    s32 arg2 = (s32)arg2_in;
    s32 temp_2;
    s32 temp_3;

    temp_2 = arg1 & 0xFF;
    temp_3 = arg2 & 0xFF;
    if (temp_2 == temp_3) {
        return 0xFFU;
    }
    return M2C_FIELD((temp_3 + ((temp_2 << 8) + arg0)), u8 *, 0x10);
}

s32 Waypoint_Get(s8 *arg0_in, u8 arg1_in) {
    s32 arg0 = (s32)arg0_in;
    s32 arg1 = (s32)arg1_in;
    s32 var_v0;
    s8 *temp_v1;

    temp_v1 = (signed char *)(arg0 + ((arg1 & 0xFF) * 0x10));
    var_v0 = (int)(temp_v1 + 0x10010);
    if (M2C_FIELD(temp_v1, f32 *, 0x1001C) <= 0.0f) {
        var_v0 = 0;
    }
    return var_v0;
}

void EnemyCmd_Nop(void) {}

void EnemyCmd_Set5B5b7(void) {
    Enemy_Set5B5b7(enemy_script_sbss_00201FA8->owner, 1);
}

void EnemyCmd_GetFlag(ScriptCmd *o) {
    u16 v = o->args[0].v.us;
    s8 *q = Script_GetArgPtr(o, 1);

    *q = Save_TestItemBit(v);
}

void EnemyCmd_GetGlobal(ScriptCmd *a) {
    s8 *p = Script_GetArgPtr((void *)a, 0);

    *p = Save_GetByte2E();
}

void EnemyCmd_Set5B4b6(ScriptCmd *arg0) {
    Enemy_Set5B4b6(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc);
}

void EnemyCmd_Set5B4b5(ScriptCmd *arg0) {
    Enemy_Set5B4b5(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc);
}

void EnemyCmd_Set5B8(ScriptCmd *arg0) {
    Enemy_Set5B8(enemy_script_sbss_00201FA8->owneri, arg0->args[0].v.f);
}

void EnemyCmd_Set60B(ScriptCmd *arg0) {
    Enemy_Set60B(enemy_script_sbss_00201FA8->owneri, arg0->args[0].v.uc);
}

void EnemyCmd_GetRelativePos(ScriptCmd *arg0) {
    Word1a d;
    Vec t;
    s8 *o;
    s8 *g;
    u8 type;

    g = enemy_script_sbss_00201FA8;
    o = *(s8 **)(g + 0x154);
    type = arg0->args[0].v.uc;
    d.x = arg0->args[1].v.f;
    d.y = arg0->args[2].v.f;
    d.z = arg0->args[3].v.f;
    d.w = 0;
    switch (type) {
    case 0:
        sceVu0CopyVector(Enemy_Ptr700(o), Enemy_Ptr6E0(o));
        break;
    case 1:
        sceVu0AddVector(Enemy_Ptr700(o), Enemy_PtrVec660(o), &d);
        break;
    case 2: {
        Vec v = { 0 };

        Enemy_GetForwardVector(o, &t);
        v.x += t.x * d.x;
        v.z += t.z * d.x;
        v.y += d.y;
        Enemy_GetRightVector(o, &t);
        v.x += t.x * d.z;
        v.z += t.z * d.z;
        sceVu0AddVector(Enemy_Ptr700(o), (Vec *)Enemy_GetPositionPtr(o), &v);
        break;
    }
    }
}

void EnemyCmd_Get608(ScriptCmd *a) {
    void *p = enemy_script_sbss_00201FA8->owner;
    s8 *q = Script_GetArgPtr((void *)a, 0);

    *q = Enemy_Get608(p);
}

void EnemyCmd_GetPlayerValue(ScriptCmd *a) {
    s8 *p = Script_GetArgPtr((void *)a, 0);

    *p = Player_GetFlag521b5();
}

void EnemyCmd_SelectMotion(ScriptCmd *arg0) {
    Enemy_SelectMotion(
            enemy_script_sbss_00201FA8->owner, (s32)arg0->args[0].v.uc, (s64)arg0->args[1].v.s, 2);
}

void EnemyCmd_Set5A1b5(ScriptCmd *arg0) {
    Enemy_Set5A1b5(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc);
}

void EnemyCmd_Set5B4b4(ScriptCmd *arg0) {
    Enemy_Set5B4b4(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc);
}

void EnemyCmd_StartTimer(ScriptCmd *o) {
    f32 f = o->args[0].v.f;
    void *p = enemy_script_sbss_00201FA8->owner;

    Enemy_Set5B4b3(p, 1);
    Enemy_Set5C8(p, f);
    Enemy_Set5C0(p, 0.0f);
}

void EnemyCmd_GetMotionFrame(ScriptCmd *a) {
    void *p = enemy_script_sbss_00201FA8->owner;
    s8 *q = Script_GetArgPtr((void *)a, 0);

    *q = Enemy_GetMotionFrame(p);
}

void EnemyCmd_ResolveHit(ScriptCmd *o) {
    s32 h = enemy_script_sbss_00201FA8->owneri;
    u8 m = o->args[0].v.uc;
    void *p = Script_GetArgPtr(o, 1);
    void *q = Script_GetArgPtr(o, 2);
    void *r = Script_GetArgPtr(o, 3);

    Combat_ResolveHit(h, m, p, q, r, Script_GetArgPtr(o, 4));
}

void EnemyCmd_SetPartValue(ScriptCmd *arg0) {
    Enemy_SetPartValue(enemy_script_sbss_00201FA8->owneri, (s32)arg0->args[0].v.uc,
            (arg0->args[1].v.uc |
                    ((arg0->args[2].v.uc * 8) |
                            ((arg0->args[3].v.uc << 6) |
                                    ((arg0->args[5].v.uc << 0xA) | (arg0->args[4].v.uc << 9))))) &
                    0xFFFF);
}

void EnemyCmd_GetVec660(ScriptCmd *o) {
    void *q = enemy_script_sbss_00201FA8->owner;
    f32 *x = Script_GetArgPtr(o, 0);
    f32 *y = Script_GetArgPtr(o, 1);
    f32 *z = Script_GetArgPtr(o, 2);
    f32 v[4];

    Enemy_CopyVec660(q, v);
    *x = v[0];
    *y = v[1];
    *z = v[2];
}

void EnemyCmd_UpdatePartStat(ScriptCmd *arg0) {
    Enemy_UpdatePartStat(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc);
}

void EnemyCmd_LoadPart(ScriptCmd *arg0) {
    Enemy_LoadPartWrap(enemy_script_sbss_00201FA8->owneri, arg0->args[0].v.uc);
}

void EnemyCmd_InitPart(ScriptCmd *arg0) {
    Enemy_InitPart(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc);
}

void EnemyCmd_FindTargetInCone(s8 *a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, f32 ang) {
    u8 k;
    s8 *cur;
    s32 it;
    Vec m;
    Vec p;
    Rec40b r;
    Rec20D b;
    QP q1;
    QP q2;
    f32 t;
    u8 n;
    u8 i;
    f32 fz;
    f32 fx;

    k = Enemy_GetTargetHandle(a0);
    it = 0;
    cur = ActorList_Next(&it);
    if (cur != NULL) {
        do {
            if (Ent_IsNull0(cur) == 0 && Enemy_GetTargetHandle(cur) == k &&
                    (u8)Enemy_GetMotionId(cur) == (u8)a2) {
                Enemy_CopyPosition(a0, &p);
                Enemy_GetForwardVector(a0, &m);
                p.x += m.x * t1;
                p.z += m.z * t1;
                p.x -= m.z * a3;
                p.z += m.x * a3;
                p.y -= t0;
                sceVu0CopyVector(&b.s, (Vec *)Enemy_GetPositionPtr(a0));
                b.s.y -= 100.0f;
                b.s.w = 1.0f;
                sceVu0CopyVector(&b.e, &p);
                b.e.w = 1.0f;
                memset(&r, 0, 0x40);
                if (((s32 **)&map_sbss_00201E80)[2] != NULL) {
                    Enemy_RaycastMapC((s8 *)(*((s32 **)&map_sbss_00201E80)[2]), (Word16 *)(&r),
                            (Ray_Enemy_RaycastMapC *)(&b), (s32)(6), 3);
                }
                if (r.hit == 0 && ((s32 **)&map_sbss_00201E80)[3] != NULL) {
                    Enemy_RaycastMapC((s8 *)(*((s32 **)&map_sbss_00201E80)[3]), (Word16 *)(&r),
                            (Ray_Enemy_RaycastMapC *)(&b), (s32)(6), 3);
                }
                if (r.hit != 0) {
                    sceVu0SubVector(&p, &r, &b);
                    sceVu0ScaleVector(0.9f, &p, &p);
                    sceVu0AddVector(&p, &p, &b);
                }
                n = Enemy_Get81(cur);
                for (i = 0; i < n; i++) {
                    q1.p = NULL;
                    q2.p = NULL;
                    Enemy_GetCollider(cur, i, &q1, &q2);
                    if (q1.p != NULL) {
                        q1.p->xC = -100.0f;
                    }
                    if (q2.p != NULL) {
                        q2.p->xC = -100.0f;
                    }
                }
                sceVu0CopyVector((Vec *)Enemy_GetPositionPtr(cur), &p);
                sceVu0CopyVector((Vec *)(*(s8 **)(cur + 0x518) + 0x1C0), &p);
                t = ang + ((Vec *)Enemy_GetRotationPtr(a0))->y;
                ((Vec *)Enemy_GetRotationPtr(cur))->y = WRAP(t);
                return;
            }
            cur = ActorList_Next(&it);
        } while (cur != NULL);
    }
}

void EnemyCmd_GetTargetPos(ScriptCmd *arg0) {
    s32 type;
    s32 b;
    s32 x, y, z;
    s8 *obj;
    s8 *p;
    f32 f;

    type = arg0->args[0].v.uc;
    b = arg0->args[1].v.uc;
    x = arg0->args[2].v.s;
    y = arg0->args[3].v.s;
    z = arg0->args[4].v.s;
    obj = enemy_script_sbss_00201FA8->owner;
    f = arg0->args[5].v.f;
    if (type == 0) {
        EnemyCmd_FindTargetInCone(obj, type, b, x, y, z, f);
    } else if (type == 1) {
        p = (Vec *)Enemy_GetPositionPtr(obj);
        M2C_FIELD(p, f32 *, 0) += x;
        M2C_FIELD(p, f32 *, 4) += y;
        M2C_FIELD(p, f32 *, 8) += z;
        sceVu0CopyVector(M2C_FIELD(obj, s8 **, 0x518) + 0x1C0, p);
    } else if (type == 2) {
        p = Enemy_PtrVec660(obj);
        M2C_FIELD(p, f32 *, 0) += x;
        M2C_FIELD(p, f32 *, 4) += y;
        M2C_FIELD(p, f32 *, 8) += z;
    }
}

void EnemyCmd_BroadcastMotion(ScriptCmd *o) {
    u8 a = o->args[0].v.uc;
    u32 b = o->args[1].v.uc;
    void *p = enemy_script_sbss_00201FA8->owner;
    u8 x = Enemy_GetTargetHandle(p);

    EnemyScr_BroadcastMotionEvent(x, a, (u8)Enemy_GetMotionId(p), b);
}

void EnemyCmd_Kill(ScriptCmd *arg0) {
    Enemy_Kill(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc);
}

void EnemyCmd_SetHiddenFlags(ScriptCmd *o) {
    void *p = enemy_script_sbss_00201FA8->owner;
    u8 a = o->args[0].v.uc;
    u8 b = o->args[1].v.uc;

    if (a) {
        Enemy_Set5B3b6(p, 1);
    }
    if (b) {
        Enemy_Set5B6b1(p, 1);
    }
}

void EnemyCmd_ReturnToTitle(void) {
    Game_RequestTitle();
}

void EnemyCmd_Set5B2b6w2(ScriptCmd *arg0) {
    Enemy_Set5B2b6w2(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc);
}

void EnemyCmd_Set5B2b2(ScriptCmd *arg0) {
    Enemy_Set5B2b2(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc);
}

void EnemyCmd_Set5B2b1(ScriptCmd *arg0) {
    Enemy_Set5B2b1(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc);
}

void EnemyCmd_Set5B0b2(ScriptCmd *arg0) {
    Enemy_Set5B0b2(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc);
}

void EnemyCmd_ClampHpFromFlag(ScriptCmd *o) {
    void *p = enemy_script_sbss_00201FA8->owner;
    u16 a = GameFlag_GetHalf(o->args[0].v.uc, o->args[1].v.uc);
    u16 b = Enemy_GetHp(p);

    if (a < b && a > 0) {
        Enemy_AddHp(p, a - b);
    }
}

void EnemyCmd_StoreHpToFlag(ScriptCmd *o) {
    u8 a = o->args[0].v.uc;
    u8 b = o->args[1].v.uc;

    GameFlag_GetWordWrap(a, b, (s32)Enemy_GetHp(enemy_script_sbss_00201FA8->owner));
}

void EnemyCmd_Set5B1b4(void) {
    Enemy_Set5B1b4IfUnlocked(enemy_script_sbss_00201FA8->owner, 1);
}

void EnemyCmd_FindSpawnPoint(ScriptCmd *m) {
    u8 list[8];
    Buf buf;
    Vec B;
    Vec A_EnemyCmd_Nop;
    f32 f20;
    u8 mask;
    f32 f21;
    u16 id;
    Actor *o;
    u8 *res;
    T_EnemyCmd_FindSpawnPoint *e;
    u16 best;
    u8 n;
    u8 i;
    u8 ok;
    u8 r;
    u8 *p;
    u8 flag;

    f20 = m->args[2].v.f;
    mask = m->args[0].v.uc;
    f21 = m->args[3].v.f;
    id = m->args[1].v.us;
    o = *(Actor **)(((s8 *)enemy_script_sbss_00201FA8) + 0x154);
    res = Script_GetArgPtr(m, 4);
    e = (T_EnemyCmd_FindSpawnPoint *)Enemy_GetParamPtr10(o);
    best = 0xFFFF;
    n = 0;
    *res = 0xFF;
    o->unk_5FC[0] = 0;
    o->unk_5FC[1] = 0;
    o->unk_5FC[2] = 0;
    o->unk_5FC[3] = 0;
    o->unk_5FC[4] = 0;
    o->unk_5FC[5] = 0;
    o->unk_5FC[6] = 0;
    o->unk_604 = id;
    if (mask == 0) {
        return;
    }
    for (i = 0; i < 7; i++) {
        if (mask & (1 << i)) {
            o->unk_5FC[i] |= 1;
            if (!(o->unk_5E0[i] <= f21)) {
                o->unk_5E0[i] -= f21;
            } else {
                o->unk_5E0[i] = 0.0f;
            }
        }
    }
    if (Enemy_Get5B0b7(o) != 0) {
        return;
    }
    if (Enemy_Get5B1b5(o) != 0) {
        return;
    }
    for (i = 0; i < 7; i++) {
        if (mask & 1) {
            ok = 0;
            p = &o->unk_5FC[i];
            *p |= 1;
            if (id < e->x36 && !(id < e->x34)) {
                if (!(f20 <= cosf(PI * (e->x38 / 180.0f)))) {
                    *p |= 2;
                    if (o->unk_5E0[i] == 0.0f) {
                        o->unk_5E0[i] = e->x3B / 10.0f;
                        ok = 1;
                    }
                }
            }
            if (ok) {
                r = (s32)Rand_Range(100);
                if (r <= e->x3A) {
                    if (best > e->x39) {
                        list[0] = i;
                        best = e->x39;
                        n = 1;
                    } else if (best == e->x39) {
                        list[n++] = i;
                    }
                }
            }
        }
        mask >>= 1;
        e++;
    }
    if (n) {
        *res = list[(u8)(s32)Rand_Range(n - 1)];
    } else {
        *res = 0xFF;
    }
    if (*res == 0xFF) {
        return;
    }
    flag = 1;
    if ((u8)Ent_GetTypeByte(o) == 0x69) {
        flag = 0;
    }
    if (!flag) {
        return;
    }
    if (!Enemy_Get5B6b4(o)) {
        return;
    }
    sceVu0CopyVector(&A_EnemyCmd_Nop, (Vec *)Enemy_GetPositionPtr(o));
    A_EnemyCmd_Nop.y -= 100.0f;
    A_EnemyCmd_Nop.w = 1.0f;
    sceVu0CopyVector(&B, (Vec *)Player_GetBody());
    B.w = 1.0f;
    memset(&buf, 0, 0x40);
    if ((&map_sbss_00201E80)[2]) {
        Enemy_RaycastMapB((Obj_Enemy_RaycastMapB *)(*(s32 *)(&map_sbss_00201E80)[2]),
                (Res_Enemy_RaycastMapB *)(&buf), (Rec20B *)(&A_EnemyCmd_Nop), (s32)(6), 7);
    }
    if (buf.x24 == 0 && (&map_sbss_00201E80)[3]) {
        Enemy_RaycastMapB((Obj_Enemy_RaycastMapB *)(*(s32 *)(&map_sbss_00201E80)[3]),
                (Res_Enemy_RaycastMapB *)(&buf), (Rec20B *)(&A_EnemyCmd_Nop), (s32)(6), 7);
    }
    if (buf.x24) {
        *res = 0xFF;
    }
}

void EnemyCmd_Set5B2b4(void) {
    Enemy_Set5B2b4(enemy_script_sbss_00201FA8->owner, 1);
}

void EnemyCmd_GetPosition(ScriptCmd *o) {
    void *q = enemy_script_sbss_00201FA8->owner;
    f32 *x = Script_GetArgPtr(o, 0);
    f32 *y = Script_GetArgPtr(o, 1);
    f32 *z = Script_GetArgPtr(o, 2);
    f32 v[4];

    Enemy_CopyPosition(q, v);
    *x = v[0];
    *y = v[1];
    *z = v[2];
}

void EnemyCmd_SpawnEffect(ScriptCmd *a0) {
    Vec A_EnemyCmd_Nop;
    Vec B;
    Vec C_EnemyCmd_Nop;
    s8 *o = *(s8 **)(((s8 *)enemy_script_sbss_00201FA8) + 0x154);
    u16 id = a0->args[0].v.us;
    s32 k = a0->args[1].v.uc;
    s8 *res = Script_GetArgPtr(a0, 2);
    f32 f1 = a0->args[3].v.f;
    f32 f2 = a0->args[4].v.f;
    f32 f3 = a0->args[5].v.f;
    s8 r = Player_ThrowItem();

    if (r == -1) {
        Enemy_CopyPosition(o, &A_EnemyCmd_Nop);
        Enemy_GetForwardVector(o, &B);
        A_EnemyCmd_Nop.x = A_EnemyCmd_Nop.x + B.x * f1;
        A_EnemyCmd_Nop.z = A_EnemyCmd_Nop.z + B.z * f1;
        A_EnemyCmd_Nop.y = A_EnemyCmd_Nop.y + f2;
        Enemy_GetRightVector(o, &B);
        A_EnemyCmd_Nop.x = A_EnemyCmd_Nop.x + B.x * f3;
        A_EnemyCmd_Nop.z = A_EnemyCmd_Nop.z + B.z * f3;
        Enemy_CopyRotation(o, (s32)&C_EnemyCmd_Nop);
        r = Player_HoldItem(id, k, &A_EnemyCmd_Nop, &C_EnemyCmd_Nop);
    }
    if (r == 0) {
        *res = 0;
    } else {
        *res = 1;
    }
}

void EnemyCmd_StopEffect(u16 *a0) {
    u16 v;
    u8 *p;
    u8 b;

    v = a0[4];
    p = Script_GetArgPtr(a0, 1);
    b = Inventory_GetEntry(v)->x2;
    if (b > 0x80) {
        *p = 0x80;
        return;
    }
    *p = b;
}

void EnemyCmd_SpawnEffectB(ScriptCmd *a0) {
    char *pl = *(char **)(((char *)enemy_script_sbss_00201FA8) + 0x154);
    u16 n = a0->args[0].v.us;
    u8 *out = Script_GetArgPtr(a0, 1);
    f32 f22 = a0->args[2].v.f;
    f32 f21 = a0->args[3].v.f;
    f32 f20 = a0->args[4].v.f;
    s8 r = Player_DropItem();

    if (r == -1) {
        Vec p;
        Vec d;
        Vec q;

        Enemy_CopyPosition(pl, &p);
        Enemy_GetForwardVector(pl, &d);
        p.x += d.x * f22;
        p.z += d.z * f22;
        p.y += f21;
        Enemy_GetRightVector(pl, &d);
        p.x += d.x * f20;
        p.z += d.z * f20;
        Enemy_CopyRotation(pl, (s32)&q);
        r = Player_PlaceItem(n, &p, &q, 0);
    }
    if (r == 0) {
        *out = 0;
    } else {
        *out = 1;
    }
}

void EnemyCmd_ResetState(void) {
    Enemy_SetStateResetTimer(enemy_script_sbss_00201FA8->owner, 1);
}

void EnemyCmd_Set5B3b3(void) {
    Enemy_Set5B3b3(enemy_script_sbss_00201FA8->owner, 1);
}

void EnemyCmd_Set5B2b0(ScriptCmd *arg0) {
    Enemy_Set5B2b0(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc);
}

void EnemyCmd_BroadcastFrame(ScriptCmd *o) {
    u8 a = o->args[0].v.uc;
    u32 b = o->args[1].v.uc;
    void *p = enemy_script_sbss_00201FA8->owner;
    u8 x = Enemy_GetTargetHandle(p);

    EnemyScr_BroadcastFrameEvent(x, a, (u8)Enemy_GetMotionId(p), b);
}

void EnemyCmd_Set5B1b7(ScriptCmd *arg0) {
    Enemy_Set5B1b7(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc);
}

void EnemyCmd_Set5B1b6(ScriptCmd *arg0) {
    Enemy_Set5B1b6(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc);
}

void EnemyCmd_BreakPart(ScriptCmd *arg0) {
    Enemy_BreakPart(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc, 1);
}

void EnemyCmd_Set5B0b0(ScriptCmd *arg0) {
    Enemy_Set5B0b0(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc);
}

void EnemyCmd_HealPercent(ScriptCmd *o) {
    void *p;
    u8 pct;
    u16 hp;

    pct = o->args[0].v.uc;
    p = enemy_script_sbss_00201FA8->owner;
    hp = Enemy_GetMaxHp(p);
    Enemy_AddHp(p, -hp);
    if (pct > 100) {
        pct = 100;
    }
    Enemy_AddHp(p, hp * pct / 100);
}

void EnemyCmd_Set5B1b5(void) {
    Enemy_Set5B1b5(enemy_script_sbss_00201FA8->owner, 1);
}

void EnemyCmd_Set5B1b3(void) {
    Enemy_Set5B1b3IfUnlocked(enemy_script_sbss_00201FA8->owner, 1);
}

void EnemyCmd_Set5B1b2Notify(ScriptCmd *a) {
    void *p = enemy_script_sbss_00201FA8->owner;
    int v = a->args[0].v.uc;

    if (!(unsigned char)Enemy_Get5B1b2(p) && v) {
        Msg_Close();
    }
    Enemy_Set5B1b2(p, v);
}

void EnemyCmd_GetParamIdx(ScriptCmd *a) {
    void *p = enemy_script_sbss_00201FA8->owner;
    s16 *q = Script_GetArgPtr((void *)a, 0);

    *q = Enemy_GetCurrentParamIdx(p);
}

void EnemyCmd_Set5B1b1(ScriptCmd *arg0) {
    Enemy_Set5B1b1(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc);
}

void EnemyCmd_UpdateParamFlags(ScriptCmd *arg0) {
    Enemy_UpdateParamFlags(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc);
}

void EnemyCmd_RegisterKill(void) {
    s16 i = (u8)Ent_GetTypeByte(enemy_script_sbss_00201FA8->owner);

    Bestiary_SetKilled(i);
    Bestiary_IsSeen(i);
    Bestiary_SetSeen(i);
}

void EnemyCmd_RegisterSeen(void) {
    s16 i = (u8)Ent_GetTypeByte(enemy_script_sbss_00201FA8->owner);

    Bestiary_IsKilled(i);
    Bestiary_SetKilled(i);
}

void EnemyCmd_Set5B1b0(ScriptCmd *arg0) {
    Enemy_Set5B1b0(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc);
}

void EnemyCmd_SetGameFlag(ScriptCmd *arg0) {
    GameFlag_SetBit(arg0->args[0].v.uc, arg0->args[1].v.uc);
}

void EnemyCmd_TestGameFlag(ScriptCmd *o) {
    u8 a = o->args[0].v.uc;
    u8 b = o->args[1].v.uc;
    s8 *p = Script_GetArgPtr(o, 2);

    *p = GameFlag_TestBit(a, b);
}

void EnemyCmd_SetDead(ScriptCmd *arg0) {
    Enemy_SetDeadFlag(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc);
}

void EnemyCmd_Set5B0b7(ScriptCmd *arg0) {
    Enemy_Set5B0b7(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc);
}

void EnemyCmd_KillNow(void) {
    Enemy_Kill(enemy_script_sbss_00201FA8->owner, 0xFF);
}

void EnemyCmd_Random(ScriptCmd *a) {
    s8 *p = Script_GetArgPtr(a, 0);

    *p = (s32)Rand_Range(a->args[1].v.uc);
}

void EnemyCmd_GetType(ScriptCmd *a) {
    void *p = enemy_script_sbss_00201FA8->owner;
    s8 *q = Script_GetArgPtr((void *)a, 0);

    *q = Ent_GetTypeByte(p);
}

void EnemyCmd_Set5B0b1(ScriptCmd *arg0) {
    Enemy_Set5B0b1(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc);
}

void EnemyCmd_AddHp(ScriptCmd *arg0) {
    Enemy_AddHp(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc);
}

void EnemyCmd_Get5B0b0(ScriptCmd *a) {
    void *p = enemy_script_sbss_00201FA8->owner;
    s8 *q = Script_GetArgPtr((void *)a, 0);

    *q = Enemy_Get5B0m1(p);
}

void EnemyCmd_AddPartValue(ScriptCmd *arg0) {
    Actor *p;
    u8 a;
    s32 d;
    u8 b;
    u8 c;

    p = enemy_script_sbss_00201FA8->actor;
    a = arg0->args[1].v.uc;
    d = arg0->args[0].v.uc;
    b = arg0->args[2].v.uc;
    c = arg0->args[3].v.uc;
    if (a != 0xFF) {
        p->unk_610 = a;
    }
    if ((b & 0xFF) != 0xFF) {
        p->unk_612 = b;
    }
    if (c & 0xFF) {
        p->unk_613 = c;
    }
    if (d != 0) {
        p->unk_611 = 0;
        p->unk_614 = 0;
    }
}

void EnemyCmd_GetHpPercent(ScriptCmd *a) {
    void *p = enemy_script_sbss_00201FA8->owner;
    s8 *q = Script_GetArgPtr((void *)a, 0);

    *q = Enemy_GetHpPercent(p);
}

void EnemyCmd_SetMode(ScriptCmd *arg0) {
    Enemy_SetMode(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc);
}

void EnemyCmd_SelectMotionB(ScriptCmd *arg0) {
    Enemy_SelectMotion(
            enemy_script_sbss_00201FA8->owner, (s32)arg0->args[0].v.uc, (s64)arg0->args[1].v.s, 1);
}

void EnemyCmd_Set609(ScriptCmd *arg0) {
    M2C_FIELD(enemy_script_sbss_00201FA8->owner, s8 *, 0x609) = (s8)arg0->args[0].v.c;
}

void EnemyCmd_SetMapObjFlag(ScriptCmd *o) {
    u8 m = o->args[0].v.uc;
    s16 *p = PlayerData_Get();
    u8 fl = 0;
    u8 i;

    if (m & 1) {
        fl |= 1;
        p[2] = p[0];
    }
    if (m & 2) {
        fl |= 2;
        p[3] = p[1];
    }
    if (fl) {
        Player_PlayLevelUpSe(0);
    }
    for (i = 0; i < 3; i++) {
        if (fl & (1 << i)) {
            Sfx_Spawn(i + 0x1EA, 0, 1, 0);
        }
    }
}

void EnemyCmd_PlaySe(ScriptCmd *a) {
    S_EnemyCmd_PlaySe *s;
    u16 h;
    u8 b;
    f32 v[4];
    Float2 p;
    s32 k;

    s = enemy_script_sbss_00201FA8;
    k = s->x154;
    h = a->args[0].v.us;
    b = a->args[1].v.uc;
    p = enemy_script_sdata_00201C50;
    sceVu0CopyVector(v, (f32 *)Enemy_Ptr6F0((void *)k));
    SndCh_GetPosition(Snd_PlaySeAt(h, b, v), &p);
}

void EnemyCmd_GetModelPos(ScriptCmd *a0) {
    s32 o;
    f32 *x, *y, *z;
    Vec *s;

    o = *(s32 *)(((s8 *)enemy_script_sbss_00201FA8) + 0x154);
    x = Script_GetArgPtr((void *)a0, 0);
    y = Script_GetArgPtr((void *)a0, 1);
    z = Script_GetArgPtr((void *)a0, 2);
    {
        Vec v = { 0 };

        s = (Vec *)Enemy_GetModelData((Actor *)(o));
        if (s) {
            sceVu0CopyVector(&v, s);
        }
        *x = v.x;
        *y = v.y;
        *z = v.z;
    }
}

void EnemyCmd_SpawnItem(ScriptCmd *a) {
    u32 v = a->args[0].v.u;
    u8 *p = Script_GetArgPtr(a, 1);
    u8 k = a->args[2].v.u;
    void *o = MapObj_FindById(v / 1000, v % 1000);

    if (o) {
        if (k == 0) {
            *p = Msg_ShowWrap(o, 0);
        }
        if (k == 1) {
            *p = Msg_ShowWrap(o, -1);
        }
    } else {
        *p = 3;
    }
}

void EnemyCmd_ShakeCamera(ScriptCmd *o) {
    T_EnemyCmd_ShakeCamera t = { 0 };

    t.v = 256.0f * o->args[0].v.f;
    Camera_SetShake(&t);
}

void EnemyCmd_ResetVectors(ScriptCmd *arg0) {
    Enemy_ResetVectors(enemy_script_sbss_00201FA8->owner, arg0->args[0].v.uc);
}

/* .rodata */
s32 script_op_data_001F1CD0[0x64] = { (s32)EnemyCmd_ResetVectors, (s32)EnemyCmd_Nop,
    (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop, (s32)EnemyCmd_ShakeCamera, (s32)EnemyCmd_SpawnItem,
    (s32)EnemyCmd_GetModelPos, (s32)EnemyCmd_PlaySe, (s32)EnemyCmd_SetMapObjFlag,
    (s32)EnemyCmd_Set609, (s32)EnemyCmd_SelectMotionB, (s32)EnemyCmd_SetMode,
    (s32)EnemyCmd_GetHpPercent, (s32)EnemyCmd_AddPartValue, (s32)EnemyCmd_Get5B0b0,
    (s32)EnemyCmd_AddHp, (s32)EnemyCmd_Set5B0b1, (s32)EnemyCmd_GetType, (s32)EnemyCmd_Random,
    (s32)EnemyCmd_KillNow, (s32)EnemyCmd_Set5B0b7, (s32)EnemyCmd_SetDead,
    (s32)EnemyCmd_TestGameFlag, (s32)EnemyCmd_SetGameFlag, (s32)EnemyCmd_Set5B1b0,
    (s32)EnemyCmd_RegisterSeen, (s32)EnemyCmd_RegisterKill, (s32)EnemyCmd_UpdateParamFlags,
    (s32)EnemyCmd_Set5B1b1, (s32)EnemyCmd_GetParamIdx, (s32)EnemyCmd_Set5B1b2Notify,
    (s32)EnemyCmd_Set5B1b3, (s32)EnemyCmd_Set5B1b5, (s32)EnemyCmd_HealPercent,
    (s32)EnemyCmd_Set5B0b0, (s32)EnemyCmd_BreakPart, (s32)EnemyCmd_Set5B1b6, (s32)EnemyCmd_Set5B1b7,
    (s32)EnemyCmd_BroadcastFrame, (s32)EnemyCmd_Set5B2b0, (s32)EnemyCmd_Set5B3b3,
    (s32)EnemyCmd_ResetState, (s32)EnemyCmd_SpawnEffectB, (s32)EnemyCmd_StopEffect,
    (s32)EnemyCmd_SpawnEffect, (s32)EnemyCmd_GetPosition, (s32)EnemyCmd_Set5B2b4,
    (s32)EnemyCmd_FindSpawnPoint, (s32)EnemyCmd_Set5B1b4, (s32)EnemyCmd_StoreHpToFlag,
    (s32)EnemyCmd_ClampHpFromFlag, (s32)EnemyCmd_Set5B0b2, (s32)EnemyCmd_Set5B2b1,
    (s32)EnemyCmd_Set5B2b2, (s32)EnemyCmd_Set5B2b6w2, (s32)EnemyCmd_ReturnToTitle,
    (s32)EnemyCmd_SetHiddenFlags, (s32)EnemyCmd_Kill, (s32)EnemyCmd_BroadcastMotion,
    (s32)EnemyCmd_GetTargetPos, (s32)EnemyCmd_InitPart, (s32)EnemyCmd_LoadPart,
    (s32)EnemyCmd_UpdatePartStat, (s32)EnemyCmd_GetVec660, (s32)EnemyCmd_SetPartValue,
    (s32)EnemyCmd_ResolveHit, (s32)EnemyCmd_GetMotionFrame, (s32)EnemyCmd_StartTimer,
    (s32)EnemyCmd_Set5B4b4, (s32)EnemyCmd_Set5A1b5, (s32)EnemyCmd_SelectMotion,
    (s32)EnemyCmd_GetPlayerValue, (s32)EnemyCmd_Get608, (s32)EnemyCmd_GetRelativePos,
    (s32)EnemyCmd_Set60B, (s32)EnemyCmd_Set5B8, (s32)EnemyCmd_Set5B4b5, (s32)EnemyCmd_Set5B4b6,
    (s32)EnemyCmd_GetGlobal, (s32)EnemyCmd_GetFlag, (s32)EnemyCmd_Set5B5b7, (s32)EnemyCmd_Nop,
    (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop,
    (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop,
    (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop,
    (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop };

Float2 enemy_script_sdata_00201C50 = { 5000.0f, 0.0f };
