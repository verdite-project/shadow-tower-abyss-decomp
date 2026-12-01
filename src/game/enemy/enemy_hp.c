#include "game/save.h"
#include "actor.h"
#include "sdk/libvu0.h"
#include "game/enemy.h"
#include "game/player.h"

typedef struct {
    MapObjArea *tbl;
} Hdr;

typedef struct {
    u8 pad[0xBD];
    u8 xBD;
    u8 pad2[5];
    u8 xC3;
} Stat;

void Player_GetForwardVector(Vec *);

u16 Enemy_AddPartValue(Actor *a, u8 i, s32 d) {
    ActorPart *e = &a->parts[i];
    s32 v = e->value + d;
    s32 mx = a->partDefs[i]->value;

    if (v < 0) {
        v = 0;
    }
    if (mx < v) {
        v = mx;
    }
    e->value = v;
    return (u16)v;
}

u32 Enemy_GetHpPercent(s8 *a0) {
    f32 a = u2f(*(u16 *)(*(s8 **)(a0 + 0x518) + 0x16C));
    f32 b = u2f(**(u16 **)(a0 + 0x4B0));

    return 0.5f + 100.0f * (a / b);
}

u16 Enemy_GetMaxHp(Actor *arg0) {
    return *M2C_FIELD(arg0, u16 **, 0x4B0);
}

u16 Enemy_AddHp(s8 *a0, s32 v) {
    u16 *p;
    s32 n;
    s32 m;

    p = (u16 *)(*(s8 **)(a0 + 0x518) + 0x16C);
    n = *p + v;
    m = **(u16 **)(a0 + 0x4B0);
    if (n < 0) {
        n = 0;
    }
    if (m < n) {
        n = m;
    }
    *(u32 *)p = (u16)n;
    *(s16 *)(a0 + 0x6BA) = v;
    return n;
}

u16 Enemy_GetHp(Actor *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x518), u16 *, 0x16C);
}

void Enemy_UpdateParamFlags(s8 *arg0, u8 a1) {
    u8 flag;
    u8 lo;
    s32 hi;
    u16 idx;
    Hdr *pp;
    MapSpawn *q;

    flag = ((u64)((s64) * (u8 *)(arg0 + 0x5A1) << 0x3C) >> 0x3F);
    if (flag) {
        lo = *(u16 *)(arg0 + 0x710) % 100;
    } else {
        pp = *(Hdr **)(arg0 + 0x4A8);
        idx = *(u16 *)(arg0 + 0x4AC);
        q = pp ? &pp->tbl->spawns[idx] : NULL;
        if (q) {
            lo = q->target % 100;
        } else {
            lo = *(u16 *)(arg0 + 0x710) % 100;
        }
    }
    if (flag) {
        hi = *(u16 *)(arg0 + 0x712);
    } else {
        pp = *(Hdr **)(arg0 + 0x4A8);
        if (pp) {
            hi = *(s32 *)pp->tbl;
        } else {
            hi = 0;
        }
    }
    MapState_IncCounter(hi, lo);
    MapState_GetCounter(hi, lo);
    if (a1) {
        MapState_IncVisits(hi);
    }
}

u64 Enemy_Get5B6b5(void *arg0) {
    return (u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B6) << 0x3A) >> 0x3F;
}

/* Bitfield setter on an object's flag byte at 0x5B6. */

void Enemy_Set5B6b5(Actor *o, int v) {
    o->flags5B6.f.b5 = v;
}

s32 Enemy_CheckReachable(Actor *a) {
    f32 r;
    Vec p;
    Vec d;
    Vec e;

    if ((u8)(a->id == 0)) {
        return 0;
    }
    if ((a->flags5B3.b & 3) < 3) {
        return 0;
    }
    if (a->flags5B2.f.b2) {
        return 0;
    }
    if (a->flags5B2.f.b6 == 2) {
        return 0;
    }
    if (a->flags5B2.f.b6 == 1) {
        return 0;
    }
    if (a->flags5B2.f.b6 == 0 && !a->flags5B2.f.b5) {
        return 0;
    }
    if (a->body->ctl.base->x120 & 1) {
        return 0;
    }
    if (EnemyScr_Event2021(a)) {
        return 0;
    }
    if ((a->flags5B3.b & 3) == 3) {
        r = 1000.0f;
        if (a->area && *a->area) {
            r = 100.0f * u2f(((Stat *)(*a->area)->x158)->xC3);
        }
        Player_GetPos(&p);
        {
            f32 dy = p.y - ((Vec *)a->body->ctl.body)->y;

            if (dy < -r || !(dy <= r)) {
                return 1;
            }
        }
        r = 4000.0f;
        if (a->area && *a->area) {
            r = 100.0f * u2f(((Stat *)(*a->area)->x158)->xBD);
        }
        Player_GetForwardVector(&d);
        sceVu0ScaleVector(&d, &d, 0.5f * r);
        sceVu0AddVector(&d, &d, &p);
        sceVu0SubVector(&e, &a->body->ctl.body->pos, &d);
        if (!(sceVu0InnerProduct(&e, &e) <= r * r)) {
            return 1;
        }
    }
    return 0;
}

u8 Enemy_GetCollider(Actor *a0, s32 arg1, s32 *arg2, s32 *arg3) {
    u8 r = 0;
    s8 *p;

    if (a0->unk81 == 0) {
        *arg2 = 0;
        *arg3 = 0;
        return r;
    }
    p = a0->x51C + a0->unk82[arg1 & 0xFF] * 0x170;
    *arg2 = (s32)(p + 0x90);
    *arg3 = (s32)(p + 0x80);
    if (!(((u8 *)p)[0x160] & 1)) {
        r = 1;
    }
    return r;
}

u8 Enemy_Get81(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x81);
}
