#include "m2c.h"
#include "game/effect.h"
#include "game/math.h"
#include "sdk/math.h"

typedef struct {
    f32 t;
    f32 v[3];
} Key_Fx_EvalCurveVec;

typedef struct {
    f32 t;
    f32 v;
} Key_Fx_EvalCurve;

extern FxParticle *sfx_system_sbss_00201FC0;
extern FxLink *sfx_system_sbss_00201FD4;
extern u16 sfx_system_sbss_00201FD8;
extern u32 game_main_sbss_00201E94;

void Fx_EvalCurveVec(f32 t, Word1a *out, FxCurveVec *h, FxMod *mods, s32 *keys, s32 loop, f32 len);
void Fx_EvalCurve(f32 t, f32 *out, FxCurve *h, FxMod *mods, s32 *keys, s32 loop, f32 len);
s32 Rand_Next(void);

void Fx_EvalTrackB(s8 *a0, FxEmitter *a1, f32 f) {
    s8 *base;
    s8 *p;
    s32 flag;
    f32 t;

    base = (s8 *)a1->mods;
    p = base + a1->x4 * 0x14;
    p = a1->b1 ? p + 0x40 : p;
    p = a1->b2 ? p + 0xA0 : p;
    flag = (0.0f < a1->rate.v) ^ 1;
    t = 0.033333335f * (u32)a1->period;
    if (a1->curveMask & 1) {
        Fx_EvalCurve(f, (void *)(a0 + 0x20), (void *)(&a1->x2C), base, p, flag, t);
    }
    if (a1->curveMask & 2) {
        Fx_EvalCurveVec(f, (void *)(a0), (void *)(&a1->x34), base, p, flag, t);
        *(f32 *)(a0 + 0xC) = 1.0f;
    }
    if (a1->curveMask & 4) {
        Fx_EvalCurve(f, (void *)(a0 + 0x24), (void *)(&a1->rate.v), base, p, flag, t);
    }
    if (a1->curveMask & 8) {
        Fx_EvalCurveVec(f, (void *)(a0 + 0x10), (void *)(&a1->x4C), base, p, flag, t);
    }
    if (a1->curveMask & 0x10) {
        Fx_EvalCurve(f, (void *)(a0 + 0xC), (void *)(&a1->x5C), base, p, flag, t);
    }
    if (a1->curveMask & 0x20) {
        Fx_EvalCurve(f, (void *)(a0 + 0x28), (void *)(&a1->x64), base, p, flag, t);
    }
    if (a1->curveMask & 0x40) {
        Fx_EvalCurve(f, (void *)(a0 + 0x2C), (void *)(&a1->x6C), base, p, flag, t);
    }
}

s32 Fx_SpawnBurst(s32 p0, s32 n, s32 p2, FxEmitter *a, s32 p4, FxNode *h, s32 p6) {
    u16 prev = 0xFFFF;
    s32 m = n;
    s32 rest = 0;
    u16 k;
    s32 o;
    u16 id;
    u16 nx;

    if (n == 0) {
        return 0;
    }
    if (a->rate.v == 0.0f && 0 < h->count) {
        return 0;
    }
    if (sfx_system_sbss_00201FD8 < n) {
        rest = n - sfx_system_sbss_00201FD8;
        n = sfx_system_sbss_00201FD8;
    }
    if (Sfx_GetFreeSlots() < n) {
        rest += n - Sfx_GetFreeSlots();
        m = Sfx_GetFreeSlots();
    }
    k = h->head;
    while (k != 0xFFFF) {
        if (sfx_system_sbss_00201FC0[k].dead) {
            o = (u16)k * sizeof(FxLink);
            nx = ((FxLink *)((u8 *)sfx_system_sbss_00201FD4 + o))->sibling;
            if (prev != 0xFFFF) {
                sfx_system_sbss_00201FD4[prev].sibling = nx;
            } else {
                h->head = nx;
            }
            ((FxLink *)((u8 *)sfx_system_sbss_00201FD4 + o))->sibling = 0xFFFF;
            k = nx;
        } else {
            prev = k;
            k = sfx_system_sbss_00201FD4[k].sibling;
        }
    }
    while (m != 0) {
        id = Sfx_ListAlloc(h->head, a->x14b4);
        if (id == 0xFFFF) {
            rest = m;
            break;
        }
        if (Fx_SpawnParticle(id, p6, (FxParticle *)(p0), (FxInstance *)(p2), (FxEmitter *)(a),
                    (FxNode *)(h), (FxSample *)(p4)) == 0) {
            Sfx_ListInsert(h->head, id, a->x14b4);
            rest = m;
            break;
        }
        h->head = id;
        h->count++;
        sfx_system_sbss_00201FC0[id].active = 1;
        m--;
    }
    return rest;
}

static inline void interp_Fx_EvalCurveVec(
        Word1a *out, FxCurveVec *h, s32 *keys, f32 *pt, s32 loop, f32 len) {
    s32 n = h->n;
    Key_Fx_EvalCurveVec *lo = (Key_Fx_EvalCurveVec *)&keys[h->keys];
    Key_Fx_EvalCurveVec *hi = lo + n - 1;
    Key_Fx_EvalCurveVec *prev;
    f32 t;

    if (loop) {
        while (len < *pt) {
            *pt -= len;
        }
    }
    t = *pt;
    if (n == 0) {
        out->x = h->v[0];
        out->y = h->v[1];
        out->z = h->v[2];
        out->w = 0;
    } else {
        if (t < lo->t) {
            hi = lo;
        } else if (hi->t < t) {
            lo = hi;
        } else {
            do {
                prev = lo;
                lo++;
                if (t < lo->t) {
                    hi = lo;
                    lo = prev;
                    break;
                }
            } while (lo != hi);
        }
        if (lo->t == hi->t) {
            out->x = lo->v[0];
            out->y = lo->v[1];
            out->z = lo->v[2];
        } else {
            f32 r = (t - lo->t) / (hi->t - lo->t);

            out->x = lo->v[0] + r * (hi->v[0] - lo->v[0]);
            out->y = lo->v[1] + r * (hi->v[1] - lo->v[1]);
            out->z = lo->v[2] + r * (hi->v[2] - lo->v[2]);
        }
    }
}

void Fx_EvalCurveVec(f32 t, Word1a *out, FxCurveVec *h, FxMod *mods, s32 *keys, s32 loop, f32 len) {
    Noise p;
    f32 res[4];
    s32 idx;
    FxMod *m;
    u8 b;

    interp_Fx_EvalCurveVec(out, h, keys, &t, loop, len);
    idx = h->mod & 0xF;
    if (idx != 0xF) {
        m = &mods[idx];
        b = m->f.b3 ? (u8)Rand_Next() : m->x0;
        p.f4 = m->f.b0;
        p.f5 = 0;
        p.w1 = 0.0f;
        p.w2 = 0.0f;
        p.scale = m->x4;
        p.amp = m->x8;
        p.f1C = m->xC;
        p.base = m->x10;
        if (m->f.b1) {
            p.idx[0] = b;
            p.idx[1] = b + 1;
            p.idx[2] = b + 2;
            if (m->f.b2) {
                Noise_Eval(&p, 3, res, t + 0.033333335f * u2f(game_main_sbss_00201E94), 0.0f,
                        1000000.0f);
            } else {
                Noise_Eval(&p, 3, res, t, 0.0f, 1000000.0f);
            }
            if (m->f.b4) {
                res[0] = fabsf(res[0]);
            }
            if (m->f.b5) {
                out->x *= res[0];
                out->y *= res[1];
                out->z *= res[2];
            }
            if (m->f.b6) {
                out->x += res[0];
                out->y += res[1];
                out->z += res[2];
            }
        } else {
            p.idx[0] = b;
            if (m->f.b2) {
                Noise_Eval(&p, 1, res, t + 0.033333335f * u2f(game_main_sbss_00201E94), 0.0f,
                        1000000.0f);
            } else {
                Noise_Eval(&p, 1, res, t, 0.0f, 1000000.0f);
            }
            if (m->f.b4) {
                res[0] = fabsf(res[0]);
                res[1] = fabsf(res[0]);
                res[2] = fabsf(res[0]);
            }
            if (m->f.b5) {
                out->x *= res[0];
                out->y *= res[0];
                out->z *= res[0];
            }
            if (m->f.b6) {
                out->x += res[0];
                out->y += res[0];
                out->z += res[0];
            }
        }
    }
}

static inline void interp_Fx_EvalCurve(
        f32 *out, FxCurve *h, s32 *keys, f32 *pt, s32 loop, f32 len) {
    s32 n = h->n;
    Key_Fx_EvalCurve *lo = (Key_Fx_EvalCurve *)&keys[h->keys];
    Key_Fx_EvalCurve *hi = lo + n - 1;
    Key_Fx_EvalCurve *prev;
    f32 t;

    if (loop) {
        while (len < *pt) {
            *pt -= len;
        }
    }
    t = *pt;
    if (n == 0) {
        *out = h->v;
    } else {
        if (t < lo->t) {
            hi = lo;
        } else if (hi->t < t) {
            lo = hi;
        } else {
            do {
                prev = lo;
                lo++;
                if (t < lo->t) {
                    hi = lo;
                    lo = prev;
                    break;
                }
            } while (lo != hi);
        }
        if (lo->t == hi->t) {
            *out = lo->v;
        } else {
            f32 r = (t - lo->t) / (hi->t - lo->t);

            *out = lo->v + r * (hi->v - lo->v);
        }
    }
}

void Fx_EvalCurve(f32 t, f32 *out, FxCurve *h, FxMod *mods, s32 *keys, s32 loop, f32 len) {
    f32 res;
    Noise p;
    Key_Fx_EvalCurve *lo;
    Key_Fx_EvalCurve *hi;
    Key_Fx_EvalCurve *prev;
    s32 n;
    s32 idx;
    FxMod *m;
    u8 b;

    interp_Fx_EvalCurve(out, h, keys, &t, loop, len);
    idx = h->mod & 0xF;
    if (idx != 0xF) {
        m = &mods[idx];
        b = m->x0;
        if (m->f.b1) {
            p.idx[0] = b;
            p.idx[1] = b + 1;
            p.idx[2] = b + 2;
            p.idx[3] = b + 3;
        } else {
            p.idx[0] = b;
            p.idx[1] = b;
            p.idx[2] = b;
            p.idx[3] = b;
        }
        p.f4 = m->f.b0;
        p.f5 = 0;
        p.w1 = 0.0f;
        p.w2 = 0.0f;
        p.scale = m->x4;
        p.amp = m->x8;
        p.f1C = m->xC;
        p.base = m->x10;
        if (m->f.b2) {
            Noise_Eval(
                    &p, 1, &res, t + 0.033333335f * u2f(game_main_sbss_00201E94), 0.0f, 1000000.0f);
        } else {
            Noise_Eval(&p, 1, &res, t, 0.0f, 1000000.0f);
        }
        if (m->f.b4) {
            res = fabsf(res);
        }
        if (m->f.b5) {
            *out *= res;
        }
        if (m->f.b6) {
            *out += res;
        }
    }
}
