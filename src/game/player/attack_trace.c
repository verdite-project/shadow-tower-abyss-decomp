#include "game/effect.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/player.h"
#include "game/map.h"

/* Its result is used unmasked as s32; the definition returns u8, so no header has it. */
s32 Actor_IsPartIntact(FxInstance *, Actor *, ActorPart *, ActorPartDef *);
static s32 Attack_FindHitPart(FxParticle *o, Actor *actor, CollSegment *ray, AttackHit *out);
static u64 Attack_IsEnemy3Class(Actor *actor);
static s32 Attack_IsEnemy1Class(Actor *actor);
static s32 Attack_IsPlayer(u16 *actor);
static u8 Attack_GetActorMask(FxParticle *o);

s32 Attack_TraceProjectile(FxParticle *o, f32 unused1) {
    s32 ret;
    CollSegment ray;
    CollHit map_hit;
    Vec pos;
    CollHit capsule_hit;
    CollHit ray_hit;
    AttackHit best_hit;
    Mtx mtx;
    Vec actor_pos;
    AttackHit bound_hit;
    Rec20 bound;
    AttackHit part_hit;
    FxEmitter *emitter;
    s32 i1;
    u8 capsule_mask;
    s32 capsule_found;
    s32 i2;
    u16 *node;
    FxInstance **inst;
    u8 ray_mask;
    s32 ray_found;
    f32 nearest;
    s32 part;
    u8 actor_mask;
    Actor *actor;
    Actor *best_actor;

    node = &o->node;
    inst = &o->inst;
    if (!Attack_EmitterInline(inst, node)->attack) {
        return 0;
    }

    ret = 0;
    if (o->local) {
        Fx_GetWorldMatrix(o, &mtx);
        sceVu0CopyVector(&pos, &mtx.m[3]);
    } else {
        sceVu0CopyVector(&pos, &o->pos);
    }

    emitter = Attack_EmitterInline(inst, node);
    Seg_Init(&ray, &o->prev_pos, &pos,
            (&emitter->mods[emitter->mod_count].x4 + emitter->x5)[1 + emitter->x6 * 3]);
    capsule_mask = 0;
    for (i1 = 0; i1 < 4; i1++) {
        FxHitRule *c = Attack_GetHitRules(o) + i1;

        if (c->flags) {
            capsule_mask |= Attack_GetCollFlags(c);
        }
    }

    capsule_found = Map_RaycastCapsule(&o->prev_pos, &pos, capsule_mask, 0, &capsule_hit);
    ray_mask = 0;
    for (i2 = 0; i2 < 4; i2++) {
        FxHitRule *c = Attack_GetHitRules(o) + i2;

        if (c->flags) {
            ray_mask |= Attack_GetCollFlags(c);
        }
    }

    ray_found = Map_RaycastNearest(&ray, ray_mask, 0, &ray_hit);
    if (ray_found && capsule_found) {
        nearest = Vec_Distance(&ray_hit.contact[0], &o->prev_pos);
        map_hit = *(nearest < Vec_Distance(&capsule_hit.contact[0], &o->prev_pos) ? &ray_hit
                                                                                  : &capsule_hit);
    } else if (capsule_found) {
        map_hit = capsule_hit;
    } else if (ray_found) {
        map_hit = ray_hit;
    } else {
        map_hit.group_counts = 0;
    }

    nearest = 5.0f;
    part = -1;
    actor_mask = Attack_GetActorMask((void *)o);
    best_actor = 0;
    for (actor = ActorList_FirstActive(); actor; actor = ActorList_NextActive()) {
        if (Attack_IsPlayer((void *)actor) && !(actor_mask & FX_HIT_PLAYER)) {
            continue;
        }

        if (Attack_IsEnemy1Class((void *)actor) && !(actor_mask & FX_HIT_ENEMY_1)) {
            continue;
        }

        if (Attack_IsEnemy3Class(actor) && !(actor_mask & FX_HIT_ENEMY_3)) {
            continue;
        }

        if (!Actor_CanTarget(o->inst, actor)) {
            continue;
        }

        if (Enemy_IsBusy(actor)) {
            continue;
        }

        Enemy_CopyPosition(actor, &actor_pos);
        sceVu0CopyVector(&bound.p, &actor_pos);
        bound.p.y -= u2f(actor->def->height);
        bound.p.w = u2f(actor->def->radius);
        sceVu0CopyVector(&bound.d, &axis_y);
        bound.d.w = u2f(actor->def->height);
        Seg_ClosestPoints((void *)(&bound_hit), (void *)(&ray), (void *)(&bound));
        if (bound_hit.s.hit) {
            s32 k;

            part_hit.s.hit = 0;
            k = Attack_FindHitPart((void *)o, (void *)actor, &ray, &part_hit);
            if (k != -1 && part_hit.s.a.w < nearest) {
                part = k;
                best_actor = actor;
                nearest = part_hit.s.a.w;
                best_hit = part_hit;
            }
        }
    }

    if (part != -1) {
        if (map_hit.group_counts && map_hit.contact[0].w < nearest) {
            if (Attack_Ricochet(o, &map_hit)) {
                ret = 1;
            }
        } else {
            if (Attack_SpawnHitEffect(o, best_actor, (u8)part, &best_hit, 2)) {
                ret = 1;
            }
        }
    } else if (map_hit.group_counts) {
        if (Attack_Ricochet(o, &map_hit)) {
            ret = 1;
        }
    }

    return ret;
}

static s32 Attack_FindHitPart(FxParticle *o, Actor *actor, CollSegment *ray, AttackHit *out) {
    s32 part;
    s32 i;
    f32 nearest;
    s8 *part_seg;
    ActorPartDef *part_def;
    AttackHit hit;

    nearest = 5.0f;
    part = -1;
    out->s.hit = 0;
    for (i = 0; i < actor->part_count; i++) {
        part_seg = (s8 *)&actor->parts[i];
        part_def = actor->part_defs[i];
        if (!part_def->hittable) {
            continue;
        }

        if (actor->id != 0 && part_def->kind == ACTOR_PART_PLAYER) {
            continue;
        }

        if (actor->id != 0 && part_def->kind == ACTOR_PART_BODY) {
            continue;
        }

        if (!Actor_IsPartIntact(o->inst, actor, (ActorPart *)part_seg, part_def)) {
            continue;
        }

        Seg_ClosestPoints((void *)(&hit), (void *)(ray), (void *)(part_seg));
        if (hit.s.hit == 0) {
            continue;
        }

        if (hit.s.a.w < nearest) {
            part = i;
            nearest = hit.s.a.w;
            *out = hit;
        }
    }

    return part;
}

static u64 Attack_IsEnemy3Class(Actor *actor) {
    return actor->def->move.unk_1D.b2;
}

static s32 Attack_IsEnemy1Class(Actor *actor) {
    return actor->id != 0 && !actor->def->move.unk_1D.b2;
}

static s32 Attack_IsPlayer(u16 *actor) {
    return *actor == 0;
}

static u8 Attack_GetActorMask(FxParticle *o) {
    u8 mask;
    s32 i;
    FxEmitter *emitter;
    FxHitRule *rules;

    mask = 0;
    emitter = o->inst->emitters[o->node];
    {
        s32 offset = emitter->mod_count * 20;

        rules = (FxHitRule *)(emitter->x6 * 12 + (emitter->x5 * 4 + (offset + (sptr)emitter)) +
                              0x108);
    }
    for (i = 0; i < 4; i++) {
        mask |= Attack_ActorMaskInline(&rules[i]);
    }

    return mask;
}

u8 Attack_GetCollFlags(FxHitRule *rule) {
    u8 mask = 0;

    if (rule->kind_1) {
        mask |= 2;
    }

    if (rule->kind_2) {
        mask |= 4;
    }

    if (rule->kind_3) {
        mask |= 8;
    }

    if (rule->kind_4) {
        mask |= 0x10;
    }

    if (rule->kind_5) {
        mask |= 0x20;
    }

    if (rule->kind_6) {
        mask |= 0x40;
    }

    if (rule->kind_7) {
        mask |= 0x80;
    }

    return mask;
}

FxHitRule *Attack_GetHitRules(FxParticle *o) {
    FxEmitter *emitter = o->inst->emitters[o->node];
    s32 offset = emitter->mod_count * 0x14;

    return (FxHitRule *)(emitter->x6 * 0xC + (emitter->x5 * 4 + (offset + (sptr)emitter)) + 0x108);
}
