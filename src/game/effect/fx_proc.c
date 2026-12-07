#include "game/effect.h"
#include "game/map_object.h"
#include "game/gfx.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/map.h"
#include "game/player.h"

FxProcFlags fx_proc_flags[] = { { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 },
    { 0 }, { 0 }, { 0 }, { 0 }, { 1 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 },
    { 0 }, { 0 }, { 0 }, { 0 }, { 3 }, { 3 }, { 0 }, { 0 }, { 0 }, { 0 } };

FxProc fx_proc_table[] = { { FxProc_ClearState, FxProc_NopC, FxProc_NopA },
    { FxProc_ClearState, FxProc_NopB, FxProc_NopA },
    { FxProc_InitSeekCone, FxProc_SeekEnemyInCone, FxProc_NopA },
    { FxProc_InitHomeOnPlayer, FxProc_HomeOnPlayer, FxProc_NopA },
    { FxProc_PlaceAtBestTarget, FxProc_NopC, FxProc_NopA },
    { FxProc_InitOnGround, FxProc_FollowGround, FxProc_NopA },
    { FxProc_PlaceAtEnemyOnGround, FxProc_NopC, FxProc_NopA },
    { FxProc_RandomJitter, FxProc_NopC, FxProc_NopA },
    { FxProc_InitFadeByDistance, FxProc_FadeByDistance, FxProc_NopA },
    { FxProc_RandomWander, FxProc_NopC, FxProc_NopA },
    { FxProc_InitAttachRotated, FxProc_AttachRotated, FxProc_NopA },
    { FxProc_FindGround, FxProc_SpawnOnLanding, FxProc_NopA },
    { FxProc_InitHomeOnEnemy, FxProc_HomeOnEnemy, FxProc_NopA },
    { FxProc_InitBeam, FxProc_UpdateBeam, FxProc_ReleaseChild },
    { FxProc_PlaceAheadOfPlayer, FxProc_NopC, FxProc_NopA },
    { FxProc_RandomRingPos, FxProc_NopC, FxProc_NopA },
    { FxProc_InitAtNearestEnemy, FxProc_FollowPlayer, FxProc_NopA },
    { FxProc_InitLight, FxProc_UpdateLight, FxProc_StopLight },
    { FxProc_ClearState, FxProc_SplashDamage, FxProc_NopA },
    { FxProc_PlaceAroundPlayer, FxProc_NopC, FxProc_NopA },
    { FxProc_DeflectOntoGround, FxProc_DropToGround, FxProc_NopA },
    { FxProc_InitAreaDamage, FxProc_AreaDamageWrap, FxProc_NopA },
    { FxProc_ClearState, FxProc_FireAtTarget, FxProc_NopA },
    { FxProc_InitChase, FxProc_ChaseEnemy, FxProc_NopA },
    { FxProc_ClearState, FxProc_SpawnEffectDelayed, FxProc_NopA },
    { FxProc_AimAtEnemyById, FxProc_NopC, FxProc_NopA },
    { FxProc_InitTumble, FxProc_Tumble, FxProc_NopA },
    { Proj_InitHoming, Proj_UpdateHoming, Proj_ReleaseEffect },
    { Proj_InitAttachToBone, Proj_AttachToBone, FxProc_NopA } };

Vec fx_tumble_gravity = { 0.0f, 980.0f };

void FxProc_Tumble(FxParticle *part, f32 dt) {
    Vec dir;
    Vec lift;
    Vec gravity_step;
    Vec gravity;
    Vec move_step;
    Mtx rot;
    f32 speed;
    f32 yaw_rate;
    f32 dot;
    f32 len;
    f32 sign;
    f32 pitch_rate;
    f32 lift_k;
    f32 level_rate;
    f32 yaw;
    f32 pitch;
    f32 pitch_k;
    f32 level_k;

    speed = sqrtf(sceVu0InnerProduct(&part->vel, &part->vel));
    /* volatile: retail reads it from memory each time it is named, in source order. */
    pitch_k = 0.0125663718f * *(volatile f32 *)&part->work.z;
    level_k = 18.849556f * *(volatile f32 *)&part->work.y;
    lift_k = part->work.x;
    sceVu0Normalize(&dir, &part->vel);
    gravity = fx_tumble_gravity;
    sceVu0ScaleVector(&gravity_step, &gravity, dt);
    len = speed + sqrtf(sceVu0InnerProduct(&gravity_step, &gravity_step));
    dot = sceVu0InnerProduct(&dir, &part->m.m[1]);
    sign = (0.0f < dot) ? 1.0f : -1.0f;
    sceVu0ScaleVector(&lift, &part->m.m[1], -1.0f * sign * (lift_k * (len * fabsf(dot))));
    len = speed + sqrtf(sceVu0InnerProduct(&gravity_step, &gravity_step));
    dot = sceVu0InnerProduct(&dir, &part->m.m[2]);
    sign = (0.0f < dot) ? 1.0f : -1.0f;
    pitch_rate = sign * (len * pitch_k);
    dot = sceVu0InnerProduct(&axis_y, &part->m.m[1]);
    sign = (0.0f < dot) ? -1.0f : 1.0f;
    level_rate = sign * (level_k * fabsf(dot));
    sceVu0AddVector(&part->vel, &part->vel, &gravity_step);
    sceVu0AddVector(&part->vel, &part->vel, &lift);
    sceVu0ScaleVector(&move_step, &part->vel, dt);
    sceVu0AddVector(&part->pos, &move_step, &part->pos);
    yaw_rate = 0.0f;
    yaw = yaw_rate * dt;
    sceVu0RotMatrixY(&rot, &mtx_identity, WRAP(yaw));
    sceVu0MulMatrix(&part->m, &part->m, &rot);
    pitch = pitch_rate + level_rate;
    sceVu0RotMatrixX(&rot, &mtx_identity, WRAP(pitch * dt));
    sceVu0MulMatrix(&part->m, &part->m, &rot);
    sceVu0RotMatrixZ(&rot, &mtx_identity, WRAP(yaw));
    sceVu0MulMatrix(&part->m, &part->m, &rot);
}

#define RND() (RAND16_UNIT * (f32)(u32)(Rand_Next() & 0xFFFF))

void FxProc_InitTumble(FxParticle *part) {
    f32 spread;
    f32 mean;

    spread = part->param_vec.x;
    mean = part->params[0];
    part->work.x = mean + mean * (-spread + (spread + spread) * RND());
    spread = part->param_vec.y;
    mean = part->params[1];
    part->work.y = mean + mean * (-spread + (spread + spread) * RND());
    spread = part->param_vec.z;
    mean = part->params[2];
    part->work.z = mean + mean * (-spread + (spread + spread) * RND());
    if (part->params[3] == 1.0f) {
        sceVu0RotMatrixX(&part->m, &mtx_identity, WRAP(TWO_PI * RND()));
        sceVu0RotMatrixY(&part->m, &part->m, WRAP(TWO_PI * RND()));
        sceVu0ScaleVector(
                &part->vel, &part->m.m[2], sqrtf(sceVu0InnerProduct(&part->vel, &part->vel)));
    }
}

void FxProc_AimAtEnemyById(FxParticle *part) {
    Vec dir;
    Vec from;
    Vec target;
    Mtx mtx;
    s32 it;
    u16 actor_id;
    Actor *actor;

    it = 0;
    actor_id = (u32)part->params[0];
    do {
        actor = ActorList_Next(&it);
    } while (actor != NULL && actor->id != actor_id);

    if (actor != NULL) {
        part->work.z = Enemy_GetAreaSpawnId(actor);
    } else {
        part->work.z = 0.0f;
    }

    sceVu0AddVector(&target, actor != NULL ? &actor->body->m.m[3] : &vec_origin, &part->param_vec);
    if (part->local) {
        Fx_GetWorldMatrix(part, &mtx);
        sceVu0CopyVector(&from, &mtx.m[3]);
    } else {
        sceVu0CopyVector(&from, &part->pos);
    }

    sceVu0SubVector(&dir, &target, &from);
    Mtx_LookDir(&part->m, dir.x, dir.y, dir.z);
}

void FxProc_SpawnEffectDelayed(FxParticle *part, f32 dt) {
    Mtx mtx;
    s32 spawn;
    FxEmitter *emitter;
    s32 fx_id;
    FxInstance *inst;

    spawn = 0;
    /* volatile: retail reads it from memory each time it is named, in source order. */
    if (0.0f != part->params[0] && (*(FxInstance *volatile *)&part->inst)->enabled) {
        if (0.0f == part->time) {
            if (part->params[1]) {
                emitter = part->inst->emitters[part->node];
                {
                    f32 delay = part->params[1] * (RAND16_UNIT * (f32)(u32)(Rand_Next() & 0xFFFF));

                    part->work.x = 0.033333335f * (delay * (f32)(u32)emitter->period);
                }
                part->work.y = 0.0f;
            } else {
                spawn = 1;
            }
        }

        if (part->params[1] && !part->work.y && part->work.x < part->time) {
            spawn = 1;
            part->work.y = 1.0f;
        }

        if (spawn != 0) {
            fx_id = part->params[2];
            if (Sfx_IsLoaded(fx_id) != 0) {
                inst = Sfx_Spawn(fx_id, 0, 0, 0);
                Fx_GetWorldMatrix(part, &mtx);
                Sfx_SetMatrixOrAim(inst, &mtx);
            }
        }
    }
}

static inline Actor *FxProc_FindEnemyInline(u16 id) {
    s32 it = 0;
    Actor *actor;

    for (actor = ActorList_Next(&it); actor; actor = ActorList_Next(&it)) {
        if (actor->id != 0 && (u16)Enemy_GetAreaSpawnId(actor) == id) {
            return actor;
        }
    }

    return 0;
}

static inline f32 FxProc_WrapAngle(f32 a) {
    f32 bias;
    f32 offset;
    f32 remainder;

    if (PI + a < 0.0f) {
        bias = TWO_PI;
    } else {
        bias = 0.0f;
    }

    offset = PI + (f32)a;
    remainder = offset - (TWO_PI * (s32)(INV_TWO_PI * offset));

    return (remainder + bias) - PI;
}

static inline void FxProc_OrbitPoint(Vec *out, f32 t, Actor *actor, FxParticle *part) {
    Mtx rot;
    f32 angle = PI * t;

    out->y = 100.0f * CosTable_Lookup(angle);
    out->z = 0.0f;
    out->w = 1.0f;
    sceVu0RotMatrixY(&rot, &mtx_identity, FxProc_WrapAngle(angle));
    sceVu0ApplyMatrix(out, &rot, out);
    sceVu0AddVector(out, Enemy_GetBodyPosPtr(actor), out);
    out->y += part->param_vec.y;
    out->w = 1.0f;
}

static inline s32 FxProc_PlayerAreaLoaded(void) {
    return player_map_area && *player_map_area;
}

void FxProc_ChaseEnemy(FxParticle *part, f32 dt) {
    FxProcState state;
    u16 target;
    Actor *actor;
    s32 done;
    s32 phase;
    f32 step;
    f32 radius;
    f32 wait;
    f32 t;
    Vec goal;
    Vec delta;

    state.w = part->state.w;
    target = (u32)part->work.z;
    if (target) {
        actor = FxProc_FindEnemyInline(target);
    } else {
        actor = 0;
    }

    if (actor == 0) {
        part->life = (f32)(u32)(part->b1 = 0);

        return;
    }

    phase = state.chase.phase;
    switch (phase) {
    case 0:
        part->vel.x = 0.0f;
        part->vel.y = -100.0f;
        part->vel.z = 0.0f;
        part->vel.w = 0.0f;
        done = 2.0f < part->work.y;
        if (done) {
            sceVu0CopyVector(&part->vel, &vec_zero);
        }

        break;
    case 1:
    case 2:
    case 3:
    case 4:
        step = part->params[0];
        radius = part->params[2];
        wait = part->params[3];
        t = part->work.y;
        switch (phase) {
        case 0:
        case 1:
        case 2:
            goal.x = radius;
            FxProc_OrbitPoint(&goal, t, actor, part);
            break;
        case 3:
            goal.x = 2.0f * radius;
            FxProc_OrbitPoint(&goal, t, actor, part);
            break;
        case 4:
            sceVu0CopyVector(&goal, Enemy_GetBodyPosPtr(actor));
            break;
        }

        step *= dt;
        sceVu0SubVector(&delta, &goal, &part->pos);
        if (step < sqrtf(sceVu0InnerProduct(&delta, &delta))) {
            sceVu0Normalize(&delta, &delta);
            sceVu0ScaleVector(&delta, &delta, step);
        }

        sceVu0AddVector(&part->pos, &part->pos, &delta);
        sceVu0CopyVector(&part->vel, &vec_zero);
        if (phase == 1) {
            done = Vec_Distance(&goal, &part->pos) < 300.0f;
        }

        if (phase == 2) {
            done = wait < part->work.y;
        }

        if (phase == 3) {
            done = 1.8f * radius < Vec_Distance(Enemy_GetBodyPosPtr(actor), &part->pos);
        }

        if (phase == 4) {
            done = Vec_Distance(Enemy_GetBodyPosPtr(actor), &part->pos) < 100.0f;
            if (done) {
                EnemyScr_Notify(
                        actor, (u8)(FxProc_PlayerAreaLoaded() ? (*player_map_area)->id : 0), 3, 0);
                part->life = (f32)(u32)(part->b1 = 0);
            }
        }

        break;
    }

    if (done) {
        state.chase.phase += 1;
        part->work.y = 0.0f;
    } else {
        part->work.y += dt;
    }

    part->state.w = state.w;
}

const f32 fx_seek_range[] = { 100000.0f, 0.0f };

/* The compiler runtime's double add, called directly; no header declares it. */
f64 dpadd(f64, f64);

void FxProc_InitChase(FxParticle *part) {
    s32 it;
    u16 *actor;

    part->state.w = 0;
    part->life = 600.0f;
    sceVu0CopyVector(&part->vel, &vec_zero);
    it = 0;
    do {
        actor = (u16 *)ActorList_Next(&it);
    } while (actor != NULL && *actor != 0x3C);

    if (actor != NULL) {
        part->work.z = Enemy_GetAreaSpawnId((Actor *)actor);

        return;
    }

    part->work.z = 0.0f;
}

void FxProc_FireAtTarget(FxParticle *part, f32 dt) {
    Vec from;
    Vec to;
    Vec hit_pos;
    Mtx mtx;
    Vec wall_hit;
    s32 hit_part;
    FxEmitter *emitter;
    FxMod *mods;
    u8 *keys;
    f32 radius;
    Actor *actor;
    s32 hit;
    s32 fx_id;
    FxInstance *inst;

    emitter = part->inst->emitters[part->node];
    mods = emitter->mods;
    keys = (u8 *)((s32 *)&mods[emitter->mod_count] + emitter->x5) + emitter->x6 * 12;
    keys = emitter->attack ? keys + 0x40 : keys;
    keys = emitter->events ? keys + 0xA0 : keys;
    from.x = 0.0f;
    from.y = emitter->scale.v[1];
    from.w = 1.0f;
    from.z = 0.0f;
    Fx_EvalCurveVec(part->time, &to, &emitter->scale, NULL, (f32 *)keys, emitter->loop,
            0.033333335f * u2f(emitter->period));
    to.w = 1.0f;
    to.x = 0.0f;
    to.z = 0.0f;
    Fx_GetWorldMatrix(part, &mtx);
    sceVu0ApplyMatrix(&from, &mtx, &from);
    sceVu0ApplyMatrix(&to, &mtx, &to);
    radius = part->params[0];
    for (actor = ActorList_FirstActive(); actor != NULL; actor = ActorList_NextActive()) {
        if (actor->id && Proj_FindTarget(&from, &to, actor, &hit_part, &hit_pos, radius)) {
            hit = 1;
            goto found;
        }
    }

    hit_part = 0;
    actor = NULL;
    hit = 0;
found:
    if (hit) {
        Proj_SpawnAttack(part->inst, actor, (u8)hit_part, part->params[1]);
        part->life = u2f(part->b1 = 0);
        fx_id = part->params[3];
        if (fx_id) {
            inst = Sfx_Spawn(fx_id, 0, 0, 0);
            if (inst) {
                Sfx_SetPosition(inst, &hit_pos);
            }
        }
    } else if (Map_LineTest(&part->pos, &to, 3, 6, 0, &wall_hit)) {
        inst = Sfx_Spawn(part->params[2], 0, 0, 0);
        if (inst) {
            Sfx_SetPosition(inst, &wall_hit);
        }

        part->life = u2f(part->b1 = 0);
    }
}

void FxProc_AreaDamage(FxParticle *part, f32 dt) {
    f32 timer;
    s32 it;
    Vec pos;
    u16 hit_copy[8];
    Attack attack;
    u16 hit_list[8];
    Mtx mtx;
    u16 target;
    s32 first;
    s32 i;
    MapObjState *state;
    s32 j;
    MapObjArea *area;
    Attack *hit;
    MapObjArea ***slot;
    Actor *actor;

    it = 0;
    actor = ActorList_Next(&it);
    if (part->local) {
        Fx_GetWorldMatrix(part, &mtx);
        sceVu0CopyVector(&pos, &mtx.m[3]);
    } else {
        sceVu0CopyVector(&pos, &part->pos);
    }

    memcpy(&timer, &part->state.timer, 4);
    first = (timer == 0.0f);
    timer += dt;
    if (part->param_vec.x <= timer) {
        timer = 0.0f;
    }

    memcpy(&part->state.timer, &timer, 4);
    if (!first) {
        return;
    }

    {
        if (part->params[1] == 2.0f) {
            for (i = 0, slot = map_areas; i < 2; i++, slot++) {
                if (*slot != 0 && ((area = **slot)->flags.f.active)) {
                    for (j = 0; j < area->entry_count; j++) {
                        state = &area->states[j];
                        if (!state->status) {
                            if (Vec_Distance(&state->transform.m[3], &pos) < part->params[0]) {
                                MapObj_Trigger(area->id, j);
                            }
                        }
                    }
                }
            }
        }

        if (part->params[1] == 2.0f) {
            return;
        }

        {
            while (actor) {
                if (actor->id == 0 && part->params[1] == 1.0f) {
                    goto next;
                }

                if (actor->id != 0 && part->params[1] == 0.0f) {
                    goto next;
                }

                if (Enemy_IsBusy(actor)) {
                    goto next;
                }

                if (part->params[3] == 0.0f) {
                    target = Enemy_GetAreaSpawnId(actor);
                    sceVu0CopyVector((Vec *)hit_copy, &part->work);
                    for (j = 0; j < 8; j++) {
                        if (target == hit_copy[j]) {
                            target = 0xFFFF;
                            break;
                        }
                    }

                    if (target == 0xFFFF) {
                        goto next;
                    }
                }

                if (Vec_Distance((actor ? &actor->body->m.m[3] : &vec_origin), &pos) <
                        part->params[0]) {
                    if (part->inst->has_attack) {
                        hit = &part->inst->attack;
                    } else {
                        area = (MapObjArea *)EnemyType_Get(part->params[2]);
                        memset(&attack, 0, sizeof(attack));
                        if (area) {
                            attack.hit.head = ((EnemyType *)area)->hit.head;
                            attack.hit.tail = ((EnemyType *)area)->hit.tail;
                            attack.flags = ((EnemyType *)area)->flags;
                            attack.magic = 1;
                        }

                        hit = &attack;
                    }

                    Combat_ProcessHitWrap(Sfx_GetOwner(part->inst), hit, actor, 0);
                    target = Enemy_GetAreaSpawnId(actor);
                    sceVu0CopyVector((Vec *)hit_list, &part->work);
                    for (j = 0; j < 8; j++) {
                        if (hit_list[j] == 0xFFFF || target == hit_list[j]) {
                            hit_list[j] = target;
                            break;
                        }
                    }

                    sceVu0CopyVector(&part->work, (Vec *)hit_list);
                }

next:
                actor = ActorList_Next(&it);
            }
        }
    }
}

void FxProc_AreaDamageWrap(FxParticle *part, f32 dt) {
    FxProc_AreaDamage(part, dt);
}

void FxProc_InitAreaDamage(FxParticle *part) {
    u16 ids[8];

    sceVu0CopyVector((Vec *)ids, &part->work);
    ids[7] = 0xFFFF;
    ids[6] = 0xFFFF;
    ids[5] = 0xFFFF;
    ids[4] = 0xFFFF;
    ids[3] = 0xFFFF;
    ids[2] = 0xFFFF;
    ids[1] = 0xFFFF;
    ids[0] = 0xFFFF;
    sceVu0CopyVector(&part->work, (Vec *)ids);
    part->state.w = 0;
}

void FxProc_DropToGround(FxParticle *part, f32 dt) {
    Vec ground;
    Vec from;
    Vec to;
    f32 speed;
    f32 ratio;
    f32 reach;

    if (5.0f < part->work.x) {
        part->work.x = 0;
    } else {
        part->work.x = part->work.x + 1.0f;

        return;
    }

    reach = 1000.0f;
    from.x = part->pos.x;
    from.y = part->pos.y - reach;
    from.z = part->pos.z;
    to.x = part->pos.x;
    to.y = part->pos.y + reach;
    to.z = part->pos.z;
    to.w = 1.0f;
    from.w = 1.0f;
    if (Map_LineTest(&from, &to, 3, 4, 1, &ground)) {
        sceVu0CopyVector(&part->pos, &ground);
        speed = sqrtf(sceVu0InnerProduct(&part->vel, &part->vel));
        part->vel.y = 0;
        ratio = speed / sqrtf(sceVu0InnerProduct(&part->vel, &part->vel));
        part->vel.x *= ratio;
        part->vel.z *= ratio;
    } else {
        part->life = (f32)(u32)(part->b1 = 0);
    }
}

static inline f32 FxProc_Jitter(f32 range) {
    f32 t = 0.5f - RAND16_UNIT * (f32)(u32)(Rand_Next() & 0xFFFF);

    return t * range;
}

void FxProc_DeflectOntoGround(FxParticle *part) {
    Mtx rot;
    Vec ground;
    Vec from;
    Vec to;
    f32 pitch;
    f32 yaw;
    f32 reach;

    pitch = 0.0f;
    if (part->param_vec.x != pitch) {
        pitch = DEG_TO_RAD * part->param_vec.x;
    }

    pitch = FxProc_Jitter(pitch);
    yaw = 0.0f;
    yaw = (part->param_vec.y != yaw) ? DEG_TO_RAD * part->param_vec.y : yaw;
    yaw = FxProc_Jitter(yaw);
    part->work.x = 0;
    sceVu0RotMatrixY(&rot, &mtx_identity, WRAP(yaw));
    sceVu0RotMatrixX(&rot, &rot, WRAP(pitch));
    Mtx_RotateToward(&part->m, part->vel.x, part->vel.z);
    sceVu0MulMatrix(&part->m, &part->m, &rot);
    sceVu0ScaleVector(&part->vel, &part->m.m[2], sqrtf(sceVu0InnerProduct(&part->vel, &part->vel)));
    reach = 1000.0f;
    from.x = part->pos.x;
    from.y = part->pos.y - reach;
    from.z = part->pos.z;
    to.x = part->pos.x;
    to.y = part->pos.y + reach;
    to.z = part->pos.z;
    to.w = 1.0f;
    from.w = 1.0f;
    if (Map_LineTest(&from, &to, 3, 4, 1, &ground)) {
        sceVu0CopyVector(&part->pos, &ground);
    } else {
        part->life = (f32)(u32)(part->b1 = 0);
    }
}

static inline f32 FxProc_DegToRad(f32 a) {
    return a ? DEG_TO_RAD * a : 0.0f;
}

static inline s32 FxProc_PlayerHasBody(void) {
    return player_actor != NULL && player_actor->body != NULL;
}

void FxProc_PlaceAroundPlayer(FxParticle *part) {
    f32 height;
    f32 yaw;
    f32 radius;
    f32 y_range;
    f32 angle;
    FxInstance *inst;
    Vec to_player;
    Vec dir;
    Vec offset;

    height = part->params[0];
    yaw = part->params[1];
    radius = part->param_vec.x;
    y_range = part->param_vec.y;
    angle = TWO_PI * (RAND16_UNIT * (f32)(u32)(Rand_Next() & 0xFFFF));
    radius *= RAND16_UNIT * (f32)(u32)(Rand_Next() & 0xFFFF);
    offset.x = radius * cosf(angle);
    offset.z = radius * sinf(angle);
    offset.y = y_range * (1.0f - 2.0f * (RAND16_UNIT * (f32)(u32)(Rand_Next() & 0xFFFF)));
    offset.w = 0.0f;
    sceVu0AddVector(&part->pos, &part->pos, &offset);
    inst = part->inst;
    sceVu0SubVector(&to_player, FxProc_PlayerHasBody() ? &player_actor->body->ctl.pos : &vec_origin,
            &inst->m.m[3]);
    sceVu0AddVector(&part->pos, &part->pos, &to_player);
    part->pos.w = 1.0f;
    part->pos.y += height;
    Actor_GetDirNormalized(player_actor, &dir);
    part->pos.x += dir.x * part->params[2];
    part->pos.z += dir.z * part->params[2];
    if (yaw < 0.0f) {
        Actor_GetYawPitch(player_actor, &yaw, NULL);
        sceVu0RotMatrixY(&part->m, &mtx_identity, WRAP(yaw));
    } else {
        sceVu0RotMatrixY(&part->m, &mtx_identity, WRAP(FxProc_DegToRad(yaw)));
    }
}

#define POS(p) ((p) ? &(p)->body->m.m[3].x : &vec_origin.x)

void FxProc_SplashDamage(FxParticle *part, f32 dt) {
    f32 *pos_b;
    s32 it;
    Actor *actor;
    u32 fx_id;
    s32 hit;
    s32 in_height;
    f32 *pos;
    f64 dz_sq;
    FxInstance *inst;

    if (part->state.w == 0) {
        it = 0;
        actor = ActorList_Next(&it);
        fx_id = (u32)part->params[0];
        while (actor) {
            hit = 0;
            if (actor->id != 0 && !Enemy_IsBusy(actor)) {
                pos = POS(actor);
                pos_b = POS(actor);
                dz_sq = pow(pos[2] - part->pos.z, 2.0);
                hit += sqrtf(dpadd(pow(pos_b[0] - part->pos.x, 2.0), dz_sq)) < part->param_vec.x;
                in_height = 0;
                if (part->pos.y + part->param_vec.y <= POS(actor)[1] &&
                        POS(actor)[1] <= part->pos.y + part->param_vec.z) {
                    in_height = 1;
                }

                hit *= in_height;
                if (hit) {
                    if (fx_id && (inst = Sfx_Spawn(fx_id, 0, 0, 0))) {
                        Sfx_SetPosition(inst, actor ? &actor->body->m.m[3] : &vec_origin);
                    }

                    Proj_SpawnAttack(part->inst, actor, 0, (u16)(s32)part->params[1]);
                }
            }

            actor = ActorList_Next(&it);
        }

        part->state.w = 1;
    }
}

void FxProc_StopLight(FxParticle *part) {
    if ((s32)part->work.x != -1) {
        GlowFx_Stop(part->params[2], (s32)part->work.x);
    }
}

void FxProc_UpdateLight(FxParticle *part, f32 dt) {
    Vec pos;
    Mtx mtx;

    if (part->inst->enabled) {
        if ((s32)part->work.x == -1) {
            part->work.x = GlowFx_Start();
        }
    } else {
        if ((s32)part->work.x != -1) {
            GlowFx_Stop(part->params[2], (s32)part->work.x);
            part->work.x = -1.0f;
        }
    }

    if ((s32)part->work.x != -1) {
        if (part->local) {
            Fx_GetWorldMatrix(part, &mtx);
            sceVu0CopyVector(&pos, &mtx.m[3]);
        } else {
            sceVu0CopyVector(&pos, &part->pos);
        }

        GlowFx_SetParams(
                (s32)part->work.x, &pos, &part->param_vec, part->params[0], part->params[1]);
    }
}

void FxProc_InitLight(FxParticle *part) {
    Vec pos;
    Mtx mtx;

    part->param_vec.w = 0.0f;
    part->work.x = -1.0f;
    if (part->inst->enabled) {
        if ((s32)part->work.x == -1) {
            part->work.x = GlowFx_Start();
        }
    } else {
        if ((s32)part->work.x != -1) {
            GlowFx_Stop(part->params[2], part->work.x);
            part->work.x = -1.0f;
        }
    }

    if ((s32)part->work.x != -1) {
        if (part->local) {
            Fx_GetWorldMatrix(part, &mtx);
            sceVu0CopyVector(&pos, &mtx.m[3]);
        } else {
            sceVu0CopyVector(&pos, &part->pos);
        }

        GlowFx_SetParams(part->work.x, &pos, &part->param_vec, part->params[0], part->params[1]);
    }
}

void FxProc_FollowPlayer(FxParticle *part, f32 dt) {
    s32 mode;

    if (0.0f != part->params[0]) {
        f32 size = part->work.x;

        part->scale.z = size;
        part->scale.y = size;
        part->scale.x = size;
        part->scale.w = 1.0f;
    }

    mode = part->params[1];
    if (mode == 1) {
        Vec *src;

        if (player_actor) {
            src = Player_GetPosition();
        } else {
            src = &vec_origin;
        }

        sceVu0CopyVector(&part->pos, src);
    }
}

void FxProc_InitAtNearestEnemy(FxParticle *part) {
    Actor *actor;
    s32 scaled;
    Vec pos;
    Rec40a mtx;
    f32 size;

    scaled = 1;
    if (part->params[0] == 0.0f) {
        scaled = 0;
    }

    if ((s32)part->params[1] == 0) {
        if (part->local) {
            Fx_GetWorldMatrix(part, (Mtx *)&mtx);
            sceVu0CopyVector(&pos, &mtx.vec);
        } else {
            sceVu0CopyVector(&pos, &part->pos);
        }

        actor = Proj_FindNearestEnemy(&pos, 1000.0f);
    } else {
        actor = player_actor;
    }

    if (actor == NULL) {
        part->life = (f32)(u32)(part->b1 = 0);
        part->inst->enabled = 0;

        return;
    }

    if (actor->id != 0) {
        sceVu0CopyVector(&part->pos, actor != NULL ? &actor->body->m.m[3] : &vec_origin);
    } else {
        sceVu0CopyVector(&part->pos, player_actor != NULL ? Player_GetPosition() : &vec_origin);
    }

    if (scaled != 0) {
        size = (f32)(u32)actor->def->effect_scale * part->params[0];
        part->scale.x = part->scale.y = part->scale.z = size;
        part->scale.w = 1.0f;
        part->work.x = size;
    }
}

void FxProc_RandomRingPos(FxParticle *part) {
    Vec offset;
    f32 radius = part->param_vec.x;
    f32 height = part->param_vec.y;
    f32 ang = TWO_PI * (RAND16_UNIT * (f32)(u32)(Rand_Next() & 0xFFFF));

    radius *= RAND16_UNIT * (f32)(u32)(Rand_Next() & 0xFFFF);
    offset.x = radius * cosf(ang);
    offset.z = radius * sinf(ang);
    offset.y = height * (1.0f - 2.0f * (RAND16_UNIT * (f32)(u32)(Rand_Next() & 0xFFFF)));
    offset.w = 0.0f;
    sceVu0AddVector(&part->pos, &part->pos, &offset);
}

void FxProc_PlaceAheadOfPlayer(FxParticle *part) {
    f32 yaw;
    Vec hit;
    Vec point;
    Mtx rot;
    Vec from;
    Vec to;
    Vec dir;

    point.x = part->param_vec.x;
    point.y = part->param_vec.y;
    point.z = part->param_vec.z;
    point.w = 1.0f;
    Actor_GetYawPitch(player_actor, &yaw, NULL);
    sceVu0RotMatrixY(&rot, &mtx_identity, WRAP(yaw));
    sceVu0ApplyMatrix(&point, &rot, &point);
    sceVu0AddVector(
            &point, &point, FxProc_PlayerHasBody() ? &player_actor->body->ctl.pos : &vec_origin);
    point.w = 1.0f;
    sceVu0CopyMatrix((Mtx *)&from,
            (Mtx *)(FxProc_PlayerHasBody() ? &player_actor->body->ctl.pos : &vec_origin));
    sceVu0CopyVector(&to, &point);
    from.y = from.y;
    if (Map_LineTest(&from, &to, 1, 0x22, 1, &hit) != 0) {
        part->life = part->b1 = 0;
        part->inst->enabled = 0;
    }

    sceVu0CopyVector(&part->pos, &point);
    Actor_GetDirNormalized(player_actor, &dir);
    Mtx_RotateToward(&part->m, dir.x, dir.z);
}

void FxProc_ReleaseChild(FxParticle *part) {
    FxProcState state;

    state.w = part->state.w;
    if (state.child != NULL) {
        Sfx_RequestStop(state.child);
        part->state.child = NULL;
    }
}

static inline void FxProc_SpawnAt(s32 fx_id, Vec *pos) {
    FxInstance *inst = Sfx_Spawn(fx_id, 0, 0, 0);

    if (inst) {
        Sfx_SetPosition(inst, pos);
    }
}

static inline Vec *FxProc_PlayerPos(void) {
    s32 has_body = 0;

    if (player_actor && player_actor->body) {
        has_body = 1;
    }

    return has_body ? &player_actor->body->ctl.pos : &vec_origin;
}

void FxProc_UpdateBeam(FxParticle *part, f32 dt_in) {
    f32 yaw;
    f32 dt = dt_in;
    s32 hit_part;
    FxProcState state;
    FxProcState state2;
    f32 target_yaw;
    f32 player_yaw;
    Mtx rot;
    CollHit wall_hit;
    CollHit capsule_hit;
    Vec end;
    Vec target_pos;
    Vec hit_pos;
    Vec dir;
    Vec dir2;
    Actor *target;
    f32 max_turn;
    f32 t;
    f32 d;
    s32 hit_capsule;
    s32 hit_wall;
    s32 fx_id;
    Actor *actor;
    s32 hit;
    f32 wrap;
    f32 turn_rate;
    s8 *unused;
    s8 *unused2;

    Actor_GetDir(player_actor, &dir);
    target = Proj_FindEnemyInCone(FxProc_PlayerPos(), &dir, 1, fx_seek_range[0], HALF_PI, HALF_PI);
    if (target) {
        Actor_GetDir(player_actor, &dir2);
        Vec_GetYawPitchBetween(FxProc_PlayerPos(), &dir2,
                target ? &target->body->m.m[3] : &vec_origin, &target_yaw, NULL);
    } else {
        target_yaw = 0.0f;
    }

    Actor_GetYawPitch(player_actor, &player_yaw, 0);
    yaw = target_yaw + player_yaw;
    target_yaw = yaw;
    if (PI < fabsf(yaw - part->work.y)) {
        if (yaw < part->work.y) {
            wrap = TWO_PI;
        } else {
            wrap = -TWO_PI;
        }

        yaw += wrap;
    }

    yaw -= part->work.y;
    turn_rate = part->param_vec.x ? DEG_TO_RAD * part->param_vec.x : 0.0f;
    max_turn = dt * turn_rate;
    if (max_turn < fabsf(yaw)) {
        yaw = max_turn * (f32)(yaw < 0.0f ? -1 : 1);
    }

    yaw += part->work.y;
    part->work.y = yaw;
    t = part->params[0];
    sceVu0CopyVector(&part->pos, FxProc_PlayerPos());
    part->pos.w = 1.0f;
    part->pos.y += part->param_vec.y;
    part->work.x += t * dt;
    t = atan2f(part->work.x, 190.0f);
    sceVu0RotMatrixX(&rot, &mtx_identity, WRAP(t));
    sceVu0RotMatrixY(&rot, &rot, WRAP(yaw));
    sceVu0CopyMatrix(&part->m, &rot);
    sceVu0ScaleVector(&end, &part->m.m[1], 10000.0f);
    sceVu0AddVector(&end, &end, &part->pos);
    hit_capsule = Map_RaycastCapsule(&part->pos, &end, 6, 0, &capsule_hit);
    if (hit_capsule) {
        sceVu0CopyVector(&end, &capsule_hit.contact[0]);
        end.w = 1.0f;
    }

    hit_wall = Map_RaycastSegment(&part->pos, &end, 0xFF, 0, &wall_hit);
    if (hit_wall) {
        sceVu0CopyVector(&end, &wall_hit.contact[0]);
        end.w = 1.0f;
    }

    d = part->param_vec.z;
    for (actor = ActorList_FirstActive(); actor != NULL; actor = ActorList_NextActive()) {
        if (actor->id && Proj_FindTarget(&part->pos, &end, actor, &hit_part, &target_pos, d)) {
            hit = 1;
            goto found;
        }
    }

    hit_part = 0;
    actor = NULL;
    hit = 0;
found:
    if (hit) {
        sceVu0CopyVector(&end, &target_pos);
    }

    if (!hit_wall && !hit && !hit_capsule) {
        part->life = u2f(part->b1 = 0);

        return;
    }

    d = part->work.z;
    t = Vec_Distance(&part->pos, &end);
    if (1.5f * d < t) {
        part->life = u2f(part->b1 = 0);

        return;
    }

    part->work.z = t;
    if (part->state.w == 0) {
        state.child = Sfx_Spawn((s32)part->params[2], 0, 0, 0);
        part->state.w = state.w;
    }

    if (hit) {
        fx_id = (u32)part->params[3];
        Proj_SpawnAttack(part->inst, actor, (u8)hit_part, 0x2B);
        if (fx_id) {
            FxProc_SpawnAt(fx_id, actor ? &actor->body->m.m[3] : &vec_origin);
        }

        part->life = u2f(part->b1 = 0);

        return;
    }

    if (hit_wall || hit_capsule) {
        if (hit_wall) {
            Proj_SpawnFromSource(part->inst, &wall_hit, 0x2B);
            sceVu0CopyVector(&hit_pos, &wall_hit.contact[0]);
            hit_pos.w = 1.0f;
            FxProc_SpawnAt(0x2D, &hit_pos);
            part->life = u2f(part->b1 = 0);
        } else {
            sceVu0CopyVector(&hit_pos, &capsule_hit.contact[0]);
            hit_pos.w = 1.0f;
        }

        if (part->state.w) {
            state2.w = part->state.w;
            Sfx_SetPosition(state2.child, &hit_pos);
        }

        part->scale.y = Vec_Distance(&hit_pos, &part->pos);
    }
}

void FxProc_InitBeam(FxParticle *part) {
    part->param_vec.w = 1.0f;
    part->work.x = part->params[1];
    part->work.z = 100000.0f;
    part->state.w = 0;
    Actor_GetYawPitch(player_actor, &part->work.y, 0);
}

static inline Actor *FxProc_FindEnemyInlineB(u16 id) {
    s32 it;
    Actor *actor;

    it = 0;
    for (actor = ActorList_Next(&it); actor != NULL; actor = ActorList_Next(&it)) {
        if (actor->id != 0 && (u16)Enemy_GetAreaSpawnId(actor) == id) {
            return actor;
        }
    }

    return NULL;
}

static inline s32 FxProc_PlayerAreaLoadedB(void) {
    return player_map_area != NULL && *player_map_area != NULL;
}

void FxProc_HomeOnEnemy(FxParticle *part, f32 dt) {
    Vec goal;
    Vec to_goal;
    Vec pull;
    Actor *actor;
    s32 target;
    f32 decay = part->params[0];
    f32 hit_radius = part->params[2];
    f32 strength;
    f32 speed;

    target = (u16)(u32)part->work.z;
    if (target != 0) {
        actor = FxProc_FindEnemyInlineB(target);
    } else {
        actor = NULL;
    }

    if (actor != NULL) {
        sceVu0AddVector(&goal, actor ? &actor->body->m.m[3] : &vec_origin, &part->param_vec);
        goal.w = 1.0f;
        if (Vec_Distance(&part->pos, &goal) < hit_radius) {
            EnemyScr_Notify(
                    actor, (u8)(FxProc_PlayerAreaLoadedB() ? (*player_map_area)->id : 0), 3, 0);
            part->life = (f32)(u32)(part->b1 = 0);
        }

        strength = part->work.w;
        sceVu0SubVector(&to_goal, &goal, &part->pos);
        speed = sqrtf(sceVu0InnerProduct(&part->vel, &part->vel));
        sceVu0Normalize(&pull, &to_goal);
        sceVu0ScaleVector(&pull, &pull, -1.0f * strength);
        sceVu0AddVector(&part->vel, &part->vel, &pull);
        sceVu0Normalize(&part->vel, &part->vel);
        sceVu0ScaleVector(&part->vel, &part->vel, speed);
        part->work.w -= decay;
    }
}

void FxProc_InitHomeOnEnemy(FxParticle *part) {
    s32 it;
    Vec delta;
    Vec target_pos;
    Vec pos;
    Mtx mtx;
    u16 actor_id;
    u16 *actor;
    f32 strength;
    f32 r;

    r = 0.05f;
    actor_id = part->params[1];
    it = 0;
    for (actor = (u16 *)ActorList_Next(&it); actor != 0; actor = (u16 *)ActorList_Next(&it)) {
        if (*actor != 0 && *actor == actor_id) {
            break;
        }
    }

    if (actor) {
        part->work.z = u2f(Enemy_GetAreaSpawnId((Actor *)actor));
    } else {
        part->work.z = 0.0f;
    }

    if (actor) {
        sceVu0CopyVector(&target_pos, Enemy_GetBodyPosPtr((Actor *)actor));
        if (part->local) {
            Fx_GetWorldMatrix(part, &mtx);
            sceVu0CopyVector(&pos, &mtx.m[3]);
        } else {
            sceVu0CopyVector(&pos, &part->pos);
        }

        sceVu0SubVector(&delta, &target_pos, &pos);
        strength = (r - sqrtf(delta.x * delta.x + delta.z * delta.z)) / (2.0f * (f32)r);
        strength *= 0.001f;
    } else {
        strength = 0.0f;
    }

    part->work.w = strength;
}

void FxProc_SpawnOnLanding(FxParticle *part, f32 dt) {
    s32 fx_id;
    FxInstance *inst;

    if (part->work.w && part->work.y < part->pos.y) {
        fx_id = part->params[0];
        part->life = u2f(part->b1 = 0);
        if (Sfx_IsLoaded(fx_id)) {
            inst = Sfx_Spawn(fx_id, 0, 0, 0);
            if (inst) {
                Sfx_SetPosition(inst, &part->work);
            }
        }
    }
}

void FxProc_FindGround(FxParticle *part) {
    s32 mask;
    Vec from;
    Vec to;
    f32 reach;

    mask = 0;
    if (part->params[1] == 0.0f) {
        mask = 0x80;
    }

    if (part->params[1] == 1.0f) {
        mask = 4;
    }

    if (part->params[1] == 2.0f) {
        mask = 0x84;
    }

    reach = 0.0f;
    from.x = part->pos.x;
    from.y = part->pos.y - reach;
    from.z = part->pos.z;
    to.x = part->pos.x;
    to.y = part->pos.y + (reach = 10000.0f);
    to.z = part->pos.z;
    to.w = 1.0f;
    from.w = 1.0f;
    part->work.w = Map_LineTest(&from, &to, 1, (u8)mask, 1, &part->work);
}

void FxProc_AttachRotated(FxParticle *part, f32 dt) {
    Mtx rot;
    Vec offset;

    offset.x = part->param_vec.x;
    offset.y = part->param_vec.y;
    offset.z = part->param_vec.z;
    offset.w = 1.0f;
    Actor_BuildRotMatrix(player_actor, &rot);
    sceVu0ApplyMatrix(&part->pos, &rot, &offset);
    sceVu0CopyMatrix(&part->m, &rot);
    sceVu0CopyVector(&part->m.m[3], &vec_origin);
}

void FxProc_InitAttachRotated(FxParticle *part) {
    Mtx rot;
    Vec offset;

    offset.x = part->param_vec.x;
    offset.y = part->param_vec.y;
    offset.z = part->param_vec.z;
    offset.w = 1.0f;
    Actor_BuildRotMatrix(player_actor, &rot);
    sceVu0ApplyMatrix(&part->pos, &rot, &offset);
    sceVu0CopyMatrix(&part->m, &rot);
    sceVu0CopyVector(&part->m.m[3], &vec_origin);
}

void FxProc_RandomWander(FxParticle *part) {
    Mtx rot;
    Vec from;
    Vec to;
    s32 grounded;
    f32 up;
    f32 dn;
    f32 tilt;
    f32 tilt_max;

    part->pos.x += part->param_vec.x * ((RAND16_UNIT * (f32)(u32)(Rand_Next() & 0xFFFF)) - 0.5f);
    part->pos.z += part->param_vec.z * ((RAND16_UNIT * (f32)(u32)(Rand_Next() & 0xFFFF)) - 0.5f);
    if (part->params[2]) {
        grounded = 1;
    } else {
        up = (0.0f < part->params[1]) ? part->params[1] : 1000.0f;
        dn = (0.0f < part->params[1]) ? part->params[1] : 1000.0f;
        from.x = part->pos.x;
        from.y = part->pos.y - dn;
        from.z = part->pos.z;
        to.x = part->pos.x;
        to.y = part->pos.y + up;
        to.z = part->pos.z;
        to.w = 1.0f;
        from.w = 1.0f;
        grounded = Map_LineTest(&from, &to, 3, 4, 1, &part->pos);
    }

    part->pos.y += part->param_vec.y;
    if (!grounded) {
        part->life = u2f(part->b1 = 0);

        return;
    }

    tilt_max = 0.0f;
    if (tilt_max == part->params[0]) {
        return;
    }

    tilt_max = (part->params[0] != tilt_max) ? DEG_TO_RAD * part->params[0] : tilt_max;
    tilt = 0.5f * tilt_max;
    sceVu0RotMatrixZ(
            &rot, &mtx_identity, WRAP(tilt * (RAND16_UNIT * (f32)(u32)(Rand_Next() & 0xFFFF))));
    sceVu0RotMatrixY(&rot, &rot, WRAP(TWO_PI * (RAND16_UNIT * (f32)(u32)(Rand_Next() & 0xFFFF))));
    sceVu0CopyMatrix(&part->m, &rot);
}

void FxProc_FadeByDistance(FxParticle *part, f32 dt) {
    f32 far_alpha, near_alpha, far_dist, near_dist;
    Vec pos;
    Rec40a mtx;
    f32 dist;
    FxEmitter *emitter;

    far_alpha = part->params[0];
    near_alpha = part->params[1];
    far_dist = part->params[2];
    near_dist = part->params[3];
    if (part->local) {
        Fx_GetWorldMatrix(part, (Mtx *)&mtx);
        sceVu0CopyVector(&pos, &mtx.vec);
    } else {
        sceVu0CopyVector(&pos, &part->pos);
    }

    dist = Vec_Distance(&pos, FxProc_PlayerHasBody() ? &player_actor->body->ctl.pos : &vec_origin);
    if (far_dist < dist) {
        /* kept for the match: removing the self-assignment changes the code */
        far_alpha = far_alpha;
    } else if (dist < near_dist) {
        far_alpha = near_alpha;
    } else {
        far_alpha =
                near_alpha + (far_alpha - near_alpha) * (dist - near_dist) / (far_dist - near_dist);
    }

    emitter = part->inst->emitters[part->node];
    if (emitter->particle_curves & 0x10) {
        part->color.w = part->color.w * far_alpha;
    } else {
        part->color.w = far_alpha * emitter->alpha.v;
    }

    if (127.0f < part->color.w) {
        part->color.w = 127.0f;
    }
}

void FxProc_InitFadeByDistance(FxParticle *part) {
    part->force_color = 1;
}

void FxProc_RandomJitter(FxParticle *part) {
    Vec kick;
    Mtx mtx;
    s32 i;
    f32 *range;
    f32 *dst;
    f32 *kick_ptr;

    kick_ptr = &kick.x;
    dst = kick_ptr;
    range = (f32 *)part;
    for (i = 0; i < 3; i++) {
        *dst++ = range[24] * (RAND16_UNIT * (f32)((u32)(Rand_Next() & 0xFFFF) & 0xFFFF) - 0.5f);
        range++;
    }

    kick.w = 0.0f;
    Fx_GetWorldMatrix(part, &mtx);
    sceVu0ApplyMatrix(&kick, &mtx, &kick);
    part->vel.x += kick_ptr[0];
    part->vel.y += kick.y;
    part->vel.z += kick.z;
    if (part->params[3] != -1.0f) {
        for (i = 0; i < 3; i++) {
            part->spin[i] = RAND16_UNIT * (f32)((u32)(Rand_Next() & 0xFFFF) & 0xFFFF);
        }

        part->spin[3] += (RAND16_UNIT * (f32)((u32)(Rand_Next() & 0xFFFF) & 0xFFFF) - 0.5f) *
                         FxProc_DegToRad(part->params[3]);
    }
}

void FxProc_PlaceAtEnemyOnGround(FxParticle *part) {
    f32 yaw;
    Vec point;
    Vec dir;
    Vec offset;
    Vec player_pos;
    Mtx rot;
    Mtx player_mtx;
    Vec from;
    Vec to;
    f32 range;
    f32 cone;
    s32 has_body;
    Vec *from_pos;
    f32 reach;
    Actor *target;

    cone = 0.0f;
    range = part->params[0];
    if (part->params[1] != cone) {
        cone = DEG_TO_RAD * part->params[1];
    }

    Actor_GetDirNormalized(player_actor, &dir);
    has_body = 0;
    if (player_actor && player_actor->body) {
        has_body = 1;
    }

    from_pos = has_body ? &player_actor->body->ctl.pos : &vec_origin;
    target = Proj_FindEnemyInCone(from_pos, &dir, 0, range, PI, cone);
    if (target) {
        sceVu0CopyVector(&point, target ? &target->body->m.m[3] : &vec_origin);
    } else {
        sceVu0CopyVector(&offset, &part->param_vec);
        offset.w = 1.0f;
        Actor_GetYawPitch(player_actor, &yaw, 0);
        Player_GetFootPos(&player_pos);
        sceVu0RotMatrixY(&rot, &mtx_identity,
                (PI + yaw) - TWO_PI * (f32)(s32)((PI + yaw) * INV_TWO_PI) +
                        ((PI + yaw) < 0.0f ? TWO_PI : 0.0f) - PI);
        sceVu0ApplyMatrix(&offset, &rot, &offset);
        sceVu0AddVector(&offset, &offset, &player_pos);
        sceVu0CopyVector(&point, &offset);
    }

    to.x = from.x = point.x;
    reach = 200.0f;
    from.y = point.y - reach;
    from.z = point.z;
    from.w = to.w = 1.0f;
    to.y = point.y + reach;
    to.z = point.z;
    if (Map_LineTest(&from, &to, 1, 4, 1, &point)) {
        sceVu0CopyVector(&part->pos, &point);
        part->pos.y -= 5.0f;
        Actor_BuildRotMatrix(player_actor, &player_mtx);
        Mtx_RotateToward(&part->m, player_mtx.m[2].x, player_mtx.m[2].z);

        return;
    }

    part->life = u2f(part->b1 = 0);
    part->inst->enabled = 0;
}

void FxProc_FollowGround(FxParticle *part, f32 dt) {
    Vec ground;
    Vec from;
    Vec to;
    f32 reach = part->params[1];

    from.x = part->pos.x;
    from.y = part->pos.y - reach;
    from.z = part->pos.z;
    to.x = part->pos.x;
    to.y = part->pos.y + reach;
    to.z = part->pos.z;
    to.w = 1.0f;
    from.w = 1.0f;
    if (Map_LineTest(&from, &to, 3, 4, 1, &ground)) {
        sceVu0CopyVector(&part->pos, &ground);

        return;
    }

    part->life = (f32)(u32)(part->b1 = 0);
}

void FxProc_InitOnGround(FxParticle *part) {
    Vec ground;
    Vec from;
    Vec to;
    f32 reach;
    f32 speed;
    f32 ratio;

    reach = part->params[0];
    from.x = part->pos.x;
    from.y = part->pos.y - reach;
    from.z = part->pos.z;
    to.x = part->pos.x;
    to.y = part->pos.y + reach;
    to.z = part->pos.z;
    to.w = 1.0f;
    from.w = 1.0f;
    if (Map_LineTest(&from, &to, 3, 4, 1, &ground)) {
        sceVu0CopyVector(&part->pos, &ground);
        speed = sqrtf(sceVu0InnerProduct(&part->vel, &part->vel));
        part->vel.y = 0;
        ratio = speed / sqrtf(sceVu0InnerProduct(&part->vel, &part->vel));
        part->vel.x *= ratio;
        part->vel.z *= ratio;
        Mtx_RotateToward((Mtx *)&part->m.m[0], part->m.m[2].x, part->m.m[2].z);
    } else {
        part->life = (f32)(u32)(part->b1 = 0);
    }
}

void FxProc_PlaceAtBestTarget(FxParticle *part) {
    f32 yaw;
    Vec point;
    Vec offset;
    Mtx rot;
    Vec hit;
    Vec from;
    Vec to;
    Mtx player_mtx;
    Mtx face;
    f32 lift;
    f32 cone;
    Actor *target;
    s32 has_body;
    s32 has_body2;
    f32 range;
    Vec *dir;

    cone = 0.0f;
    range = part->params[0];
    cone = (part->params[1] != cone) ? DEG_TO_RAD * part->params[1] : cone;
    lift = part->params[2];
    dir = player_actor ? &player_actor->body->rot : &axis_z;
    target = Proj_FindBestTarget(&part->pos, dir, range, cone, 0.0f, 0);
    if (target) {
        sceVu0CopyVector(&point, target ? &target->body->m.m[3] : &vec_origin);
    } else {
        sceVu0CopyVector(&offset, &part->param_vec);
        offset.w = 1.0f;
        Actor_GetYawPitch(player_actor, &yaw, 0);
        sceVu0RotMatrixY(&rot, &mtx_identity,
                (PI + yaw) - (f32)(s32)((PI + yaw) * INV_TWO_PI) * TWO_PI +
                        ((PI + yaw) < 0.0f ? TWO_PI : 0.0f) - PI);
        sceVu0ApplyMatrix(&offset, &rot, &offset);
        has_body = 0;
        if (player_actor && player_actor->body) {
            has_body = 1;
        }

        sceVu0AddVector(&offset, &offset, has_body ? &player_actor->body->ctl.pos : &vec_origin);
        sceVu0CopyVector(&point, &offset);
    }

    has_body2 = 0;
    if (player_actor && player_actor->body) {
        has_body2 = 1;
    }

    sceVu0CopyMatrix((Mtx *)&from, (Mtx *)(has_body2 ? &player_actor->body->ctl.pos : &vec_origin));
    sceVu0CopyVector(&to, &point);
    to.y += lift;
    if (Map_LineTest(&from, &to, 1, 0x22, 0, &hit)) {
        part->life = u2f(part->b1 = 0);
        part->inst->enabled = 0;
    }

    sceVu0CopyVector(&part->pos, &to);
    Actor_BuildRotMatrix(player_actor, &player_mtx);
    Mtx_RotateToward(&face, player_mtx.m[2].x, player_mtx.m[2].z);
    sceVu0CopyMatrix(&part->m, &face);
}

void FxProc_HomeOnPlayer(FxParticle *part, f32 dt) {
    Vec to_player;
    Vec pull;
    f32 decay;
    f32 strength;
    f32 speed;

    decay = part->params[0];
    strength = part->work.w;
    sceVu0SubVector(&to_player, FxProc_PlayerHasBody() ? &player_actor->body->ctl.pos : &vec_origin,
            &part->pos);
    speed = sqrtf(sceVu0InnerProduct(&part->vel, &part->vel));
    sceVu0Normalize(&pull, &to_player);
    sceVu0ScaleVector(&pull, &pull, -1.0f * strength);
    sceVu0AddVector(&part->vel, &part->vel, &pull);
    sceVu0Normalize(&part->vel, &part->vel);
    sceVu0ScaleVector(&part->vel, &part->vel, speed);
    part->work.w -= decay;
}

void FxProc_InitHomeOnPlayer(FxParticle *part) {
    Vec delta;
    Vec target;
    f32 strength;

    sceVu0CopyVector(&target, Enemy_GetBodyPosPtr(player_actor));
    sceVu0SubVector(&delta, &target, &part->pos);
    strength = sqrtf(delta.x * delta.x + delta.z * delta.z);
    strength = (0.05f - strength) / 0.1f;
    strength *= 0.001f;
    part->work.w = strength;
}

static inline Actor *FxProc_FindSeekTargetInline(s32 *it, FxProcState *state) {
    Actor *actor;
    u16 target;

    *it = 0;
    actor = ActorList_Next(it);
    if (actor != NULL) {
        target = state->seek.target;
        do {
            if (actor->id != 0 && (u16)Enemy_GetAreaSpawnId(actor) == target) {
                return actor;
            }

            actor = ActorList_Next(it);
        } while (actor != NULL);
    }

    return NULL;
}

void FxProc_SeekEnemyInCone(FxParticle *part, f32 dt) {
    FxProcState state;
    s32 it;
    FxProcState new_state;
    Vec goal;
    Mtx mtx;
    Vec to_goal;
    Vec pull;
    Actor *actor;
    u16 target;
    f32 speed;
    f32 decay;
    f32 strength;

    state.w = part->state.w;
    actor = NULL;
    if ((u16)state.w != 0) {
        actor = FxProc_FindSeekTargetInline(&it, &state);
    }

    if (actor == NULL || (actor != NULL && Enemy_IsBusy(actor) != 0)) {
        Fx_GetWorldMatrix(part, &mtx);
        actor = Proj_FindEnemyInCone(&mtx.m[3], &mtx.m[2], 1, fx_seek_range[0], HALF_PI, HALF_PI);
        if (actor != NULL) {
            speed = part->work.w;
            target = Enemy_GetAreaSpawnId(actor);
            new_state.w = part->state.w;
            new_state.seek.target = target;
            new_state.seek.to_point = target == 0 && new_state.seek.to_point == 1;
            new_state.seek.unk_3 = 0;
            part->state.w = new_state.w;
            part->work.w = speed;
        }
    }

    if (actor != NULL) {
        sceVu0CopyVector(&goal, Enemy_GetBodyPosPtr(actor));
    } else if (state.seek.to_point) {
        sceVu0CopyVector(&goal, &part->work);
        goal.w = 1.0f;
    }

    if (actor != NULL || state.seek.to_point) {
        decay = part->params[0];
        strength = part->work.w;
        sceVu0SubVector(&to_goal, &goal, &part->pos);
        speed = sqrtf(sceVu0InnerProduct(&part->vel, &part->vel));
        sceVu0Normalize(&pull, &to_goal);
        sceVu0ScaleVector(&pull, &pull, -1.0f * strength);
        sceVu0AddVector(&part->vel, &part->vel, &pull);
        sceVu0Normalize(&part->vel, &part->vel);
        sceVu0ScaleVector(&part->vel, &part->vel, speed);
        part->work.w = part->work.w - decay;
    }
}

void FxProc_InitSeekCone(FxParticle *part) {
    FxProcState state;
    FxProcState new_state;
    Vec origin;
    Vec dir;
    Vec delta;
    Vec target_pos;
    Mtx mtx;
    Actor *actor;
    u16 target;
    f32 strength;

    state.seek.target = 0;
    state.seek.unk_3 = 0;
    state.seek.to_point = 1;
    part->state.w = state.w;
    sceVu0CopyVector(&origin, &part->inst->m.m[3]);
    origin.w = 1.0f;
    sceVu0CopyVector(&dir, &part->inst->m.m[2]);
    actor = Proj_FindEnemyInCone(&origin, &dir, 1, fx_seek_range[0], HALF_PI, HALF_PI);
    if (actor != NULL) {
        sceVu0CopyVector(&target_pos, Enemy_GetBodyPosPtr(actor));
        sceVu0SubVector(&delta, &target_pos, &part->pos);
        strength = (0.05f - sqrtf(delta.x * delta.x + delta.z * delta.z)) / 0.1f;
        strength *= 0.001f;
        target = Enemy_GetAreaSpawnId(actor);
    } else {
        part->param_vec.w = 1.0f;
        Actor_BuildRotMatrix(player_actor, &mtx);
        sceVu0ApplyMatrix(&part->work, &mtx, &part->param_vec);
        strength = 0.0f;
        target = 0;
    }

    new_state.w = part->state.w;
    new_state.seek.target = target;
    new_state.seek.to_point = target == 0 && new_state.seek.to_point == 1;
    new_state.seek.unk_3 = 0;
    part->state.w = new_state.w;
    part->work.w = strength;
}

FxProcFlags FxTable_GetFlags(u16 proc) {
    FxProcFlags flags;

    flags.bits = fx_proc_flags[proc].bits;

    return flags;
}

s32 FxTable_CallEnd(u16 proc, FxParticle *part) {
    if (proc >= 29) {
        return 0;
    }

    fx_proc_table[proc].end(part);

    return 1;
}

s32 FxTable_CallUpdate(u16 proc, FxParticle *part, f32 dt) {
    if (proc >= 29) {
        return 0;
    }

    fx_proc_table[proc].update(part, dt);

    return 1;
}

s32 FxTable_CallInit(u16 proc, FxParticle *part) {
    if (proc >= 29) {
        return 0;
    }

    fx_proc_table[proc].init(part);

    return 1;
}

void FxProc_NopA(FxParticle *part) {}

void FxProc_NopB(FxParticle *part, f32 dt) {}

void FxProc_NopC(FxParticle *part, f32 dt) {}

void FxProc_ClearState(FxParticle *part) {
    sceVu0CopyVector(&part->work, &vec_zero);
    part->state.w = 0;
}
