#include "game/fx.h"
#include "actor.h"
#include "sdk/libvu0.h"

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
} B8;

typedef struct {
    u8 pad0[4];
    u8 x4;
    u8 x5;
    u8 x6;
    B8 x7;
} Rec;

typedef struct {
    f32 f0;
    u8 pad4[8];
    union {
        s32 w;
        struct {
            B8 c;
            B8 d;
        } b;
    } u;
} Ent;

typedef struct {
    u16 x0;
    u16 x2;
    u8 pad4[0x24];
} E2;

void Fx_GetWorldMatrix(FxParticle *, Mtx *);
void Attack_HandleSfxEvent(FxParticle *, u8, E2 *, Mtx *, Actor *, s32, s32);
s32 Rand_Next(void);

static inline u8 flags(Ent *e) {
    u8 r = 0;

    if (e->u.w == 0) {
        return 0;
    }
    if (e->u.b.c.b0) {
        r |= 1;
    }
    if (e->u.b.c.b1) {
        r |= 2;
    }
    if (e->u.b.c.b2) {
        r |= 4;
    }
    if (e->u.b.c.b3) {
        r |= 8;
    }
    return r;
}

s32 Attack_SpawnHitEffect(FxParticle *o, Actor *a, s32 a2, Vec *pos, s32 mode) {
    Ent *found[4];
    Mtx M;
    Mtx M2;
    Ent **pp;
    s32 res;
    E2 *q;
    Ent *e;
    Rec *rec;
    s32 k;
    s32 j;
    s32 i;
    s32 any;
    u8 m;
    s32 mask;
    s32 n4;

    res = 0;
    rec = ((Rec **)(*(s8 **)((s32)o + 0x90) + 0x210))[*(u16 *)((s32)o + 0x94)];
    e = (Ent *)(rec->x6 * 12 + (rec->x5 * 4 + ((s32)((u8 *)(rec->x4 * 20) + (s32)rec))) + 0x108);
    any = 0;
    mask = 0;
    if (a->id == 0) {
        mask |= 1;
    } else {
        mask |= 6;
    }
    if (a->def->move.unk_1D.b2) {
        mask |= 8;
    }
    pp = found;
    for (i = 0; i < 4; i++, e++) {
        m = flags(e);
        pp[i] = 0;
        if (m & mask) {
            res = 1;
            if (e->u.b.d.b3 == 0) {
                if (mode == 2) {
                    pp[i] = e;
                    any = res;
                }
            } else {
                pp[i] = e;
                any = res;
            }
        }
    }
    if (!any) {
        return res;
    }
    {
        s32 k2;
        E2 *q2;
        Ent **p2;
        s32 j2;
        Rec *r2;

        p2 = pp;
        for (j2 = 0; j2 < 4; j2++, p2++) {
            if (*p2) {
                r2 = (Rec *)*(s8 **)((s32)o + 0x90);
                r2 = *(Rec **)((s32)r2 + (*(u16 *)((s32)o + 0x94) << 2) + 0x210);
                q2 = (E2 *)((r2->x7.b1 ? 4 : 0) * 16 +
                            (r2->x6 * 12 + (r2->x5 * 4 + ((s32)((u8 *)(r2->x4 * 20) + (s32)r2)))) +
                            0x108);
                Fx_GetWorldMatrix(o, &M);
                sceVu0CopyVector(&M.m[3], pos);
                M.m[3].w = 1.0f;
                for (k2 = 0; k2 < 4; k2++, q2++) {
                    if (q2->x2 == j2) {
                        Attack_HandleSfxEvent(o, 4, q2, &M, a, 0, a2);
                    }
                }
            }
        }
    }
    if (mode == 2) {
        res = 0;
        for (j = 0; j < 4; j++, pp++) {
            Ent *f = *pp;

            if (!(f != 0) == 0) {
                if (f->f0 == 0.0f) {
                    break;
                }
                /* One || expression: its short-circuit branch is what goes
                 * straight to the loop exit, and the second compare keeps
                 * its local `bc1t .+2`. Two statements (res = a; if (res)
                 * break; res = b;) send the second bc1t to the exit. */
                res = 100.0f <= f->f0 ||
                      100.0f * (1.5259022e-05f * (f32)((u32)Rand_Next() & 0xFFFF)) < f->f0;
                break;
            }
        }
        rec = ((Rec **)(*(s8 **)((s32)o + 0x90) + 0x210))[*(u16 *)((s32)o + 0x94)];
        n4 = rec->x7.b1 ? 4 : 0;
        n4 <<= 4;
        n4 += rec->x6 * 12 + (rec->x5 * 4 + ((s32)((u8 *)(rec->x4 * 20) + (s32)rec)));
        q = (E2 *)(n4 + 0x108);
        Fx_GetWorldMatrix(o, &M2);
        sceVu0CopyVector(&M2.m[3], pos);
        M2.m[3].w = 1.0f;
        for (k = 0; k < 4; k++, q++) {
            if (q->x2 == j) {
                Attack_HandleSfxEvent(o, res ? 5 : 6, q, &M2, a, 0, a2);
            }
        }
    }
    return res;
}
