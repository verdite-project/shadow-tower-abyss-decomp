#include "actor.h"
#include "common.h"
#include "m2c.h"
#include "game/enemy.h"
#include "game/map_object_records.h"
#include "sdk/math.h"

typedef struct {
    u8 pad[0x120];
    Flags8 x120;
} C_Enemy_UpdateBlend5CC;

typedef struct {
    u8 pad[0x190];
    C_Enemy_UpdateBlend5CC *x190;
} B_Enemy_UpdateBlend5CC;

typedef struct {
    u8 b : 7;
    u8 flag : 1;
} BF;

typedef struct {
    MapObjArea *tbl;
} Hdr;

extern u8 D_00222A53[];

void Enemy_UpdateBlend5CC(Actor *a, f32 d) {
    f32 v = a->unk5CC;

    if (((B_Enemy_UpdateBlend5CC *)a->unk518)->x190->x120.f.b1) {
        v += d;
        if (!(v < 1.0f)) {
            v = 1.0f;
        }
    } else if (!(v <= d)) {
        v -= d;
    } else {
        v = 0.0f;
    }
    a->unk5CC = v;
}

void Enemy_UpdateLerp(Actor *o, f32 f) {
    f32 b;
    f32 a;

    a = o->unk5B8;
    b = o->unk5BC;
    if (a != b) {
        if (a > b) {
            b += f / 0.5f;
            if (!(b <= a)) {
                b = a;
            }
        } else {
            b -= f / 0.5f;
            if (b < a) {
                b = a;
            }
        }
        o->unk5BC = b;
    }
}

void Enemy_UpdateTimer5C0(Actor *a, f32 dt) {
    f32 t;

    if (a->flags5B4.f.b3) {
        dt /= a->unk5C8;
        t = a->unk5C0;
        t += dt;
        if (t >= 1.0f) {
            t = 1.0f;
            a->flags5B4.f.b3 = 0;
        }
        a->unk5C0 = t;
    }
}

void Enemy_UpdateDeath(Actor *a, f32 dt) {
    f32 t;

    if (a->flags5B3.f.b3) {
        a->flags5B2.f.b3 = 1;
    }
    if (a->flags5B3.f.b2) {
        t = a->unk5C0;
        if (t > dt) {
            t = t - dt;
        } else {
            t = 0.0f;
        }
        a->unk5C0 = t;
        if (t == 0.0f && !a->flags5B3.f.b3) {
            EnemyScr_Event2022(a);
            a->flags5B3.f.b3 = 1;
        }
        a->flags5B4.f.b3 = 0;
    }
}

s32 Enemy_GetPart(Actor *arg0_in, u8 arg1_in) {
    void *arg0 = (void *)arg0_in;
    s32 arg1 = (s32)arg1_in;

    return M2C_FIELD(arg0, s32 *, 0x51C) + ((arg1 & 0xFF) * 0x170);
}

s32 Enemy_GetPartValue(Actor *s, u8 i) {
    return s->partDefi[i];
}

u8 Enemy_GetPartFlag(Actor *o, u8 i) {
    return o->x9A[3][o->partDefs[i]->x2A];
}

int *Enemy_GetModelData(Actor *h) {
    if (((int **)h->area)) {
        return (int *)((char *)*((int **)h->area) + 0x10);
    }
    return 0;
}

s32 Enemy_GetModelParam174(void *arg0) {
    void **temp_2;

    temp_2 = M2C_FIELD(arg0, void ***, 0x4A8);
    if (temp_2 != NULL) {
        return M2C_FIELD(*temp_2, s32 *, 0x174);
    }
    return 0;
}

f32 Enemy_GetParam298(Actor *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x4B0), f32 *, 0x298);
}

void Enemy_GetParamAngles(char *a0, f32 *a1, f32 *a2) {
    s8 *p = *(s8 **)(a0 + 0x4B0) + 0x270;

    if (a1) {
        *a1 = u2f(*(u16 *)(p + 0x10));
    }
    if (a2) {
        *a2 = cosf(PI * (u2f(*(u16 *)(p + 0x12)) / 180.0f));
    }
}

f32 Enemy_GetTurnRateRad(Actor *arg0) {
    return PI * (M2C_FIELD(M2C_FIELD(arg0, void **, 0x4B0), f32 *, 0x2A0) / 180.0f);
}

s32 Enemy_GetParamPtr290(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x4B0) + 0x290;
}

s32 Enemy_GetParamPtr270(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x4B0) + 0x270;
}

void Enemy_ScaleStats(s8 *obj, u16 *in, u16 *out) {
    f32 sx;
    f32 sy;
    u8 flag;
    u8 i;
    f32 one = 1.0f;
    u16 *p, *q;

    flag = ((BF *)(obj + 0x5B3))->flag;
    sx = 1.0f;
    sy = 1.0f;
    EnemyScr_Event200DGetStats(obj, NULL, NULL, &sx, &sy);
    for (i = 0; i < 4; i++) {
        u16 *p = &in[i];

        out[i] = (u32)(one * (sx * (f32)(u32)p[0]));
        if (flag) {
            out[i] += p[8];
        }
    }
    for (i = 4; i < 8; i++) {
        u16 *p = &in[i];

        out[i] = (u32)(one * (sy * (f32)(u32)p[0]));
        if (flag) {
            out[i] += p[8];
        }
    }
}

s32 Enemy_GetParamPtr210(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x4B0) + 0x210;
}

s32 Enemy_GetParamPtr10(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x4B0) + 0x10;
}

u8 Enemy_GetParamByte6(Actor *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x4B0), u8 *, 6);
}

f32 Enemy_PlayModelAnim(Actor *arg0, s32 arg1) {
    Mdl_GetMotionLength(
            *M2C_FIELD(M2C_FIELD(arg0, void **, 0x518), void ***, 0x18C), arg1 & 0xFFFF);
}

s32 Enemy_GetModelField8(Actor *arg0) {
    return M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x518), void **, 0x1A8), s32 *, 8);
}

s16 Enemy_GetPartAngle(Actor *o, u8 i) {
    s16 v;

    if (i == 0xFF) {
        return 0x40;
    }
    v = o->partDefs[i]->x24;
    if (v == -1) {
        return 0x40;
    }
    return v;
}

u16 Enemy_GetCurrentParamIdx(s8 *arg0) {
    u8 hi8;
    u8 flag;
    u8 lo;
    s32 hi;
    u16 idx;
    Hdr *pp;
    MapSpawn *q;

    flag = ((u64)((s64) * (u8 *)(arg0 + 0x5A1) << 0x3C) >> 0x3F);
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
    hi8 = hi;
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
    return lo + hi8 * 100;
}

u8 Ent_GetTypeByte(u16 *p) {
    return p ? *p : 0xFF;
}

u8 Enemy_Get60B(s8 *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x60B);
}

void Enemy_Set60B(s32 arg0, u8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x60B) = arg1;
}

s8 Enemy_Get609(s8 *arg0) {
    return M2C_FIELD(arg0, s8 *, 0x609);
}

s8 Enemy_Get60A(s8 *arg0) {
    return M2C_FIELD(arg0, s8 *, 0x60A);
}

void Enemy_Set60A(s8 *arg0, s32 arg1) {
    M2C_FIELD(arg0, s8 *, 0x60A) = arg1;
}

s8 Enemy_Get608(s8 *arg0) {
    return M2C_FIELD(arg0, s8 *, 0x608);
}

void Enemy_Set608(Actor *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x608) = arg1;
}

s32 Enemy_CanAct(Actor *arg0) {
    if (((u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B3) << 0x3C) >> 0x3F) != 0) {
        return 0;
    }
    if (((u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B2) << 0x3C) >> 0x3F) != 0) {
        return 0;
    }
    if (((u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B6) << 0x3A) >> 0x3F) != 0) {
        return 0;
    }
    if ((((u64)((s64)(*D_00222A53) << 0x3C) >> 0x3F) != 0) &&
            (M2C_FIELD(arg0, f32 *, 0x5D4) == 0.0f) &&
            (M2C_FIELD(M2C_FIELD(arg0, void **, 0x4B0), f32 *, 0x290) == 0.0f)) {
        return 0;
    }
    return 1;
}

void Enemy_SyncPosition(Actor *o) {
    if (o->c6 < 2) {
        if (o->flags5B2.f.b5) {
            o->unk5DC = ((Actor *)o)->body->ctl.body->pos.y;
        }
    } else {
        o->unk5DC = ((Actor *)o)->body->ctl.body->pos.y;
    }
}

f32 Enemy_GetHeightAboveFloor(Actor *arg0) {
    f32 var_f0;

    var_f0 = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x518), void **, 0x198), f32 *, 4) -
             M2C_FIELD(arg0, f32 *, 0x5DC);
    if (var_f0 < 0.0f) {
        var_f0 = 0.0f;
    }
    return var_f0;
}

void Enemy_SetPartValue(Actor *s, u8 i, s16 v) {
    s->unk6B4[i] = v;
}

u16 Enemy_GetSelPartValue(Actor *s) {
    return s->x6B4[s->flags5B0.f.b0];
}

void Enemy_Set5D8(Actor *arg0, f32 fparg0) {
    M2C_FIELD(arg0, f32 *, 0x5D8) = fparg0;
}

f32 Enemy_Get5CC(s8 *arg0) {
    return M2C_FIELD(arg0, f32 *, 0x5CC);
}

void Enemy_Set5C8(Actor *arg0, f32 fparg0) {
    M2C_FIELD(arg0, f32 *, 0x5C8) = fparg0;
}

f32 Enemy_Get5C4(Actor *arg0) {
    return M2C_FIELD(arg0, f32 *, 0x5C4);
}

void Enemy_Set5C0(Actor *arg0, f32 fparg0) {
    M2C_FIELD(arg0, f32 *, 0x5C0) = fparg0;
}

void Enemy_Set5B8(s32 arg0, f32 fparg0) {
    M2C_FIELD(arg0, f32 *, 0x5B8) = fparg0;
}

/* Bitfield setter on an object's flag byte at 0x5B4. */

void Enemy_Set5B4b6(Actor *o, u8 v) {
    o->flags5B4.f.b6 = v;
}

/* Bitfield setter on an object's flag byte at 0x5B4. */

void Enemy_Set5B4b5(Actor *o, u8 v) {
    o->flags5B4.f.b5 = v;
}

u64 Enemy_Get5B4b5(Actor *arg0) {
    return (u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B4) << 0x3A) >> 0x3F;
}

u64 Enemy_Get5B5b4w2(Actor *arg0) {
    return (u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B5) << 0x3A) >> 0x3E;
}

void Enemy_AddStatusFlags(Actor *s, u8 a) {
    s->f0 |= a;
    if (a) {
        s->e7 = 1;
    }
    if ((u8)a & 1) {
        s->f4 = 0;
    }
    if ((u8)a & 2) {
        s->f4 = 1;
    }
    if ((u8)a & 4) {
        s->f4 = 2;
    }
    if ((u8)a & 8) {
        s->f4 = 3;
    }
}

u8 Enemy_Get5B5mF(s8 *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x5B5) & 0xF;
}

/* Bitfield setter on an object's flag byte at 0x5B4. */

void Enemy_Set5B4b4(Actor *o, u8 v) {
    o->flags5B4.f.b4 = v;
}

u64 Enemy_Get5B4b4(s8 *arg0) {
    return (u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B4) << 0x3B) >> 0x3F;
}

/* Bitfield getters and setter on an object's flag bytes at 0x5B1 and 0x5B4. */

void Enemy_Set5B4b3(Actor *o, int v) {
    o->flags5B4.f.b3 = v;
}

/* Bitfield setter on an object's flag byte at 0x5B4. */

void Enemy_Set5B4b2(Actor *o, int v) {
    o->flags5B4.f.b2 = v;
}

u64 Enemy_Get5B4b2(s8 *arg0) {
    return (u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B4) << 0x3D) >> 0x3F;
}

/* Bitfield setter on an object's flag byte at 0x5B4. */

void Enemy_Set5B4b1(Actor *o, int v) {
    o->flags5B4.f.b1 = v;
}

/* Bitfield getters and setter on an object's flag bytes at 0x5B1 and 0x5B4. */

int Enemy_Get5B4b1(Actor *o) {
    return o->flags5B4.f.b1;
}

/* Bitfield setter on an object's flag byte at 0x5B4. */

void Enemy_Set5B4b0(Actor *o, int v) {
    o->flags5B4.f.b0 = v;
}

s32 Enemy_Get5B4m1(Actor *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x5B4) & 1;
}

/* Bitfield setter on an object's flag byte at 0x5B3. */

void Enemy_Set5B3b7(Actor *o, int v) {
    o->flags5B3.f.b7 = v;
}

/* Bitfield setter on an object's flag byte at 0x5B6. */

void Enemy_Set5B6b1(Actor *o, int v) {
    o->flags5B6.f.b1 = v;
}

/* Bitfield setter on an object's flag byte at 0x5B3. */

void Enemy_Set5B3b6(Actor *o, int v) {
    o->flags5B3.f.b6 = v;
}

/* Bitfield setter on an object's flag byte at 0x5B2. */

void Enemy_Set5B2b6w2(Actor *o, u8 v) {
    o->c6 = v;
}

u64 Enemy_Get5B2b6w2(Actor *arg0) {
    return (u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B2) << 0x38) >> 0x3E;
}

/* Bitfield setter on an object's flag byte at 0x5B2. */

void Enemy_Set5B2b5(Actor *o, int v) {
    o->flags5B2.f.b5 = v;
}

u64 Enemy_Get5B2b5(s8 *arg0) {
    return (u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B2) << 0x3A) >> 0x3F;
}

/* Bitfield setter on an object's flag byte at 0x5B2. */

void Enemy_Set5B2b4(Actor *o, int v) {
    o->flags5B2.f.b4 = v;
}

u64 Enemy_Get5B2b4(s8 *arg0) {
    return (u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B2) << 0x3B) >> 0x3F;
}

/* Bitfield setter on an object's flag byte at 0x5B3. */

void Enemy_Set5B3b3(Actor *o, int v) {
    o->flags5B3.f.b3 = v;
}

void Enemy_SetStateResetTimer(Actor *o, u8 v) {
    if (o->flags5B3.f.b2 != v) {
        o->flags5B3.f.b2 = v;
        o->unk5C0 = 1.0f;
    }
}

u64 Enemy_Get5B3b2(Actor *arg0) {
    return (u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B3) << 0x3D) >> 0x3F;
}

u64 Enemy_Get5B2b3(void *arg0) {
    return (u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B2) << 0x3C) >> 0x3F;
}

/* Bitfield setter on an object's flag byte at 0x5B2. */

void Enemy_Set5B2b2(Actor *o, u8 v) {
    o->flags5B2.f.b2 = v;
}

/* Bitfield setter on an object's flag byte at 0x5B2. */

void Enemy_Set5B2b1(Actor *o, u8 v) {
    o->flags5B2.f.b1 = v;
}

u64 Enemy_Get5B2b1(Actor *arg0) {
    return (u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B2) << 0x3E) >> 0x3F;
}

/* Bitfield setter on an object's flag byte at 0x5B2. */

void Enemy_Set5B2b0(Actor *o, u8 v) {
    o->flags5B2.f.b0 = v;
}

s32 Enemy_Get5B2m1(s8 *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x5B2) & 1;
}

/* Bitfield setter on an object's flag byte at 0x5B1. */

void Enemy_Set5B1b7(Actor *o, u8 v) {
    o->flags5B1.f.b7 = v;
}

u64 Enemy_Get5B1b7(Actor *arg0) {
    return (u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B1) << 0x38) >> 0x3F;
}

/* Bitfield setter on an object's flag byte at 0x5B1. */

void Enemy_Set5B1b6(Actor *o, u8 v) {
    o->flags5B1.f.b6 = v;
}

u64 Enemy_Get5B1b6(s8 *arg0) {
    return (u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B1) << 0x39) >> 0x3F;
}

/* Bitfield setter on an object's flag byte at 0x5B1. */

void Enemy_Set5B1b5(Actor *o, u8 v) {
    o->flags5B1.f.b5 = v;
}

u64 Enemy_Get5B1b5(Actor *arg0) {
    return (u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B1) << 0x3A) >> 0x3F;
}

/* Bitfield setter on an object's flag byte at 0x5B5. */

void Enemy_Set5B5b7(Actor *o, int v) {
    o->flags5B5.f.b7 = v;
}

u64 Enemy_Get5B5b7(Actor *arg0) {
    return (u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B5) << 0x38) >> 0x3F;
}

void Enemy_Set5B1b4IfUnlocked(Actor *o, int v) {
    if (!o->flags5B1.f.b5) {
        o->flags5B1.f.b4 = v;
    }
}

u64 Enemy_Get5B1b4(Actor *arg0) {
    return (u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B1) << 0x3B) >> 0x3F;
}

void Enemy_Set5B1b3IfUnlocked(Actor *o, int v) {
    if (!o->flags5B1.f.b5) {
        o->flags5B1.f.b3 = v;
    }
}

u64 Enemy_Get5B1b3(Actor *arg0) {
    return (u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B1) << 0x3C) >> 0x3F;
}

/* Bitfield setter on an object's flag byte at 0x5B1. */

void Enemy_Set5B1b2(Actor *o, int v) {
    o->flags5B1.f.b2 = v;
}

/* Bitfield getters and setter on an object's flag bytes at 0x5B1 and 0x5B4. */

int Enemy_Get5B1b2(Actor *o) {
    return o->flags5B1.f.b2;
}

/* Bitfield setter on an object's flag byte at 0x5B1. */

void Enemy_Set5B1b1(Actor *o, u8 v) {
    o->flags5B1.f.b1 = v;
}

u64 Enemy_Get5B1b1(s8 *arg0) {
    return (u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B1) << 0x3E) >> 0x3F;
}

/* Bitfield setter on an object's flag byte at 0x5B6. */

void Enemy_Set5B6b4(Actor *o, int v) {
    o->flags5B6.f.b4 = v;
}

u64 Enemy_Get5B6b4(void *arg0) {
    return (u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B6) << 0x3B) >> 0x3F;
}

/* Bitfield setter on an object's flag byte at 0x5B6. */

void Enemy_Set5B6b3(Actor *o, int v) {
    o->flags5B6.f.b3 = v;
}

u64 Enemy_Get5B6b3(Actor *arg0) {
    return (u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B6) << 0x3C) >> 0x3F;
}

/* Bitfield setter on an object's flag byte at 0x5B6. */

void Enemy_Set5B6b2(Actor *o, int v) {
    o->flags5B6.f.b2 = v;
}

u64 Enemy_Get5B6b2(s8 *arg0) {
    return (u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B6) << 0x3D) >> 0x3F;
}

/* Bitfield setter on an object's flag byte at 0x5B1. */

void Enemy_Set5B1b0(Actor *o, u8 v) {
    o->flags5B1.f.b0 = v;
}

s32 Enemy_Get5B1m1(s8 *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x5B1) & 1;
}

/* Bitfield setter on an object's flag byte at 0x5B0. */

void Enemy_Set5B0b7(Actor *o, u8 v) {
    o->flags5B0.f.b7 = v;
}

u64 Enemy_Get5B0b7(Actor *arg0) {
    return (u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B0) << 0x38) >> 0x3F;
}

/* Bitfield setter on an object's flag byte at 0x5B0. */

void Enemy_Set5B0b6(Actor *o, int v) {
    o->flags5B0.f.b6 = v;
}

u64 Enemy_Get5B0b6(void *arg0) {
    return (u64)((s64)M2C_FIELD(arg0, u8 *, 0x5B0) << 0x39) >> 0x3F;
}

void Enemy_SetMode(Actor *o, u8 v) {
    o->a3 = v;
    if (v < 4) {
        o->d4 = v;
    }
}

/* Bitfield setter on an object's flag byte at 0x5B0. */

void Enemy_Set5B0b2(Actor *o, u8 v) {
    o->flags5B0.f.b2 = v;
}

/* Bitfield setter on an object's flag byte at 0x5B0. */

void Enemy_Set5B0b1(Actor *o, u8 v) {
    o->flags5B0.f.b1 = v;
}

/* Bitfield setter on an object's flag byte at 0x5B0. */

void Enemy_Set5B0b0(Actor *o, u8 v) {
    o->flags5B0.f.b0 = v;
}

s32 Enemy_Get5B0m1(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x5B0) & 1;
}

u32 Enemy_GetPartFlagU(Actor *o, u8 i) {
    return o->partDefs[i]->x2D.f.b1;
}
