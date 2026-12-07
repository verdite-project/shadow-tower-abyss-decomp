#include "game/enemy.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "game/effect.h"
#include "game/map_object.h"
#include "game/sound.h"
#include "game/player.h"
#include "game/entity.h"
#include "sdk/math.h"

s32 Attack_SpawnHitEffect(FxParticle *o, Actor *target, s32 part, AttackHit *hit, s32 mode) {
    FxHitRule *matched[4];
    Mtx mtx;
    Mtx mtx2;
    FxHitRule **rules;
    s32 result;
    FxEvent *ev;
    FxHitRule *rule;
    FxEmitter *emitter;
    s32 k;
    s32 j;
    s32 i;
    s32 any_hit;
    u8 kinds;
    s32 actor_mask;
    sptr offset;

    result = 0;
    emitter = ((FxEmitter **)(*(s8 **)((sptr)o + 0x90) + 0x210))[*(u16 *)((sptr)o + 0x94)];
    rule = (FxHitRule *)(emitter->x6 * 12 +
                         (emitter->x5 * 4 +
                                 ((sptr)((u8 *)(sptr)(emitter->mod_count * 20) + (sptr)emitter))) +
                         0x108);
    any_hit = 0;
    actor_mask = 0;
    if (target->id == 0) {
        actor_mask |= FX_HIT_PLAYER;
    } else {
        actor_mask |= FX_HIT_ENEMY_1 | FX_HIT_ENEMY_2;
    }

    if (target->def->move.unk_1D.b2) {
        actor_mask |= FX_HIT_ENEMY_3;
    }

    rules = matched;
    for (i = 0; i < 4; i++, rule++) {
        kinds = Attack_ActorMaskInline(rule);
        rules[i] = 0;
        if (kinds & actor_mask) {
            result = 1;
            if (rule->all_modes == 0) {
                if (mode == 2) {
                    rules[i] = rule;
                    any_hit = result;
                }
            } else {
                rules[i] = rule;
                any_hit = result;
            }
        }
    }

    if (!any_hit) {
        return result;
    }

    {
        s32 k2;
        FxEvent *ev2;
        FxHitRule **rule_it;
        s32 j2;
        FxEmitter *emitter2;

        rule_it = rules;
        for (j2 = 0; j2 < 4; j2++, rule_it++) {
            if (*rule_it) {
                emitter2 = (FxEmitter *)*(s8 **)((u8 *)o + 0x90);
                emitter2 =
                        *(FxEmitter **)((u8 *)emitter2 + (*(u16 *)((u8 *)o + 0x94) << 2) + 0x210);
                ev2 = (FxEvent *)((emitter2->attack ? 4 : 0) * 16 +
                                  (emitter2->x6 * 12 +
                                          (emitter2->x5 * 4 +
                                                  ((sptr)((u8 *)(sptr)(emitter2->mod_count * 20) +
                                                          (sptr)emitter2)))) +
                                  0x108);
                Fx_GetWorldMatrix(o, &mtx);
                sceVu0CopyVector(&mtx.m[3], &hit->s.a);
                mtx.m[3].w = 1.0f;
                for (k2 = 0; k2 < 4; k2++, ev2++) {
                    if (ev2->rule == j2) {
                        Attack_HandleSfxEvent(o, 4, ev2, &mtx, target, 0, part);
                    }
                }
            }
        }
    }
    if (mode == 2) {
        result = 0;
        for (j = 0; j < 4; j++, rules++) {
            FxHitRule *chosen = *rules;

            if (!(chosen != 0) == 0) {
                if (chosen->chance == 0.0f) {
                    break;
                }

                /* One || expression: its short-circuit branch is what goes
                 * straight to the loop exit, and the second compare keeps
                 * its local `bc1t .+2`. Two statements (res = a; if (res)
                 * break; res = b;) send the second bc1t to the exit. */
                result = 100.0f <= chosen->chance ||
                         100.0f * (RAND16_UNIT * (f32)((u32)Rand_Next() & 0xFFFF)) < chosen->chance;
                break;
            }
        }

        emitter = ((FxEmitter **)(*(s8 **)((sptr)o + 0x90) + 0x210))[*(u16 *)((sptr)o + 0x94)];
        offset = emitter->attack ? 4 : 0;
        offset <<= 4;
        offset +=
                emitter->x6 * 12 +
                (emitter->x5 * 4 + ((sptr)((u8 *)(sptr)(emitter->mod_count * 20) + (sptr)emitter)));
        ev = (FxEvent *)(offset + 0x108);
        Fx_GetWorldMatrix(o, &mtx2);
        sceVu0CopyVector(&mtx2.m[3], &hit->s.a);
        mtx2.m[3].w = 1.0f;
        for (k = 0; k < 4; k++, ev++) {
            if (ev->rule == j) {
                Attack_HandleSfxEvent(o, (u8)(result ? 5 : 6), ev, &mtx2, target, 0, part);
            }
        }
    }

    return result;
}

/* Same entry, fetched base first and updated in place: inside the loop retail
 * adds base + index (addu base,idx), outside it index + base. */
static inline FxEmitter *Attack_EmitterInlineB(FxInstance **inst, u16 *node) {
    FxEmitter *emitter = (FxEmitter *)*inst;

    emitter = *(FxEmitter **)((u8 *)emitter + (*node << 2) + 0x210);

    return emitter;
}

static inline FxHitRule *Attack_HitRulesInline(FxEmitter *emitter) {
    return (FxHitRule *)(emitter->x6 * 12 +
                         (emitter->x5 * 4 +
                                 (uptr)((u8 *)(sptr)(emitter->mod_count * 20) + (sptr)emitter)) +
                         0x108);
}

static inline FxEvent *Attack_EventsInline(FxEmitter *emitter) {
    return (FxEvent *)((emitter->attack ? 4 : 0) * 16 +
                       (emitter->x6 * 12 +
                               (emitter->x5 * 4 + (uptr)((u8 *)(sptr)(emitter->mod_count * 20) +
                                                          (sptr)emitter))) +
                       0x108);
}

static inline void Attack_RunRuleEvents(
        FxParticle *o, CollHit *hit, FxInstance **inst, u16 *node, s32 id, s32 rule) {
    s32 j;
    FxEvent *ev;
    Mtx mtx;
    FxEmitter *emitter;
    sptr offset;

    /* The event address is accumulated in n (flag term first, shifted in
     * place): that is what loads f7 first and builds the 4 after the entry
     * load. The single-expression getE() gives the in-loop order instead. */
    emitter = Attack_EmitterInline(inst, node);
    offset = emitter->attack ? 4 : 0;
    offset <<= 4;
    offset += emitter->x6 * 12 +
              (emitter->x5 * 4 + (uptr)((u8 *)(sptr)(emitter->mod_count * 20) + (sptr)emitter));
    ev = (FxEvent *)(offset + 0x108);
    for (j = 0; j < 4; j++, ev++) {
        if (ev->rule == rule) {
            Fx_GetWorldMatrix(o, &mtx);
            sceVu0CopyVector(&mtx.m[3], &hit->contact[0]);
            mtx.m[3].w = 1.0f;
            Attack_HandleSfxEvent(o, id, ev, &mtx, 0, hit, 0);
        }
    }
}

s32 Attack_Ricochet(FxParticle *o, CollHit *hit) {
    Vec push;
    Vec normal;
    Vec back;
    Vec reflected;
    Mtx mtx;
    s32 i;
    s32 stopped;
    FxHitRule *rule;
    s32 j;
    FxEvent *ev;
    u8 kinds;
    f32 bounce;
    f32 speed;
    FxInstance **inst;
    u16 *node;

    node = &o->node;
    inst = &o->inst;
    stopped = 0;
    rule = Attack_HitRulesInline(Attack_EmitterInline(inst, node));
    for (i = 0; i < 4; i++, rule++) {
        if (rule->flags == 0) {
            continue;
        }

        kinds = 0;
        if (rule->kind_1) {
            kinds |= 2;
        }

        if (rule->kind_2) {
            kinds |= 4;
        }

        if (rule->kind_3) {
            kinds |= 8;
        }

        if (rule->kind_4) {
            kinds |= 0x10;
        }

        if (rule->kind_5) {
            kinds |= 0x20;
        }

        if (rule->kind_6) {
            kinds |= 0x40;
        }

        if (rule->kind_7) {
            kinds |= 0x80;
        }

        if (!((1 << hit->vertex->kind) & kinds)) {
            continue;
        }

        ev = Attack_EventsInline(Attack_EmitterInlineB(inst, node));
        for (j = 0; j < 4; j++, ev++) {
            if (ev->rule == i) {
                Fx_GetWorldMatrix(o, &mtx);
                sceVu0CopyVector(&mtx.m[3], &hit->contact[0]);
                mtx.m[3].w = 1.0f;
                Attack_HandleSfxEvent(o, 4, ev, &mtx, 0, hit, 0);
            }
        }

        if (rule->chance != 0.0f) {
            if (!(rule->chance < 100.0f)) {
                stopped = 1;
            } else if (!(rule->chance <= 100.0f * (RAND16_UNIT * (f32)(u32)(u16)Rand_Next()))) {
                stopped = 1;
            }

            if (stopped) {
                break;
            }
        }

        if (0.0f < rule->bounce) {
            bounce = 0.01f * rule->bounce;
            sceVu0ScaleVector(&push, &hit->contact[1], hit->contact[1].w * (1.0f + bounce));
            push.w = 0.0f;
            sceVu0AddVector(&o->pos, &push, &o->pos);
            o->pos.w = 1.0f;
            speed = sqrtf(sceVu0InnerProduct(&o->vel, &o->vel));
            sceVu0ScaleVector(&back, &o->vel, -1.0f);
            sceVu0Normalize(&back, &back);
            normal.x = hit->vertex->normal.x;
            normal.y = hit->vertex->normal.y;
            normal.z = hit->vertex->normal.z;
            normal.w = 0.0f;
            Vec_Reflect(&normal, &back, &reflected);
            sceVu0ScaleVector(&o->vel, &reflected, speed * bounce);
        }
    }

    if (stopped) {
        Attack_RunRuleEvents(o, hit, inst, node, 5, i);
    } else {
        Attack_RunRuleEvents(o, hit, inst, node, 6, i);
    }

    return stopped;
}

static void Attack_ApplyHit(
        FxParticle *o, FxEvent *e, Actor *target, CollHit *hit, s32 part, u8 arg_idx);

void Attack_HandleSfxEvent(
        FxParticle *o, s32 id, FxEvent *e, Mtx *m, Actor *target, CollHit *hit, s32 part) {
    Vec pos;
    Mtx aimed;
    char msg[256];
    Mtx world;
    s32 i;
    s32 sfx_id;
    s32 mode;
    FxInstance *sfx;

    if (e->id == id) {
        for (i = 0; i < 4; i++) {
            if (e->se[i].id != 0) {
                if (o->local) {
                    Fx_GetWorldMatrix(o, &world);
                    sceVu0CopyVector(&pos, &world.m[3]);
                } else {
                    sceVu0CopyVector(&pos, &o->pos);
                }

                o->sound = Snd_PlaySeAttached(e->se[i].id, e->se[i].volume, &o->prev_pos);
            }
        }

        switch (e->kind) {
        case FX_EVENT_NONE:
            break;
        case FX_EVENT_SPAWN_EFFECT:
            sfx_id = e->args[0];
            mode = e->args[1];
            if (sfx_id != 0) {
                sfx = Sfx_Spawn(sfx_id, 0, 0, 0);
                if (sfx != 0) {
                    switch (mode) {
                    case FX_EVENT_PLACE_MATRIX:
                        Sfx_SetMatrixOrAim(sfx, m);
                        break;
                    case FX_EVENT_PLACE_YAW:
                        Mtx_RotateToward(&aimed, m->m[2].x, m->m[2].z);
                        sceVu0CopyVector(&aimed.m[3], &m->m[3]);
                        Sfx_SetMatrixOrAim(sfx, &aimed);
                        break;
                    default:
                        sprintf(msg, "abnormal sfxevent-parameter. in SFX(%d)\n", sfx_id);
                        break;
                    }

                    if (o->inst->has_attack) {
                        Sfx_SetAttack(sfx, Sfx_GetAttack(o->inst));
                    }

                    Sfx_SetOwner(sfx, Sfx_GetOwner(o->inst));
                }
            }

            break;
        case FX_EVENT_HIT:
            Attack_ApplyHit(o, e, target, hit, part, 0);
            break;
        }

        if (e->kind != FX_EVENT_HIT && 0 < e->args[3]) {
            Attack_ApplyHit(o, e, target, hit, part, 3);
        }
    }
}

static void Attack_ApplyHit(
        FxParticle *o, FxEvent *e, Actor *target, CollHit *hit, s32 part, u8 arg_idx) {
    EnemyType *type;
    Attack *attack;
    FxInstance *inst;
    Attack local_attack;

    inst = o->inst;
    if (inst->has_attack) {
        attack = &inst->attack;
    } else {
        type = EnemyType_Get(e->args[arg_idx]);
        memset(&local_attack, 0, sizeof(local_attack));
        attack = &local_attack;
        local_attack.hit.head = type->hit.head;
        local_attack.hit.tail = type->hit.tail;
        local_attack.flags = type->flags;
        local_attack.magic = 1;
    }

    if (target != 0) {
        Combat_ProcessHitWrap(Sfx_GetOwner(inst), attack, target, part);
    } else if (hit != 0) {
        MapObj_Hit(attack, hit);
    }
}
