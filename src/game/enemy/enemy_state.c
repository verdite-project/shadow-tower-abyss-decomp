#include "m2c.h"
#include "game/enemy.h"
#include "game/data.h"
#include "game/ui.h"
#include "game/player.h"

typedef struct {
    u8 pad[0x120];
    Flags8 f;
} S2;

typedef struct {
    u8 pad[6];
    u16 h6;
} Hdr;

void EnemyScr_Event200E(Actor *, u8);

s32 Enemy_GetMotionId(void *arg0) {
    s8 **temp_v1;
    u16 new_var;
    s8 *var_v0;

    if (((u64)(((s64)(*((u8 *)(((s8 *)arg0) + 0x5A1)))) << 0x3C)) >> 0x3F) {
        return (((s32)(*((u16 *)(((s8 *)arg0) + 0x710)))) % 100) & 0xFF;
    }
    temp_v1 = *((s8 ***)(((s8 *)arg0) + 0x4A8));
    new_var = *((u16 *)(((s8 *)arg0) + 0x4AC));
    if (temp_v1 != 0) {
        if (1) {
        }
        var_v0 = (signed char *)((*((s32 *)(((s8 *)(*temp_v1)) + 0x13C))) +
                                 ((new_var & 0xFFFF) * 0x54));
    } else {
        var_v0 = 0;
    }
    if (var_v0 != 0) {
        return (((s32)(*((u16 *)(((s8 *)var_v0) + 0x1A)))) % 100) & 0xFF;
    }
    return (((s32)(*((u16 *)(((s8 *)arg0) + 0x710)))) % 100) & 0xFF;
}

s32 Enemy_GetTargetHandle(Actor *o) {
    s32 r;

    if (o->unk_5A1.f.b3) {
        r = o->unk_712;
    } else if (((Rec4 *)o->area)) {
        r = *((Rec4 *)o->area)->p;
    } else {
        r = 0;
    }
    return r;
}

s32 Ent_IsNull0(void *arg0_in) {
    u16 *arg0 = (u16 *)arg0_in;

    return *arg0 == 0;
}

u8 Enemy_IsBusy(Actor *o) {
    u8 r = 0;

    r |= ((Actor *)o)->body->ctl.base->unk_120.f.b0;
    r |= o->unk_5A1.f.b5;
    r |= o->unk_5B6.f.b3;
    return r;
}

/* Bitfield setter on an object's flag byte at 0x5A1. */

void Enemy_Set5A1b5(Actor *o, u8 v) {
    o->unk_5A1.f.b5 = v;
}

void Enemy_SetDeadFlag(Actor *o, u8 v) {
    o->body->ctl.base->unk_120.f.b1 = v;
}

s32 Enemy_IsDead(Actor *arg0) {
    return arg0->body->ctl.base->unk_120.b & 1;
}

s32 Enemy_Get6B9(Actor *arg0) {
    return arg0->unk_6B9;
}

void Enemy_IncCounter6B9(Actor *o) {
    o->unk_6B9++;
    if (o->unk_6B9 > 0x80) {
        o->unk_6B9 = 0x80;
    }
}

s32 Enemy_Get6B8(Actor *arg0) {
    return arg0->unk_6B8;
}

void Enemy_IncCounter6B8(Actor *o) {
    o->unk_6B8++;
    if (o->unk_6B8 > 0x80) {
        o->unk_6B8 = 0x80;
    }
}

void Enemy_Kill(Actor *a, s32 d) {
    Flags8 *f = &(*(S2 **)&a->body->ctl.base)->f;

    if (!f->f.b0) {
        f->f.b0 = 1;
        EnemyScr_Event2017OnDeath(a, d);
        if ((*(S2 **)&a->body->ctl.base)->f.f.b0) {
            if (!a->unk_5B3.f.b6) {
                Enemy_DropItems(a);
            }
            if (!a->unk_5B6.f.b1) {
                Player_AddBaseStats(a->def->reward.stats);
            }
        }
    }
}

f32 *Enemy_GetBoneMatrix(Actor *a, u8 i) {
    MdlInst *o = *a->body->inst;
    u8 *cur = (u8 *)((s32)o->datas + sfx_all_sbss_00201F2C * (o->boneCount * 0x140 + 0x200));
    u8 *oth = (u8 *)((s32)o->datas + !sfx_all_sbss_00201F2C * (o->boneCount * 0x140 + 0x200));

    return (s8 *)(oth + (a->part_defs[i]->unk_2A * 0x140 + cur)[0x331] * 0x140 + 0xF0);
}

void Enemy_LoadPartWrap(s32 arg0, u8 arg1) {
    Enemy_HidePart((void *)arg0, arg1);
}

static inline void upd5_Enemy_UpdatePartStat(ActorPart *e, s32 l1, s32 l2) {
    e->value = clamp(e->value - l1, l2);
}

void Enemy_UpdatePartStat(Actor *a, u8 k) {
    ActorPart *e;
    s32 m;
    s32 v;
    s32 mx;
    s32 j;

    j = k;
    e = &a->parts[k];
    e->unk_160.f.b0 = 0;
    e->unk_160.f.b2 = 0;
    m = a->part_defs[k]->value;
    upd5_Enemy_UpdatePartStat(&a->parts[k], m, m);
    e = (ActorPart *)((u8 *)a->parts + j * 0x170);
    mx = a->part_defs[k]->value;
    v = e->value + ((u32)(u16)m >> 1);
    if (v < 0) {
        v = 0;
    }
    if (mx < v) {
        v = mx;
    }
    e->value = v;
}

void Enemy_InitPart(Actor *o, u8 i) {
    Enemy_InitPartState(o, i);
    Enemy_ResetPartAnim(o, i);
    Enemy_UpdatePartStat(o, o->unk_9A[3][o->part_defs[i]->unk_2A]);
}

/* Enemy_BreakPart: matched. upd3 passes the limit twice through a 3-param inline (upd5_Enemy_BreakPart), which avoids CSE of tbl[k] with pp. */

static inline void upd(ActorPart *e, s32 lim) {
    e->value = clamp(e->value - lim, lim);
}

static inline void upd4(ActorPart *e, Actor *a, u8 k) {
    e->value = clamp(e->value - a->part_defs[k]->value, a->part_defs[k]->value);
}

static inline void upd5_Enemy_BreakPart(ActorPart *e, s32 l1, s32 l2) {
    e->value = clamp(e->value - l1, l2);
}

static inline void upd3(Actor *a, u8 k) {
    upd5_Enemy_BreakPart(&a->parts[k], a->part_defs[k]->value, a->part_defs[k]->value);
}

void Enemy_BreakPart(s8 *a_in, u8 idx, s32 flag) {
    Actor *a = (Actor *)a_in;
    u8 k;
    ActorPartDef *p;
    ActorPartDef **pp;
    ActorPart *e;
    u8 i;
    u8 *base;
    u8 *t;
    u8 m, n;
    s32 lim;
    s32 neg;
    u32 *f;
    Hdr *h;
    u8 *b0;
    u8 *b1;

    k = a->unk_9A[3][a->part_defs[idx]->unk_2A];
    p = a->part_defs[k];
    pp = &a->part_defs[k];
    e = &a->parts[k];
    a->unk_5B4.f.b7 = 1;
    e->unk_160.f.b0 = 1;
    e->unk_160.f.b2 = 1;
    base = a->body->ctl.frame + 0xC0;
    for (i = 1; i < (u32)a->unk_78 + 1; i++) {
        t = base + i * 0x140;
        m = a->unk_9A[0][t[0x130]];
        n = a->unk_9A[0][(base + t[0x131] * 0x140)[0x130]];
        if (n != 0xFF && m != 0xFF && a->parts[n].unk_160.f.b0) {
            e = &a->parts[m];
            e->unk_160.f.b0 = 1;
            e->unk_160.f.b2 = 1;
            upd(&a->parts[m], a->part_defs[m]->value);
        }
    }
    if (flag) {
        upd3(a, k);
        neg = -(*pp)->value;
        f = &a->body->unk_16C;
        {
            s32 v = *(u16 *)f + neg;
            s32 hi = a->def->unk_0;

            if (v < 0) {
                v = 0;
            }
            if (hi < v) {
                v = hi;
            }
            *f = (u16)v;
        }
        a->unk_6BA = neg;
        Enemy_HidePart(a, k);
        if ((*pp)->unk_2D.f.b1) {
            a->unk_5B0.f.b0 = 1;
            EnemyScr_Event2010(a);
        }
    } else {
        h = (Hdr *)*a->body->inst;
        b0 = (u8 *)((s32)h + 0x40) + sfx_all_sbss_00201F2C * (h->h6 * 0x140 + 0x200);
        b1 = (u8 *)((s32)h + 0x40) + !sfx_all_sbss_00201F2C * (h->h6 * 0x140 + 0x200);
        Hud_AddMarker(b1 + (b0 + (*pp)->unk_2A * 0x140)[0x331] * 0x140 + 0xF0, a->unk_609);
        if (p->unk_2D.f.b2) {
            Enemy_ScatterPart(a, k);
        } else {
            Enemy_HidePart(a, k);
        }
    }
    EnemyScr_Event200E(a, k);
}
