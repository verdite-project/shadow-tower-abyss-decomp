#include "m2c.h"
#include "game/enemy.h"
#include "game/data.h"
#include "game/ui.h"
#include "game/player.h"

typedef struct {
    u8 pad[0x120];
    Flags8 f;
} S2;

/* a view of ActorPartDef, not merged */
typedef struct {
    u8 pad[0x20];
    u16 x20;
    u8 pad22[8];
    u8 x2A;
    u8 pad2B[2];
    Flags8 x2D;
} Part_Enemy_BreakPart;

/* a view of ActorPart, not merged */
typedef struct {
    u8 pad[0x15C];
    u16 x15C;
    u8 pad15E[2];
    Flags8 x160;
    u8 pad161[0xF];
} Ent_Enemy_BreakPart;

/* a view of ActorBody, not merged */
typedef struct {
    u8 pad[0xB0];
    s32 **xB0;
    u8 padB4[0xB8];
    u32 x16C;
    u8 pad170[0x3C];
    u8 *x1AC;
} Sub;

typedef struct {
    u8 pad[6];
    u16 h6;
} Hdr;

/* a view of Actor, not merged */
typedef struct {
    u8 pad[0x78];
    u32 x78;
    u8 pad7C[0x1E];
    u8 x9A[0x416];
    u16 *x4B0;
    Part_Enemy_BreakPart *tbl[0x19];
    Sub *x518;
    Ent_Enemy_BreakPart *x51C;
    u8 pad520[0x90];
    Flags8 f5B0;
    u8 pad5B1[3];
    Flags8 f5B4;
    u8 pad5B5[0x54];
    s8 x609;
    u8 pad60A[0xB0];
    s16 x6BA;
} A_Enemy_BreakPart;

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

    if (o->flags5A1.f.b3) {
        r = o->unk712;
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

    r |= ((Actor *)o)->body->ctl.base->m0;
    r |= o->flags5A1.f.b5;
    r |= o->flags5B6.f.b3;
    return r;
}

/* Bitfield setter on an object's flag byte at 0x5A1. */

void Enemy_Set5A1b5(Actor *o, u8 v) {
    o->flags5A1.f.b5 = v;
}

void Enemy_SetDeadFlag(Actor *o, u8 v) {
    o->body->ctl.base->m1 = v;
}

s32 Enemy_IsDead(Actor *arg0) {
    return M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x518), void **, 0x190), u8 *, 0x120) & 1;
}

s32 Enemy_Get6B9(Actor *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x6B9);
}

void Enemy_IncCounter6B9(Actor *o) {
    o->unk6B9++;
    if (o->unk6B9 > 0x80) {
        o->unk6B9 = 0x80;
    }
}

s32 Enemy_Get6B8(Actor *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x6B8);
}

void Enemy_IncCounter6B8(Actor *o) {
    o->unk6B8++;
    if (o->unk6B8 > 0x80) {
        o->unk6B8 = 0x80;
    }
}

void Enemy_Kill(Actor *a, s32 d) {
    Flags8 *f = &(*(S2 **)&a->body->ctl.base)->f;

    if (!f->f.b0) {
        f->f.b0 = 1;
        EnemyScr_Event2017OnDeath(a, d);
        if ((*(S2 **)&a->body->ctl.base)->f.f.b0) {
            if (!a->flags5B3.f.b6) {
                Enemy_DropItems(a);
            }
            if (!a->flags5B6.f.b1) {
                Player_AddBaseStats(a->unk4B0 + 0x250);
            }
        }
    }
}

f32 *Enemy_GetBoneMatrix(Actor *a, u8 i) {
    MdlInst *o = *a->body->inst;
    u8 *cur = (u8 *)((s32)o->datas + sfx_all_sbss_00201F2C * (o->boneCount * 0x140 + 0x200));
    u8 *oth = (u8 *)((s32)o->datas + !sfx_all_sbss_00201F2C * (o->boneCount * 0x140 + 0x200));

    return (s8 *)(oth + (a->partDefs[i]->x2A * 0x140 + cur)[0x331] * 0x140 + 0xF0);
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
    e->x160.f.b0 = 0;
    e->x160.f.b2 = 0;
    m = a->partDefs[k]->value;
    upd5_Enemy_UpdatePartStat(&a->parts[k], m, m);
    e = (ActorPart *)((u8 *)a->parts + j * 0x170);
    mx = a->partDefs[k]->value;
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
    Enemy_UpdatePartStat(o, o->x9A[3][o->partDefs[i]->x2A]);
}

/* Enemy_BreakPart: matched. upd3 passes the limit twice through a 3-param inline (upd5_Enemy_BreakPart), which avoids CSE of tbl[k] with pp. */

static inline void upd(ActorPart *e, s32 lim) {
    e->value = clamp(e->value - lim, lim);
}

static inline void upd4(ActorPart *e, Actor *a, u8 k) {
    e->value = clamp(e->value - a->partDefs[k]->value, a->partDefs[k]->value);
}

static inline void upd5_Enemy_BreakPart(ActorPart *e, s32 l1, s32 l2) {
    e->value = clamp(e->value - l1, l2);
}

static inline void upd3(A_Enemy_BreakPart *a, u8 k) {
    upd5_Enemy_BreakPart(&a->x51C[k], a->tbl[k]->x20, a->tbl[k]->x20);
}

void Enemy_BreakPart(s8 *a_in, u8 idx, s32 flag) {
    A_Enemy_BreakPart *a = (A_Enemy_BreakPart *)a_in;
    u8 k;
    Part_Enemy_BreakPart *p;
    Part_Enemy_BreakPart **pp;
    Ent_Enemy_BreakPart *e;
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

    k = a->x9A[0x300 + a->tbl[idx]->x2A];
    p = a->tbl[k];
    pp = &a->tbl[k];
    e = &a->x51C[k];
    a->f5B4.f.b7 = 1;
    e->x160.f.b0 = 1;
    e->x160.f.b2 = 1;
    base = a->x518->x1AC + 0xC0;
    for (i = 1; i < a->x78 + 1; i++) {
        t = base + i * 0x140;
        m = a->x9A[t[0x130]];
        n = a->x9A[(base + t[0x131] * 0x140)[0x130]];
        if (n != 0xFF && m != 0xFF && a->x51C[n].x160.f.b0) {
            e = &a->x51C[m];
            e->x160.f.b0 = 1;
            e->x160.f.b2 = 1;
            upd(&a->x51C[m], a->tbl[m]->x20);
        }
    }
    if (flag) {
        upd3(a, k);
        neg = -(*pp)->x20;
        f = &a->x518->x16C;
        {
            s32 v = *(u16 *)f + neg;
            s32 hi = *a->x4B0;

            if (v < 0) {
                v = 0;
            }
            if (hi < v) {
                v = hi;
            }
            *f = (u16)v;
        }
        a->x6BA = neg;
        Enemy_HidePart(a, k);
        if ((*pp)->x2D.f.b1) {
            a->f5B0.f.b0 = 1;
            EnemyScr_Event2010(a);
        }
    } else {
        h = (Hdr *)*a->x518->xB0;
        b0 = (u8 *)((s32)h + 0x40) + sfx_all_sbss_00201F2C * (h->h6 * 0x140 + 0x200);
        b1 = (u8 *)((s32)h + 0x40) + !sfx_all_sbss_00201F2C * (h->h6 * 0x140 + 0x200);
        Hud_AddMarker(b1 + (b0 + (*pp)->x2A * 0x140)[0x331] * 0x140 + 0xF0, a->x609);
        if (p->x2D.f.b2) {
            Enemy_ScatterPart(a, k);
        } else {
            Enemy_HidePart(a, k);
        }
    }
    EnemyScr_Event200E(a, k);
}
