#include "game/enemy.h"
#include "m2c.h"
#include "game/data.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "game/math.h"
#include "game/player.h"
#include "game/ui.h"
#include "game/entity.h"
#include "game/core.h"
#include "game/model.h"

typedef struct {
    u16 v[4];
} Ids;

typedef struct {
    u16 x0;
    u16 x2;
    u16 x4;
    u16 x6;
    u16 x8;
    u8 pada[0xA];
    u16 x14;
} Prm;

typedef struct {
    u8 pad[0x24];
    s32 x24;
    u8 pad28[0x18];
} Hit;

typedef struct {
    u8 p : 4;
    u8 v : 3;
} BF30;

extern Ids combat_sdata_00201C40;
extern s32 map_sbss_00201E80;

u8 Enemy_EvalAttackRange(s8 *a, f32 *pl, f32 *pc, f32 *py);
void EnemyScr_Event2025(Actor *, s8 *, u8, u8, u8);
u16 Enemy_GetMaxHp(Actor *);
void Enemy_Set5B3b7(Actor *, u8);
Vec *Enemy_GetPositionPtr(void *);
void sceVu0SubVector(void *, void *, void *);
f32 sceVu0InnerProduct(Vec *, Vec *);
void sceVu0CopyVector(Vec *, Vec *);
void sceVu0Normalize(Vec *, Vec *);
void sceVu0InterVector(f32, Vec *, Vec *, Vec *);
Vec *Enemy_GetRotationPtr(void *);
u8 Enemy_IsWaypointReachable(void *, void *, void *, u8);
void sceVu0AddVector(void *, void *, s8 *);
void Enemy_CopyRotation(s8 *, void *);
void Player_CopyPosition(s8 *);
void Player_GetForwardVector(Vec *);
void *Player_GetPosition(void);
u16 Enemy_GetCurrentParamIdx(s8 *);
Actor *ActorList_Next(s32 *);
s32 Enemy_IsDead(Actor *);
u8 Ent_GetTypeByte(u16 *);
u64 Player_GetFlag521b5(void);
u8 Enemy_GetPartFlag(void);
u8 Enemy_IsAiDisabled(void);
void Enemy_Kill(s8 *, u8);

/* .rodata */
extern const u8 combat_rodata_001FABD7[];

const u8 combat_rodata_001FABD0[0xb0] = { 2, 6, 8, 0xfe, 0xfe, 0xf8, 4, 4, 4, 0xf8, 0xfc, 0xfc, 2,
    4, 4, 4, 0xf8, 4, 4, 8, 4, 4, 4, 8, 0xf8, 6, 6, 1, 4, 4, 8, 6, 0xf8, 6, 1, 0xf8, 2, 8, 4, 4,
    0xf8, 0xff, 2, 6, 8, 0xfc, 0xfc, 0xf8, 0xf8, 6, 8, 0xfc, 0xfe, 0xfe, 0xf8, 1, 6, 8, 0xfc, 0xfe,
    0xfe, 0xf8, 1, 4, 8, 2, 0xfc, 0xfc, 0xf8, 0xfe, 4, 2, 0xf8, 6, 0xfc, 8, 0xfe, 0xfc, 4, 8, 0xfc,
    0xfc, 0xf8, 0xfc, 2, 6, 8, 0xfc, 0xfc, 0xf8, 0xf8, 6, 8, 0xfc, 0xfe, 0xfe, 0xf8, 1, 6, 8, 0xfc,
    0xfe, 0xfe, 0xf8, 1, 4, 2, 0xf8, 0xfc, 6, 8, 0xfe, 4, 8, 2, 0xfc, 0xfc, 0xf8, 0xfe, 0xfc, 4, 8,
    0xfc, 0xfc, 0xf8, 0xfc, 2, 6, 8, 0xf8, 0xf8, 0xf8, 0xf8, 6, 8, 8, 0xf8, 0xf8, 0xf8, 0xf8, 4, 8,
    1, 0xf8, 0xf8, 0xf8, 0xf8, 4, 8, 1, 0xf8, 0xf8, 0xf8, 0xf8, 4, 8, 1, 0xf8, 0xf8, 0xf8, 0xf8, 4,
    8, 1, 0xf8, 0xf8, 0xf8, 0xf8, 0, 0, 0, 0, 0, 0, 0, 0 };

static inline u8 cls(f32 f) {
    if (!(f <= -0.3f) && f < 0.3f) {
        return 0;
    }
    if (!(f <= -0.6f) && f < 0.6f) {
        if (f < 0.0f) {
            return 1;
        }
        return 2;
    }
    return 3;
}

void Combat_CalcDamage(Actor *o, u8 a1, u8 *pa, u8 *pb, u8 *pc, u8 *pd) {
    u8 l120 = 0;
    u8 l110 = 0;
    u16 m;
    f32 f24, f23, f22, f21, f20;
    s16 v[7];
    s8 w[7];
    u8 i;
    u8 a, b, mode, n, d;
    s32 c;
    s8 *t;
    u32 q;
    s32 x;
    f32 r;
    u8 bi;
    s8 mx;

    m = Enemy_GetSelPartValue(o);
    f24 = Enemy_GetDistSqToPlayer(o);
    f23 = Enemy_GetAngleToPlayer(o);
    f22 = Enemy_GetYawToPlayer(o);
    f21 = u2f(o->unk_6B0);
    f20 = u2f(o->unk_6B2);
    for (i = 0; i < 7; i++) {
        v[i] = (s32)Rand_Range(16) - 8;
    }
    v[3] -= 6;
    v[4] -= 6;
    v[5] -= 6;
    *pa = 0;
    *pb = 0;
    *pc = 0;
    *pd = 0;
    a = cls(f23);
    b = cls(f22);
    if (!(f24 <= f20)) {
        t = ((s8(*)[6][7])combat_rodata_001FABD0)[a][0];
        v[0] += t[0];
        for (i = 1; i < 7; i++) {
            v[i] += t[i];
        }
        mode = 2;
    } else if (!(f24 <= (f21 + f20) / 2.0f)) {
        t = ((s8(*)[6][7])combat_rodata_001FABD7)[a][0];
        v[0] += t[0];
        for (i = 1; i < 7; i++) {
            v[i] += t[i];
        }
        mode = 1;
    } else {
        t = ((s8(*)[7])(s8(*)[6][7])combat_rodata_001FABD0)[a * 6 + 2 + b];
        v[0] += t[0];
        for (i = 1; i < 7; i++) {
            v[i] += t[i];
        }
        mode = 0;
    }
    for (i = 0; i < 7; i++) {
        w[i] = 0;
    }
    EnemyScr_Event2025(o, w, a, b, mode);
    for (i = 0; i < 1; i++) {
        v[0] += w[i];
    }
    for (i = 1; i < 7; i++) {
        v[i] += w[i];
    }
    if (mode < 2 && w[0] <= 0) {
        v[0] = -127;
    }
    if ((u8)Enemy_Get5B4m1(o)) {
        v[0] += 4;
        v[1] -= 4;
        v[2] -= 4;
        v[3] += 4;
        v[4] += 4;
        v[5] += 4;
        v[6] += 2;
    }
    Enemy_Set5B4b0(o, 0);
    if ((u8)Enemy_Get5B4b1(o)) {
        v[0] -= 2;
        v[1] += 4;
        v[2] -= 2;
        v[3] -= 4;
        v[4] -= 4;
        v[5] -= 4;
        v[6] -= 2;
    }
    Enemy_Set5B4b1(o, 0);
    n = Enemy_Get6B8(o);
    if (n > 0) {
        x = (u16)Enemy_GetMaxHp(o);
        q = (u16)((x - (u16)Enemy_GetHp(o)) / n);
        if (u2f(q) / (f32)Enemy_GetMaxHp(o) < 0.15f) {
            v[0] += 2;
            v[1] += 2;
            v[2] += 2;
            v[3] -= 2;
            v[4] -= 2;
            v[5] -= 2;
            v[6] -= 2;
        } else {
            v[0] -= 1;
            v[1] -= 1;
            v[2] -= 2;
            v[3] += 2;
            v[4] += 2;
            v[5] += 2;
            v[6] += 2;
        }
    }
    c = (u8)Enemy_Get6B8(o);
    d = Enemy_Get6B9(o);
    r = u2f(d);
    if ((u8)c > 0) {
        r = u2f(d) / u2f(c);
    }
    if (r < 0.5f) {
        v[0] -= 1;
        v[1] -= 1;
        v[2] -= 2;
        v[3] += 2;
        v[4] += 2;
        v[5] += 2;
        v[6] += 1;
    } else if (r < 1.0f) {
        v[0] -= 1;
        v[1] -= 1;
        v[2] -= 1;
        v[3] += 1;
        v[4] -= 1;
        v[5] -= 1;
        v[6] -= 1;
    } else {
        v[0] += 4;
        v[1] += 2;
        v[2] -= 2;
        v[3] -= 4;
        v[4] -= 4;
        v[5] -= 4;
        v[6] -= 4;
    }
    if (!(m & 1)) {
        v[1] = -127;
    }
    if (!(m & 7)) {
        v[2] = -127;
    }
    if (!(m & 0x38)) {
        v[3] = -127;
    }
    if (!(m & 0x38)) {
        v[4] = -127;
    }
    if (!(m & 0x1C0)) {
        v[5] = -127;
    }
    v[6] = -127;
    if (Player_IsCrouching() == 0) {
        v[6] = -127;
    }
    bi = 0;
    mx = -126;
    for (i = 0; i < 7; i++) {
        if (mx < v[i]) {
            mx = v[i];
            bi = i;
        }
    }
    switch (bi) {
    case 0:
        *pa = 0;
        *pb = 0;
        l120 = 0;
        *pc = 0;
        l110 = 0;
        *pd = 0;
        break;
    case 1:
        if (m & 1) {
            *pa = 3;
            *pb = 0;
            *pc = 0;
            *pd = 2;
            l120 = 0;
            l110 = 0;
        }
        break;
    case 2:
        if (m & 2) {
            *pa = 3;
            *pb = 1;
            *pc = 0;
            *pd = 3;
            l120 = 0;
            l110 = 0;
        } else if (m & 4) {
            *pa = 3;
            *pb = 1;
            *pc = 0;
            *pd = 3;
            l120 = 1;
            l110 = 0;
        } else if (m & 1) {
            *pa = 3;
            *pb = 0;
            *pc = 0;
            *pd = 2;
            l120 = 0;
            l110 = 0;
        }
        break;
    case 3:
    case 4:
        if (m & 8) {
            *pa = 0xD;
            *pb = 0;
            *pc = 0;
            *pd = 3;
            l120 = 0;
            l110 = 0;
        } else if (m & 0x10) {
            *pa = 0xD;
            *pb = 0;
            *pc = 0;
            *pd = 3;
            l120 = 0;
            l110 = 0;
        } else if (m & 0x20) {
            *pa = 0xD;
            *pb = 0;
            *pc = 0;
            *pd = 3;
            l120 = 1;
            l110 = 0;
        }
        if (bi == 4 && *pa == 0xD) {
            *pa = 0xE;
        }
        break;
    case 5:
        if (m & 0x40) {
            *pa = 0xF;
            *pb = 0;
            *pc = 0;
            *pd = 2;
            l120 = 0;
            l110 = 0;
        } else if (m & 0x80) {
            *pa = 0xF;
            *pb = 0;
            *pc = 0;
            *pd = 2;
            l120 = 0;
            l110 = 0;
        } else if (m & 0x100) {
            *pa = 0xF;
            *pb = 0;
            *pc = 0;
            *pd = 2;
            l120 = 1;
            l110 = 0;
        }
        break;
    case 6:
        if (m & 0x200) {
            *pa = 2;
            *pb = 0;
            *pc = 0;
            *pd = 3;
            l120 = 1;
            l110 = l120;
        }
        break;
    }
    Enemy_SelectMotion(o, *pa, *(volatile u8 *)pb, 1);
    Enemy_Set5B1b5(o, l120);
    Enemy_Set5B3b7(o, l110);
}

f32 Combat_CalcHitAngle(s8 *a, f32 *o1, f32 *o2, f32 *o3) {
    Vec d1;
    Vec d2;
    Vec d3;
    Vec h;
    f32 sx;
    f32 sy;
    f32 l1, l2;
    f32 len;
    f32 t;
    f32 y;
    f32 hl;
    f32 r;
    f32 m0, m1;
    Vec *p;

    t = Enemy_Get6BC(a);
    sx = 0.0f;
    sy = 0.0f;
    Enemy_GetScreenSize((Actor *)a, &sx, &sy);
    sceVu0SubVector(&d1, (Vec *)(a + 0x680), Enemy_PtrVec660(a));
    p = Enemy_GetPositionPtr(a);
    sceVu0SubVector(&d2, p, Enemy_PtrVec660(a));
    sceVu0SubVector(&d3, (Vec *)(a + 0x680), Enemy_GetPositionPtr(a));
    l1 = sqrtf(sceVu0InnerProduct(&d1, &d1));
    l2 = sqrtf(sceVu0InnerProduct(&d2, &d2));
    len = sqrtf(sceVu0InnerProduct(&d3, &d3));
    sceVu0CopyVector(&h, &d1);
    y = h.y;
    y = (y < 0.0f) ? -y : y;
    h.y = 0.0f;
    hl = sqrtf(sceVu0InnerProduct(&h, &h)) / sx;
    m0 = y / sy;
    if (hl < m0) {
        hl = m0;
    }
    if (hl < t) {
        r = 1.0f;
    } else if (t < 0.3f) {
        r = 0.9f;
    } else if (hl < 0.8f) {
        r = 0.8f;
    } else {
        m1 = u2f(*(u16 *)(a + 0x6B2));
        m0 = u2f(*(u16 *)(a + 0x6B0));
        if (len < m0) {
            r = 0.8f;
        } else if (len < m1) {
            r = 0.5f;
        } else {
            r = 0.2f;
        }
    }
    if (o1) {
        *o1 = t;
    }
    if (o2) {
        *o2 = hl;
    }
    if (o3) {
        *o3 = len;
    }
    return r;
}

void Combat_RollStatusEffects(Actor *arg0, s8 *arg1, u8 *arg2) {
    s32 t;

    t = M2C_FIELD(arg1, s32 *, 0x10) - arg2[0x24];
    if ((s32)Rand_Range(0x63) < t) {
        Enemy_AddStatusFlags(arg0, 1);
    }
    t = M2C_FIELD(arg1, s32 *, 0x18) - arg2[0x25];
    if ((s32)Rand_Range(0x63) < t) {
        Enemy_AddStatusFlags(arg0, 2);
    }
    t = M2C_FIELD(arg1, s32 *, 0x1C) - arg2[0x26];
    if ((s32)Rand_Range(0x63) < t) {
        Enemy_AddStatusFlags(arg0, 4);
    }
    t = M2C_FIELD(arg1, s32 *, 0x24) - arg2[0x27];
    if ((s32)Rand_Range(0x63) < t) {
        Enemy_AddStatusFlags(arg0, 8);
    }
    if (arg2[0x24] < 0x64 && arg0->unk_5B7.f.b2) {
        Enemy_AddStatusFlags(arg0, 1);
    }
    if (arg2[0x25] < 0x64 && arg0->unk_5B7.f.b3) {
        Enemy_AddStatusFlags(arg0, 2);
    }
    if (arg2[0x26] < 0x64 && arg0->unk_5B7.f.b4) {
        Enemy_AddStatusFlags(arg0, 4);
    }
    if (arg2[0x27] < 0x64 && arg0->unk_5B7.f.b5) {
        Enemy_AddStatusFlags(arg0, 8);
    }
}

s32 Enemy_TurnTowardTarget(Actor *o, f32 rate) {
    Vec d;
    Vec a;
    Vec b;
    f32 sp;
    f32 mult;
    f32 ang;
    f32 lim;
    f32 dist;
    f32 w;
    f32 t;
    f32 diff;
    s32 p;
    s32 q;

    sp = Enemy_GetTurnRateRad(o);
    mult = 0.0f;
    switch (o->unk_612) {
    case 0:
        mult = 0.0f;
        break;
    case 1:
        mult = 0.5f;
        break;
    case 2:
        mult = 1.0f;
        break;
    case 3:
        mult = 1.5f;
        break;
    }
    if (o->unk_5B5.f.b6 && EnemyScr_Event2020(o)) {
        sceVu0SubVector(&d, &o->unk_620[6], Enemy_GetPositionPtr(o));
    } else {
        sceVu0SubVector(&d, &o->unk_620[2], Enemy_GetPositionPtr(o));
    }
    if (Enemy_Get5B4b1(o)) {
        if (!(sceVu0InnerProduct(&o->unk_6A0, &o->unk_6A0) <= 0.1f)) {
            sceVu0Normalize(&a, &d);
            sceVu0Normalize(&b, &o->unk_6A0);
            sceVu0InterVector(0.7f, &a, &a, &b);
            ang = Vec_YawAngle(&a);
        } else {
            ang = Vec_YawAngle(&d);
        }
    } else {
        ang = Vec_YawAngle(&d);
    }
    diff = WRAP(ang);
    if (Enemy_GetRotationPtr(o)->y + PI < 0.0f) {
        w = TWO_PI;
    } else {
        w = 0.0f;
    }
    t = (Enemy_GetRotationPtr(o)->y + PI) -
        TWO_PI * (s32)(INV_TWO_PI * (Enemy_GetRotationPtr(o)->y + PI));
    diff -= t + w - PI;
    if (!(diff <= PI)) {
        diff -= TWO_PI;
    }
    if (diff < -PI) {
        diff += TWO_PI;
    }
    lim = mult * (sp * rate);
    if (!(diff <= lim)) {
        diff = lim;
    }
    if (diff < -lim) {
        diff = -lim;
    }
    diff = WRAP(diff);
    Enemy_GetRotationPtr(o)->y += diff;
    if (o->unk_6C0 == 0xFF) {
        d.y = 0.0f;
        dist = sqrtf(sceVu0InnerProduct(&d, &d));
        if (dist < 100.0f) {
            return 2;
        }
        if (dist < 300.0f) {
            return 1;
        }
    } else {
        p = Enemy_GetModelParam174(o);
        q = (s32)Enemy_GetModelData((Actor *)(o));
        if ((u8)(s32)Enemy_IsWaypointReachable((void *)(p), (void *)(q),
                    (void *)(Enemy_GetPositionPtr(o)), *(volatile u8 *)&o->unk_6C0)) {
            return 2;
        }
    }
    return 0;
}

void Enemy_CalcAimOffset(s8 *a, Vec *pos, Vec *tgt) {
    Vec d;
    Vec r;
    Vec m;
    f32 len;
    f32 dy;
    f32 dot;

    sceVu0SubVector(&d, pos, Enemy_GetPositionPtr(a));
    d.y = 0.0f;
    len = sqrtf(sceVu0InnerProduct(&d, &d));
    dy = tgt->y - Enemy_GetRotationPtr(a)->y;
    if (len == 0.0f) {
        if (dy == 0.0f) {
            return;
        }
    } else {
        d.x /= len;
        d.y /= len;
        d.z /= len;
    }
    Enemy_GetForwardVector(a, &m);
    if (combat_sdata_00201C48 == 0) {
        r.x = sinf(tgt->y);
        r.y = 0.0f;
        r.z = cosf(tgt->y);
    }
    if (combat_sdata_00201C48 == 1) {
        r.x = -sinf(tgt->y);
        r.y = 0.0f;
        r.z = -cosf(tgt->y);
    }
    if (combat_sdata_00201C48 == 2) {
        r.x = cosf(tgt->y);
        r.y = 0.0f;
        r.z = -sinf(tgt->y);
    }
    if (combat_sdata_00201C48 == 3) {
        r.x = -cosf(tgt->y);
        r.y = 0.0f;
        r.z = sinf(tgt->y);
    }
    dot = sceVu0InnerProduct(&r, &d);
    if (dot < -0.70710677f) {
        r.y = r.x;
        r.x = -r.z;
        r.z = r.y;
        r.y = 0.0f;
        dot = sceVu0InnerProduct(&r, &d);
        if (len < 300.0f) {
            len = 500.0f;
        }
        if (!(len <= 600.0f)) {
            len = 400.0f;
        }
        if (dot < 0.0f) {
            pos->x += r.x * len;
            pos->z += r.z * len;
        } else {
            pos->x -= r.x * len;
            pos->z -= r.z * len;
        }
    } else if (dot < 0.70710677f) {
        if (len < 300.0f) {
            len = 500.0f;
        }
        if (!(len <= 600.0f)) {
            len = 400.0f;
        }
        pos->x -= r.x * len;
        pos->z -= r.z * len;
    }
}

u8 Enemy_UpdateMovement(Actor *a_in) {
    s8 *a = (s8 *)a_in;
    Vec p;
    Vec r;
    Vec d;
    s8 *o;
    s8 *g;
    u8 k0;
    u8 k1;
    u8 k;
    f32 dist;

    sceVu0CopyVector(&p, (Vec *)(a + 0x620));
    sceVu0CopyVector(&r, (Vec *)(a + 0x630));
    switch (*(u8 *)(a + 0x610)) {
    case 0:
        Enemy_CopyRotation(a, &r);
        break;
    case 1:
        Enemy_CalcAimOffset(a, &p, &r);
        break;
    case 2: {
        f32 ang;
        f32 x;
        f32 y;
        f32 z;

        ang = Enemy_GetRotationPtr(a)->y + 0.17453293f;
        x = 200.0f * sinf(ang - PI);
        y = p.y;
        z = 200.0f * cosf(ang - PI);
        p.x = x;
        p.y = y;
        p.z = z;
        r.y = WRAP(ang);
        break;
    }
    case 3: {
        Vec e;
        f32 len;

        sceVu0SubVector(&e, &p, Enemy_GetPositionPtr(a));
        *(s32 *)&e.y = 0;
        len = sqrtf(sceVu0InnerProduct(&e, &e));
        e.x /= len;
        e.y /= len;
        e.z /= len;
        e.x *= 8.0f;
        e.y *= 8.0f;
        e.z *= 8.0f;
        sceVu0SubVector(&p, Enemy_GetPositionPtr(a), &e);
        break;
    }
    }
    o = (s8 *)Enemy_GetModelParam174(a);
    g = (s8 *)(s32)Enemy_GetModelData((Actor *)(a));
    if (o) {
        k0 = Enemy_PickNearestWaypointToward(o, g, Enemy_GetPositionPtr(a));
        k1 = Enemy_PickNearestWaypointToward(o, g, &p);
        if (k0 != 0xFF && k1 != 0xFF && k0 != k1) {
            k = Waypoint_GetLink(o, k0, k1);
            if (!Enemy_PickWaypointDir(o, g, Enemy_GetPositionPtr(a), k0, k)) {
                k = k0;
            }
            if (k == k1) {
                k = 0xFF;
            }
            if (k != 0xFF) {
                Vec *q = (Vec *)Waypoint_Get(o, k);

                if (q) {
                    sceVu0AddVector(&p, q, g);
                }
            }
            *(u8 *)(a + 0x6C0) = k;
        } else {
            *(u8 *)(a + 0x6C0) = 0xFF;
        }
    } else {
        *(u8 *)(a + 0x6C0) = 0xFF;
    }
    sceVu0CopyVector((Vec *)(a + 0x640), &p);
    sceVu0CopyVector((Vec *)(a + 0x650), &r);
    sceVu0SubVector(&d, (Vec *)(a + 0x620), Enemy_GetPositionPtr(a));
    *(s32 *)&d.y = 0;
    dist = sqrtf(sceVu0InnerProduct(&d, &d));
    if (dist < 100.0f) {
        return 2;
    }
    if (!(dist < 300.0f)) {
        return 0;
    }
    return 1;
}

#define F(o) (*(f32 *)(a0 + (o)))

void Enemy_ExecMoveCmd(Actor *a0_in, s32 a1) {
    s8 *a0 = (s8 *)a0_in;
    f32 x, y, z;
    u16 r;
    u8 lo, hi;

    r = EnemyScr_Event2024GetMove(a0, a1, &x, &y, &z);
    lo = r & 0xFF;
    hi = r >> 8;
    switch (lo) {
    case 0: {
        f32 *p;

        Enemy_CopyPosition(a0, a0 + 0x620);
        p = (s8 *)(s32)Enemy_GetModelData((Actor *)(a0));
        F(0x620) = x;
        F(0x628) = y;
        if (p) {
            F(0x620) += p[0];
            F(0x628) += p[2];
        }
        break;
    }
    case 1:
        Player_CopyPosition(a0 + 0x620);
        break;
    case 2:
        Enemy_CopyPosition(a0, a0 + 0x620);
        break;
    case 3:
        Player_CopyPosition(a0 + 0x620);
        F(0x620) += x;
        F(0x628) += y;
        break;
    case 4:
        Enemy_CopyPosition(a0, a0 + 0x620);
        F(0x620) += x;
        F(0x628) += y;
        break;
    case 5: {
        Vec v;

        Player_CopyPosition(a0 + 0x620);
        Player_GetForwardVector(&v);
        F(0x620) += v.x * x;
        F(0x628) += v.z * x;
        Player_GetRightVector(&v);
        F(0x620) += v.x * y;
        F(0x628) += v.z * y;
        break;
    }
    case 6: {
        Vec v;

        Enemy_CopyPosition(a0, a0 + 0x620);
        Enemy_GetForwardVector(a0, &v);
        F(0x620) += v.x * x;
        F(0x628) += v.z * x;
        Enemy_GetRightVector(a0, &v);
        F(0x620) += v.x * y;
        F(0x628) += v.z * y;
        break;
    }
    case 7:
        break;
    case 8:
        Enemy_CopyVec660(a0, a0 + 0x620);
        break;
    case 9:
        Enemy_CopyVec660(a0, a0 + 0x620);
        F(0x620) += x;
        F(0x628) += y;
        break;
    case 10: {
        Vec v;

        Enemy_CopyVec660(a0, a0 + 0x620);
        Enemy_GetForwardVector(a0, &v);
        F(0x620) += v.x * x;
        F(0x628) += v.z * x;
        Enemy_GetRightVector(a0, &v);
        F(0x620) += v.x * y;
        F(0x628) += v.z * y;
        break;
    }
    case 11:
        Enemy_CopyVec680(a0, a0 + 0x620);
        break;
    case 12: {
        s8 *s3 = (s8 *)Enemy_GetModelParam174(a0);
        s8 *s2 = (s8 *)(s32)Enemy_GetModelData((Actor *)(a0));

        Enemy_CopyVec660(a0, a0 + 0x620);
        if (s3) {
            u8 k = Enemy_PickWaypointToward(s3, s2, Enemy_GetPositionPtr(a0));

            if (k != 0xFF) {
                sceVu0AddVector(a0 + 0x620, (Vec *)Waypoint_Get(s3, k), s2);
            }
        }
        break;
    }
    }
    switch (hi) {
    case 0:
        Enemy_CopyRotation(a0, a0 + 0x630);
        F(0x634) = z;
        break;
    case 1:
        Player_CopyRotation(a0 + 0x630);
        break;
    case 2:
        Enemy_CopyRotation(a0, a0 + 0x630);
        break;
    case 3: {
        Vec v;
        s8 *p = Player_GetPosition();

        sceVu0SubVector(&v, p, Enemy_GetPositionPtr(a0));
        *(s32 *)&v.y = 0;
        F(0x634) = Vec_YawAngle(&v);
        break;
    }
    case 4: {
        Vec v;

        sceVu0SubVector(&v, Enemy_GetPositionPtr(a0), Player_GetPosition());
        *(s32 *)&v.y = 0;
        F(0x634) = Vec_YawAngle(&v);
        break;
    }
    case 5:
        break;
    case 6:
        Enemy_CopyVec670(a0, a0 + 0x630);
        break;
    case 7:
        Enemy_CopyVec690(a0, a0 + 0x630);
        break;
    }
}

void Enemy_ExecMoveCmdInt(Actor *a0_in, s32 a1) {
    s8 *a0 = (s8 *)a0_in;
    s32 x, y, z;
    u16 r;
    u8 lo, hi;

    r = EnemyScr_Event2013GetMove(a0, a1, &x, &y, &z);
    lo = r & 0xFF;
    hi = r >> 8;
    switch (lo) {
    case 1:
        Player_CopyPosition(a0 + 0x620);
        break;
    case 2:
        Enemy_CopyPosition(a0, a0 + 0x620);
        break;
    case 7:
        break;
    case 8:
        Enemy_CopyVec660(a0, a0 + 0x620);
        break;
    case 11:
        Enemy_CopyVec680(a0, a0 + 0x620);
        break;
    case 12: {
        s8 *s3 = (s8 *)Enemy_GetModelParam174(a0);
        s8 *s2 = (s8 *)(s32)Enemy_GetModelData((Actor *)(a0));

        Enemy_CopyVec660(a0, a0 + 0x620);
        if (s3) {
            u8 k = Enemy_PickWaypointToward(s3, s2, Enemy_GetPositionPtr(a0));

            if (k != 0xFF) {
                sceVu0AddVector(a0 + 0x620, (Vec *)Waypoint_Get(s3, k), s2);
            }
        }
        break;
    }
    }
    switch (hi) {
    case 0:
        break;
    case 1:
        Player_CopyRotation(a0 + 0x630);
        break;
    case 2:
        Enemy_CopyRotation(a0, a0 + 0x630);
        break;
    case 3: {
        Vec v;
        s8 *p = Player_GetPosition();

        sceVu0SubVector(&v, p, Enemy_GetPositionPtr(a0));
        *(s32 *)&v.y = 0;
        *(f32 *)(a0 + 0x634) = Vec_YawAngle(&v);
        break;
    }
    case 4: {
        Vec v;

        sceVu0SubVector(&v, Enemy_GetPositionPtr(a0), Player_GetPosition());
        *(s32 *)&v.y = 0;
        *(f32 *)(a0 + 0x634) = Vec_YawAngle(&v);
        break;
    }
    case 5:
        break;
    case 6:
        Enemy_CopyVec670(a0, a0 + 0x630);
        break;
    case 7:
        Enemy_CopyVec690(a0, a0 + 0x630);
        break;
    }
}

u8 Enemy_SelectAttack(s8 *a, f32 *pl, f32 *pc, f32 *py) {
    s32 it;
    s32 it2;
    Ids ids;
    Vec d;
    Vec d2;
    Vec m;
    u8 t;
    u8 i;
    s8 *e;
    s8 *best;
    u16 id;
    u16 id2;
    s8 *e2;
    u8 k;
    f32 min;
    f32 dist;
    f32 len;
    f32 cs;
    f32 dy;

    t = Enemy_Get60B(a);
    if (t == 0) {
        return Enemy_EvalAttackRange(a, pl, pc, py);
    }
    best = NULL;
    Enemy_Set5B6b4(a, 0);
    if (t == 1) {
        id = Enemy_GetCurrentParamIdx(a);
        ids = combat_sdata_00201C40;
        switch (id) {
        case 0x1068:
        case 0x1069:
            ids.v[0] = 0x106C;
            ids.v[1] = 0x106D;
            break;
        case 0x106A:
        case 0x106B:
            ids.v[0] = 0x106D;
            ids.v[1] = 0x106C;
            break;
        case 0x106C:
            ids.v[0] = 0x106B;
            ids.v[1] = 0x1068;
            ids.v[2] = 0x1069;
            ids.v[3] = 0x106A;
            break;
        case 0x106D:
            ids.v[0] = 0x106B;
            ids.v[1] = 0x106A;
            ids.v[2] = 0x1069;
            ids.v[3] = 0x1068;
            break;
        case 0x1078:
            ids.v[0] = 0x1079;
            break;
        case 0x1079:
            ids.v[0] = 0x1078;
            break;
        }
        it = 0;
        for (e = ActorList_Next(&it); e != NULL; e = ActorList_Next(&it)) {
            if (!Ent_IsNull0(e) && !Enemy_IsDead(e)) {
                id2 = Enemy_GetCurrentParamIdx(e);
                for (i = 0; i < 4; i++) {
                    if (id2 == ids.v[i]) {
                        best = e;
                        Enemy_CopyPosition(e, a + 0x680);
                        Enemy_CopyRotation(e, a + 0x690);
                        break;
                    }
                }
            }
            if (best) {
                break;
            }
        }
    } else if (t == 2) {
        min = 4000000.0f;
        it2 = 0;
        for (e2 = ActorList_Next(&it2); e2 != NULL; e2 = ActorList_Next(&it2)) {
            if (!Ent_IsNull0(e2) && !Enemy_IsDead(e2)) {
                k = Ent_GetTypeByte(e2);
                if (k >= 0x33 && k < 0x36 && Enemy_Get608(e2) == 0xF) {
                    sceVu0SubVector(&d, Enemy_GetPositionPtr(e2), Enemy_GetPositionPtr(a));
                    dist = sceVu0InnerProduct(&d, &d);
                    if (dist < min) {
                        min = dist;
                        best = e2;
                        Enemy_CopyPosition(e2, a + 0x680);
                        Enemy_CopyRotation(e2, a + 0x690);
                    }
                }
            }
        }
    }
    if (best != NULL) {
        sceVu0SubVector(&d2, Enemy_GetPositionPtr(best), Enemy_GetPositionPtr(a));
        sqrtf(sceVu0InnerProduct(&d2, &d2));
        dy = d2.y;
        dy = dy < 0.0f ? -dy : dy;
        *(s32 *)&d2.y = 0;
        len = sqrtf(sceVu0InnerProduct(&d2, &d2));
        if (len > 0.0f) {
            d2.x /= len;
            d2.y /= len;
            d2.z /= len;
        }
        Enemy_GetForwardVector(a, &m);
        cs = sceVu0InnerProduct(&d2, &m);
        if (pl) {
            *pl = len;
        }
        if (pc) {
            *pc = cs;
        }
        if (py) {
            *py = dy;
        }
        if (t == 1) {
            dy = Enemy_GetPositionPtr(a)->y - ((Vec *)Player_GetPosition())->y;
            if (dy < -500.0f || !(dy <= 500.0f)) {
                return 0;
            }
        }
        return 1;
    }
    return Enemy_EvalAttackRange(a, pl, pc, py);
}

#define C (((s32 **)&map_sbss_00201E80)[2])
#define D (((s32 **)&map_sbss_00201E80)[3])

u8 Enemy_EvalAttackRange(s8 *a, f32 *pl, f32 *pc, f32 *py) {
    f32 v12C;
    f32 v128;
    f32 v124;
    f32 v120;
    f32 v11C;
    Vec d;
    Vec m;
    Hit h;
    Vec seg[2];
    u8 r;
    Prm *p;
    f32 full;
    f32 len;
    f32 cs;
    f32 dy;

    r = 0;
    p = (Prm *)Enemy_GetParamPtr270(a);
    Enemy_Set5B6b4(a, 1);
    EnemyScr_Event2011GetWeights(a, &v12C, &v128, &v124, &v120, &v11C);
    sceVu0SubVector(&d, Player_GetPosition(), Enemy_GetPositionPtr(a));
    full = sqrtf(sceVu0InnerProduct(&d, &d));
    dy = d.y;
    dy = dy < 0.0f ? -dy : dy;
    *(s32 *)&d.y = 0;
    len = sqrtf(sceVu0InnerProduct(&d, &d));
    if (len > 0.0f) {
        d.x /= len;
        d.y /= len;
        d.z /= len;
    }
    Enemy_GetForwardVector(a, &m);
    cs = sceVu0InnerProduct(&d, &m);
    if (full < u2fScale(p->x14, v11C)) {
        r = 1;
    }
    if (r == 0) {
        if (Player_IsCrouching() || Player_IsMoving() || Player_GetFlag521b5()) {
            if (full < u2fScale(p->x8, v128)) {
                r = 1;
            }
        }
    }
    if (r == 0 && Enemy_Get5B4b2(a)) {
        if (len < u2fScale(p->x0, v12C) && dy < u2f(p->x4) &&
                !(cs <= cosf(PI * u2f(p->x2) / 180.0f))) {
            sceVu0CopyVector(&seg[0], Enemy_GetPositionPtr(a));
            seg[0].y -= 100.0f;
            seg[0].w = 1.0f;
            sceVu0CopyVector(&seg[1], Player_GetPosition());
            seg[1].y -= 100.0f;
            seg[1].w = 1.0f;
            memset(&h, 0, 0x40);
            if (C) {
                Enemy_RaycastMapB((Obj_Enemy_RaycastMapB *)(*C), (Res_Enemy_RaycastMapB *)(&h),
                        (Rec20B *)(seg), (s32)(6), 7);
            }
            if (h.x24 == 0 && D) {
                Enemy_RaycastMapB((Obj_Enemy_RaycastMapB *)(*D), (Res_Enemy_RaycastMapB *)(&h),
                        (Rec20B *)(seg), (s32)(6), 7);
            }
            if (h.x24 == 0) {
                r = 1;
            }
        }
    }
    if (pl) {
        *pl = len;
    }
    if (pc) {
        *pc = cs;
    }
    if (py) {
        *py = dy;
    }
    if (Enemy_Get5B4b4(a)) {
        r = 0;
    }
    Player_CopyPosition(a + 0x680);
    Player_CopyRotation(a + 0x690);
    return r;
}

#undef C
#undef D
#undef C
#undef D

void Combat_ResolveHit(s32 a, u8 mm, void *b_in, void *c_in, void *d_in, void *e_in) {
    s8 *b = (s8 *)b_in;
    s8 *c = (s8 *)c_in;
    s8 *d = (s8 *)d_in;
    s8 *e = (s8 *)e_in;

    *b = 0;
    *c = 0;
    *d = 0;
    *e = 0;
    switch (mm) {
    case 0:
        Combat_CalcDamage((void *)a, mm, (u8 *)b, (u8 *)c, (u8 *)d, (u8 *)e);
        break;
    case 1:
        Combat_ApplyHitEffect(a, mm, b, c, d, e);
        break;
    }
}

s32 Combat_ApplyDamage(s8 *a0, s32 a1, s8 *a2, u8 a3, s32 *out) {
    u8 who;
    u8 lv;
    u16 buf[8];
    u16 buf2[8];
    s8 *t;
    s32 dmg;
    s32 neg;
    u16 hp;
    s32 n;
    u8 done;
    f32 *v;

    who = Enemy_GetPartFlag();
    lv = ((BF30 *)(a2 + 0x30))->v;
    if (out != NULL) {
        *out = 0;
    }
    if (Enemy_IsAiDisabled()) {
        return 0;
    }
    if (Enemy_IsDead(a0)) {
        return 0;
    }
    if (Enemy_Get5B1m1(a0)) {
        return 0;
    }
    if (Enemy_Get5B6b2(a0)) {
        return 0;
    }
    if ((u8)Enemy_Get5B2b6w2(a0) == 2) {
        who = 0xFF;
    }
    if ((u8)Enemy_Get5B2b6w2(a0) == 1) {
        who = 0xFF;
    }
    Enemy_Set60A(a0, (s8)lv);
    if (who == 0xFF) {
        t = (s8 *)Enemy_GetParamPtr210(a0);
        Enemy_ScaleStats(a0, t, buf);
        if (a3 == 0) {
            dmg = Combat_RandomizeDamage(a2, buf, ((Rec1a *)(a2 + 0x31))->v);
        } else {
            dmg = Combat_SumResist(a2, buf);
        }
        Combat_RollStatusEffects(a0, a2, t);
        hp = Enemy_AddHp(a0, -dmg);
        if (Enemy_Get5B2b4(a0)) {
            hp = Enemy_AddHp(a0, -(u16)Enemy_GetMaxHp(a0) - 1);
        }
        if (hp > 0) {
            done = 1;
            Enemy_TryStartReactMotion(a0, 0xFF);
        } else {
            done = 1;
            Enemy_TryStartTurnMotion(a0);
            Enemy_Kill(a0, a3);
        }
    } else {
        Enemy_ScaleStats(a0, Enemy_GetPartValue(a0, who)->unk_30, buf2);
        if (a3 == 0) {
            dmg = Combat_RandomizeDamage(a2, buf2, ((Rec1a *)(a2 + 0x31))->v);
        } else {
            dmg = Combat_SumResist(a2, buf2);
        }
        Combat_RollStatusEffects(a0, a2, (s8 *)Enemy_GetParamPtr210(a0));
        neg = -dmg;
        hp = Enemy_AddHp(a0, neg);
        if (Enemy_Get5B2b4(a0)) {
            hp = Enemy_AddHp(a0, -(u16)Enemy_GetMaxHp(a0) - 1);
        }
        if (Enemy_AddPartValue(a0, who, neg) > 0) {
            u16 h = hp;

            done = 1;
            if (h > 0) {
                Enemy_TryStartReactMotion(a0, who);
            } else {
                Enemy_TryStartTurnMotion(a0);
                Enemy_Kill(a0, a3);
            }
        } else if (Enemy_GetPartFlagS(a0, who)) {
            done = 0;
            Enemy_BreakPart(a0, who, 0);
            Enemy_TryStartAttackMotion(a0, who, lv);
            Enemy_Kill(a0, a3);
            if (Enemy_GetPartFlagU(a0, who)) {
                Enemy_Set5B0b0(a0, 1);
                EnemyScr_Event2010(a0);
            }
        } else if (hp > 0) {
            done = 0;
            Enemy_BreakPart(a0, who, 0);
            Enemy_TryStartAttackMotion(a0, who, lv);
            if (Enemy_GetPartFlagU(a0, who)) {
                Enemy_Set5B0b0(a0, 1);
                EnemyScr_Event2010(a0);
            }
        } else {
            done = 1;
            Enemy_TryStartTurnMotion(a0);
            Enemy_Kill(a0, a3);
        }
    }
    if (done && dmg > 0) {
        if (who == 0xFF) {
            n = dmg * 50 / (u16)Enemy_GetMaxHp(a0) + 0x19;
            if (n > 0x4B) {
                n = 0x4B;
            }
            if ((u32)(s32)Rand_Range(0x63) < n) {
                v = Enemy_Ptr6F0(a0);
                Hud_AddMarker(v, Enemy_Get609(a0));
            }
        } else {
            n = dmg * 50 / Model_GetMotionFrames(a0, who) + 0x19;
            if (n > 0x4B) {
                n = 0x4B;
            }
            if ((u32)(s32)Rand_Range(0x63) < n) {
                v = Enemy_GetBoneMatrix(a0, who);
                Hud_AddMarker(v, Enemy_Get609(a0));
            }
        }
    }
    if (out != NULL) {
        *out = dmg;
    }
    return 1;
}
