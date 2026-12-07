#include "game/effect.h"
#include "game/math.h"
#include "sdk/math.h"

void Fx_EvalEmitterCurves(FxSample *out, FxEmitter *emitter, f32 time) {
    FxMod *mods;
    f32 *keys;
    s32 loop;
    f32 len;

    mods = emitter->mods;
    keys = (f32 *)&mods[emitter->mod_count];
    keys = emitter->attack ? keys + 0x10 : keys;
    keys = emitter->events ? keys + 0x28 : keys;
    loop = (0.0f < emitter->life.v) ^ 1;
    len = 0.033333335f * (u32)emitter->period;
    if (emitter->curveMask & 1) {
        Fx_EvalCurve(time, &out->rate, &emitter->rate, mods, keys, loop, len);
    }

    if (emitter->curveMask & 2) {
        Fx_EvalCurveVec(time, &out->v[0], &emitter->start_pos, mods, keys, loop, len);
        out->v[0].w = 1.0f;
    }

    if (emitter->curveMask & 4) {
        Fx_EvalCurve(time, &out->values[0], &emitter->life, mods, keys, loop, len);
    }

    if (emitter->curveMask & 8) {
        Fx_EvalCurveVec(time, &out->v[1], &emitter->start_vel, mods, keys, loop, len);
    }

    if (emitter->curveMask & 0x10) {
        Fx_EvalCurve(time, &out->v[0].w, &emitter->spread, mods, keys, loop, len);
    }

    if (emitter->curveMask & 0x20) {
        Fx_EvalCurve(time, &out->values[1], &emitter->spread_exp, mods, keys, loop, len);
    }

    if (emitter->curveMask & 0x40) {
        Fx_EvalCurve(time, &out->values[2], &emitter->inherit_vel, mods, keys, loop, len);
    }
}

s32 Fx_SpawnBurst(FxParticle *parent, s32 n, FxInstance *inst, FxEmitter *emitter, FxSample *sample,
        FxNode *node, s32 node_idx) {
    u16 prev = 0xFFFF;
    s32 to_spawn = n;
    s32 left = 0;
    u16 cur;
    s32 off;
    u16 id;
    u16 next;

    if (n == 0) {
        return 0;
    }

    if (emitter->life.v == 0.0f && 0 < node->count) {
        return 0;
    }

    if (fx_free_count < n) {
        left = n - fx_free_count;
        n = fx_free_count;
    }

    if (Sfx_GetFreeSlots() < n) {
        left += n - Sfx_GetFreeSlots();
        to_spawn = Sfx_GetFreeSlots();
    }

    cur = node->head;
    while (cur != 0xFFFF) {
        if (fx_particles[cur].dead) {
            off = (u16)cur * sizeof(FxLink);
            next = ((FxLink *)((u8 *)fx_links + off))->sibling;
            if (prev != 0xFFFF) {
                fx_links[prev].sibling = next;
            } else {
                node->head = next;
            }

            ((FxLink *)((u8 *)fx_links + off))->sibling = 0xFFFF;
            cur = next;
        } else {
            prev = cur;
            cur = fx_links[cur].sibling;
        }
    }

    while (to_spawn != 0) {
        id = Fx_AllocParticle(node->head, emitter->draw.mode.depth_sort);
        if (id == 0xFFFF) {
            left = to_spawn;
            break;
        }

        if (Fx_SpawnParticle(id, node_idx, parent, inst, emitter, node, sample) == 0) {
            Fx_FreeParticle(node->head, id, emitter->draw.mode.depth_sort);
            left = to_spawn;
            break;
        }

        node->head = id;
        node->count++;
        fx_particles[id].active = 1;
        to_spawn--;
    }

    return left;
}

static inline void Fx_InterpCurveVec(
        Vec *out, FxCurveVec *curve, f32 *keys, f32 *pt, s32 loop, f32 len) {
    s32 n = curve->n;
    FxKeyVec *lo = (FxKeyVec *)&keys[curve->keys];
    FxKeyVec *hi = lo + n - 1;
    FxKeyVec *prev;
    f32 t;

    if (loop) {
        while (len < *pt) {
            *pt -= len;
        }
    }

    t = *pt;
    if (n == 0) {
        out->x = curve->v[0];
        out->y = curve->v[1];
        out->z = curve->v[2];
        out->w = 0.0f;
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
            f32 frac = (t - lo->t) / (hi->t - lo->t);

            out->x = lo->v[0] + frac * (hi->v[0] - lo->v[0]);
            out->y = lo->v[1] + frac * (hi->v[1] - lo->v[1]);
            out->z = lo->v[2] + frac * (hi->v[2] - lo->v[2]);
        }
    }
}

void Fx_EvalCurveVec(
        f32 t, Vec *out, FxCurveVec *curve, FxMod *mods, f32 *keys, s32 loop, f32 len) {
    Noise noise;
    f32 noise_out[4];
    s32 mod_idx;
    FxMod *mod;
    u8 seed;

    Fx_InterpCurveVec(out, curve, keys, &t, loop, len);
    mod_idx = curve->mod & 0xF;
    if (mod_idx != 0xF) {
        mod = &mods[mod_idx];
        seed = mod->f.random_seed ? (u8)Rand_Next() : mod->x0;
        noise.fbm = mod->f.fbm;
        noise.fade_ends = 0;
        noise.fade_in = 0.0f;
        noise.fade_out = 0.0f;
        noise.scale = mod->x4;
        noise.amp = mod->x8;
        noise.roughness = mod->xC;
        noise.base = mod->x10;
        if (mod->f.per_component) {
            noise.idx[0] = seed;
            noise.idx[1] = seed + 1;
            noise.idx[2] = seed + 2;
            if (mod->f.animated) {
                Noise_Eval(&noise, 3, noise_out, t + 0.033333335f * u2f(frame_counter), 0.0f,
                        1000000.0f);
            } else {
                Noise_Eval(&noise, 3, noise_out, t, 0.0f, 1000000.0f);
            }

            if (mod->f.absolute) {
                noise_out[0] = fabsf(noise_out[0]);
            }

            if (mod->f.multiply) {
                out->x *= noise_out[0];
                out->y *= noise_out[1];
                out->z *= noise_out[2];
            }

            if (mod->f.add) {
                out->x += noise_out[0];
                out->y += noise_out[1];
                out->z += noise_out[2];
            }
        } else {
            noise.idx[0] = seed;
            if (mod->f.animated) {
                Noise_Eval(&noise, 1, noise_out, t + 0.033333335f * u2f(frame_counter), 0.0f,
                        1000000.0f);
            } else {
                Noise_Eval(&noise, 1, noise_out, t, 0.0f, 1000000.0f);
            }

            if (mod->f.absolute) {
                noise_out[0] = fabsf(noise_out[0]);
                noise_out[1] = fabsf(noise_out[0]);
                noise_out[2] = fabsf(noise_out[0]);
            }

            if (mod->f.multiply) {
                out->x *= noise_out[0];
                out->y *= noise_out[0];
                out->z *= noise_out[0];
            }

            if (mod->f.add) {
                out->x += noise_out[0];
                out->y += noise_out[0];
                out->z += noise_out[0];
            }
        }
    }
}

static inline void Fx_InterpCurve(f32 *out, FxCurve *curve, f32 *keys, f32 *pt, s32 loop, f32 len) {
    s32 n = curve->n;
    FxKey *lo = (FxKey *)&keys[curve->keys];
    FxKey *hi = lo + n - 1;
    FxKey *prev;
    f32 t;

    if (loop) {
        while (len < *pt) {
            *pt -= len;
        }
    }

    t = *pt;
    if (n == 0) {
        *out = curve->v;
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
            f32 frac = (t - lo->t) / (hi->t - lo->t);

            *out = lo->v + frac * (hi->v - lo->v);
        }
    }
}

void Fx_EvalCurve(f32 t, f32 *out, FxCurve *curve, FxMod *mods, f32 *keys, s32 loop, f32 len) {
    f32 noise_out;
    Noise noise;
    s32 mod_idx;
    FxMod *mod;
    u8 seed;

    Fx_InterpCurve(out, curve, keys, &t, loop, len);
    mod_idx = curve->mod & 0xF;
    if (mod_idx != 0xF) {
        mod = &mods[mod_idx];
        seed = mod->x0;
        if (mod->f.per_component) {
            noise.idx[0] = seed;
            noise.idx[1] = seed + 1;
            noise.idx[2] = seed + 2;
            noise.idx[3] = seed + 3;
        } else {
            noise.idx[0] = seed;
            noise.idx[1] = seed;
            noise.idx[2] = seed;
            noise.idx[3] = seed;
        }

        noise.fbm = mod->f.fbm;
        noise.fade_ends = 0;
        noise.fade_in = 0.0f;
        noise.fade_out = 0.0f;
        noise.scale = mod->x4;
        noise.amp = mod->x8;
        noise.roughness = mod->xC;
        noise.base = mod->x10;
        if (mod->f.animated) {
            Noise_Eval(
                    &noise, 1, &noise_out, t + 0.033333335f * u2f(frame_counter), 0.0f, 1000000.0f);
        } else {
            Noise_Eval(&noise, 1, &noise_out, t, 0.0f, 1000000.0f);
        }

        if (mod->f.absolute) {
            noise_out = fabsf(noise_out);
        }

        if (mod->f.multiply) {
            *out *= noise_out;
        }

        if (mod->f.add) {
            *out += noise_out;
        }
    }
}
