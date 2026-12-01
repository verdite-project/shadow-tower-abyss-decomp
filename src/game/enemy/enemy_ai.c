#include "m2c.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/data.h"
#include "sdk/string.h"
#include "game/core.h"
/* a view of Actor, not merged */
typedef struct {
    u8 pad[0x613];
    u8 b613;
    f32 f614;
    u8 pad2[0xA9];
    u8 b6C1;
} Obj613;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 3;
    u8 b6 : 1;
    u8 b7 : 1;
} F0;

typedef Bits8 F1;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 2;
} F2;

typedef struct {
    u8 b0 : 2;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 2;
    u8 b6 : 1;
    u8 b7 : 1;
} F3;

typedef struct {
    u8 b0 : 4;
    u8 b4 : 2;
    u8 b6 : 1;
    u8 b7 : 1;
} F5;

typedef struct {
    union {
        struct {
            s32 w0;
            s32 w4;
        } w;
        struct {
            F0 a;
            F1 b;
            F2 c;
            F3 d;
            F1 e;
            F5 f;
            F1 g;
            F1 h;
        } f;
    } u;
    f32 x8[9];
    f32 x2C;
    s32 x30[7];
    s32 x4C;
    u8 pad50[4];
    s16 x54;
    u8 pad56[2];
    s8 x58, x59, x5A, x5B;
    u8 pad5C[4];
    u8 x60, x61, x62, x63;
    s32 x64;
    u8 pad68[8];
    Vec x70[8];
    s32 xF0, xF4, xF8, xFC;
    u16 x100, x102;
    s16 x104, x106;
    u8 x108, x109;
    s16 x10A;
    s32 x10C;
    u8 x110, x111;
    u8 pad112[0xE];
    s16 x120, x122;
    u8 x124, x125, x126;
    u8 pad127[9];
    Vec x130[3];
} S;

typedef struct {
    u8 pad[0x1C];
    u8 x1C : 2;
} R;

s32 Enemy_IsDead(Actor *);
s32 Enemy_SelectAttack(Actor *, f32 *, f32 *, f32 *);
void EnemyScr_Event200F(Actor *, u8, f32, f32, f32, f32);
u32 Enemy_Get5B6b4(Actor *);
void Enemy_UpdateModelMatrix(Actor *);
R *Enemy_GetParamPtr290(Actor *);
f32 *Enemy_GetPositionPtr(Actor *);
void Enemy_CopyRotation(Actor *, Vec *);
u16 Enemy_GetMaxHp(Actor *);

#define B613(a) ((a)->b613)
#define F614(a) ((a)->f614)

static inline void g(Obj613 *a, s32 k) {
    if (Enemy_Get5B0b7(a)) {
        Enemy_ExecMoveCmd(a, k);
    } else {
        Enemy_ExecMoveCmdInt(a, k);
    }
    Enemy_UpdateMovement(a);
    F614(a) = u2f(B613(a)) / 10.0f;
}

void Enemy_UpdateAI(Actor *a_in, f32 dt) {
    Obj613 *a = (Obj613 *)a_in;
    f32 x0, y0, z0;
    f32 x1, y1, z1;
    f32 r;
    s32 busy;
    u8 m;

    if (Enemy_Get5B4b5(a) && Enemy_IsDead(a)) {
        return;
    }
    busy = (u8)Enemy_IsOnScreen((Actor *)a, NULL);
    EnemyScr_Event200F(a, Enemy_SelectAttack(a, &x0, &y0, &z0), x0, y0, z0, dt);
    r = Combat_CalcHitAngle(a, &x1, &y1, &z1);
    a->b6C1 = EnemyScr_Event2026(a, a->b6C1, Enemy_Get5B6b4(a), r, x1, y1, z1);
    F614(a) -= dt;
    if (F614(a) <= 0.0f) {
        if (Enemy_Get5B0b7(a)) {
            Enemy_ExecMoveCmd(a, 0);
        } else {
            Enemy_ExecMoveCmdInt(a, 0);
        }
        if (!Enemy_IsDead(a) && !(u8)busy) {
            Enemy_CopyVec660(a, (s8 *)a + 0x620);
            Enemy_CopyVec670(a, (s8 *)a + 0x630);
            B613(a) = 0xFA;
        }
        Enemy_UpdateMovement(a);
        F614(a) = u2f(B613(a)) / 10.0f;
    }
    if ((u8)Enemy_TurnTowardTarget(a, dt)) {
        m = Enemy_UpdateMovement(a);
        if (m == 1) {
            g(a, 1);
        } else if (m == 2) {
            g(a, 2);
        }
    }
}

void Enemy_InitState(Actor *a0) {
    S *p;
    u16 *r;
    u32 m;
    u32 n;
    u32 k;

    p = (S *)&a0->flags5B0;
    memset(p, 0, 0x160);
    Enemy_UpdateModelMatrix(a0);
    p->u.w.w0 = 0;
    p->u.w.w4 = 0;
    p->u.f.a.b0 = 0;
    p->u.f.a.b1 = 0;
    p->u.f.a.b2 = 0;
    p->u.f.a.b3 = 0;
    p->u.f.a.b7 = 0;
    p->u.f.b.b0 = 0;
    p->u.f.b.b1 = 0;
    p->u.f.b.b2 = 0;
    p->u.f.b.b3 = 0;
    p->u.f.b.b4 = 0;
    p->u.f.b.b5 = 0;
    p->u.f.b.b6 = 0;
    p->u.f.b.b7 = 0;
    p->u.f.c.b0 = 0;
    p->u.f.c.b1 = 0;
    p->u.f.c.b2 = 0;
    p->u.f.c.b3 = 0;
    p->u.f.c.b4 = 0;
    p->u.f.c.b6 = (Enemy_GetParamPtr290(a0)->x1C == 2) ? 3 : 0;
    p->u.f.d.b0 = 0;
    p->u.f.d.b2 = 0;
    p->u.f.d.b3 = 0;
    p->u.f.d.b4 = 0;
    p->u.f.d.b6 = 0;
    p->u.f.d.b7 = 0;
    p->u.f.e.b0 = 0;
    p->u.f.e.b1 = 0;
    p->u.f.e.b2 = 0;
    p->u.f.e.b3 = 0;
    p->u.f.e.b4 = 0;
    p->u.f.e.b5 = 1;
    p->u.f.e.b6 = 0;
    p->u.f.e.b7 = 0;
    p->u.f.f.b0 = 0;
    p->u.f.f.b4 = 0;
    p->u.f.f.b6 = 0;
    p->u.f.f.b7 = 0;
    p->u.f.g.b0 = 0;
    p->u.f.g.b1 = 0;
    p->u.f.g.b2 = 0;
    p->u.f.g.b3 = 0;
    p->u.f.g.b4 = 0;
    p->u.f.g.b5 = 0;
    p->u.f.h.b2 = 0;
    p->u.f.h.b3 = 0;
    p->u.f.h.b4 = 0;
    p->u.f.h.b5 = 0;
    p->u.f.h.b6 = 0;
    p->u.f.h.b7 = 0;
    p->x8[0] = 1.0f;
    p->x8[1] = 1.0f;
    p->x8[2] = 1.0f;
    p->x8[3] = 0.0f;
    p->x8[4] = 1.0f;
    p->x8[5] = 0.0f;
    p->x8[6] = 0.0f;
    p->x8[7] = 1.0f;
    p->x8[8] = 0.0f;
    p->x2C = Enemy_GetPositionPtr(a0)[1];
    p->x30[0] = 0;
    ((u8 *)&p->x4C)[0] = 0;
    p->x30[1] = 0;
    ((u8 *)&p->x4C)[1] = 0;
    p->x30[2] = 0;
    ((u8 *)&p->x4C)[2] = 0;
    p->x30[3] = 0;
    ((u8 *)&p->x4C)[3] = 0;
    p->x30[4] = 0;
    ((u8 *)&p->x4C)[4] = 0;
    p->x30[5] = 0;
    ((u8 *)&p->x4C)[5] = 0;
    p->x30[6] = 0;
    ((u8 *)&p->x4C)[6] = 0;
    p->x4C = 0;
    ((u8 *)&p->x4C)[7] = 0;
    p->x54 = 0;
    p->x58 = -1;
    p->x59 = -1;
    p->x5A = -1;
    p->x5B = 0;
    p->x60 = 0;
    p->x61 = 0;
    p->x62 = 2;
    p->x63 = 10;
    p->x64 = 0;
    Enemy_CopyPosition(a0, &p->x70[0]);
    Enemy_CopyRotation(a0, &p->x70[1]);
    Enemy_CopyPosition(a0, &p->x70[2]);
    Enemy_CopyRotation(a0, &p->x70[3]);
    Enemy_CopyPosition(a0, &p->x70[4]);
    Enemy_CopyRotation(a0, &p->x70[5]);
    Enemy_CopyPosition(a0, &p->x70[6]);
    Enemy_CopyRotation(a0, &p->x70[7]);
    p->xF0 = 0;
    p->xF4 = 0;
    p->xF8 = 0;
    p->xFC = 0;
    r = (u16 *)Enemy_GetParamPtr10(a0);
    p->x100 = r[0xFA];
    p->x102 = r[0xFB];
    p->x104 = 0;
    p->x106 = 0;
    p->x108 = 0;
    p->x109 = 0;
    p->x10A = 0;
    p->x10C = 0;
    p->x110 = 0xFF;
    p->x111 = 0;
    p->x120 = -1;
    p->x122 = -1;
    p->x124 = 0;
    p->x125 = 0;
    p->x126 = 0;
    Enemy_CopyPosition(a0, &p->x130[0]);
    Enemy_CopyPosition(a0, &p->x130[1]);
    Enemy_CopyPosition(a0, &p->x130[2]);
    m = Enemy_GetMaxHp(a0);
    m *= Enemy_GetParamByte6(a0);
    k = Rand_Range(100);
    n = k * m;
    Enemy_AddHp(a0, -(n / 10000));
    Enemy_Set5B1b3IfUnlocked(a0, 1);
    Enemy_Set5B4b3(a0, 1);
    Enemy_Set5C8(a0, 0.5f);
    Enemy_Set5C0(a0, 0.0f);
    if (a0->unk4A8 == 0) {
        a0->unk710 = enemy_ai_sbss_00201F10;
        enemy_ai_sbss_00201F10++;
    }
    EnemyScr_EventInit(a0);
}
