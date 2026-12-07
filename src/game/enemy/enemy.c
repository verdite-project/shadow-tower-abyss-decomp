#include "game/enemy.h"
#include "sdk/math.h"

void Enemy_UpdateLookBlend(Actor *actor, f32 dt) {
    f32 blend = actor->enemy.look_blend;

    if (actor->body->ctl.base->look_blend_rising) {
        blend += dt;
        if (!(blend < 1.0f)) {
            blend = 1.0f;
        }
    } else if (!(blend <= dt)) {
        blend -= dt;
    } else {
        blend = 0.0f;
    }

    actor->enemy.look_blend = blend;
}

void Enemy_UpdateAlpha(Actor *actor, f32 dt) {
    f32 alpha;
    f32 target;

    target = actor->enemy.alpha_target;
    alpha = actor->enemy.alpha;
    if (target != alpha) {
        if (target > alpha) {
            alpha += dt / 0.5f;
            if (!(alpha <= target)) {
                alpha = target;
            }
        } else {
            alpha -= dt / 0.5f;
            if (alpha < target) {
                alpha = target;
            }
        }

        actor->enemy.alpha = alpha;
    }
}

void Enemy_UpdateFadeIn(Actor *actor, f32 dt) {
    f32 fade;

    if (actor->enemy.fading_in) {
        dt /= actor->enemy.fade_in_time;
        fade = actor->enemy.fade;
        fade += dt;
        if (fade >= 1.0f) {
            fade = 1.0f;
            actor->enemy.fading_in = 0;
        }

        actor->enemy.fade = fade;
    }
}

void Enemy_UpdateDeath(Actor *actor, f32 dt) {
    f32 fade;

    if (actor->enemy.remove_pending) {
        actor->enemy.removed = 1;
    }

    if (actor->enemy.dying) {
        fade = actor->enemy.fade;
        if (fade > dt) {
            fade = fade - dt;
        } else {
            fade = 0.0f;
        }

        actor->enemy.fade = fade;
        if (fade == 0.0f && !actor->enemy.remove_pending) {
            EnemyScr_DeathEnd(actor);
            actor->enemy.remove_pending = 1;
        }

        actor->enemy.fading_in = 0;
    }
}

ActorPart *Enemy_GetPart(Actor *actor, u8 idx) {
    return &actor->parts[idx];
}

ActorPartDef *Enemy_GetPartValue(Actor *actor, u8 idx) {
    return actor->part_defs[idx];
}

u8 Enemy_GetDamagePart(Actor *actor, u8 idx) {
    return actor->bone_hp_parts[actor->part_defs[idx]->bone];
}

Vec *Enemy_GetAreaOffset(Actor *actor) {
    if (actor->area) {
        return &(*actor->area)->offset;
    }

    return 0;
}

MapRoute *Enemy_GetRoute(Actor *actor) {
    MapObjArea **area;

    area = actor->area;
    if (area != NULL) {
        return (*area)->rout;
    }

    return 0;
}

f32 Enemy_GetRevealTime(Actor *actor) {
    return actor->def->move.reveal_time;
}

void Enemy_GetParamAngles(Actor *actor, f32 *out_a, f32 *out_cos) {
    ActorSenses *senses = &actor->def->senses;

    if (out_a) {
        *out_a = u2f(senses->facing_range);
    }

    if (out_cos) {
        *out_cos = cosf(PI * (u2f(senses->unk_12) / 180.0f));
    }
}

f32 Enemy_GetTurnRateRad(Actor *actor) {
    return PI * (actor->def->move.turn_rate / 180.0f);
}

ActorMoveParams *Enemy_GetMoveParams(Actor *actor) {
    return &actor->def->move;
}

ActorSenses *Enemy_GetSenses(Actor *actor) {
    return &actor->def->senses;
}

void Enemy_ScaleStats(Actor *actor, ActorStats *stats, u16 *out) {
    f32 physical;
    f32 magic;
    u8 bonus;
    u8 i;
    f32 one = 1.0f;

    bonus = actor->enemy.bonus_stats;
    physical = 1.0f;
    magic = 1.0f;
    EnemyScr_GetStatScale(actor, NULL, NULL, &physical, &magic);
    for (i = 0; i < 4; i++) {
        out[i] = (u32)(one * (physical * (f32)(u32)stats->stats[i]));
        if (bonus) {
            out[i] += stats->bonus[i];
        }
    }

    for (i = 4; i < 8; i++) {
        out[i] = (u32)(one * (magic * (f32)(u32)stats->stats[i]));
        if (bonus) {
            out[i] += stats->bonus[i];
        }
    }
}

ActorStats *Enemy_GetStats(Actor *actor) {
    return &actor->def->stats;
}

Attack *Enemy_GetAttacks(Actor *actor) {
    return actor->def->attacks;
}

u8 Enemy_GetHpVariance(Actor *actor) {
    return actor->def->hp_variance;
}

f32 Enemy_GetMotionLength(Actor *actor, s32 motion) {
    return Mdl_GetMotionLength(*actor->body->ctl.model, motion & 0xFFFF);
}

s32 Enemy_GetMotion(Actor *actor) {
    return actor->body->ctl.inst->motion_w;
}

s16 Enemy_GetPartMotionBase(Actor *actor, u8 idx) {
    s16 motion;

    if (idx == 0xFF) {
        return 0x40;
    }

    motion = actor->part_defs[idx]->motion_base;
    if (motion == -1) {
        return 0x40;
    }

    return motion;
}

u32 Enemy_GetAreaSpawnId(Actor *actor) {
    u8 area_byte;
    u8 own;
    u8 spawn;
    s32 area;
    u16 spawn_idx;
    MapObjArea **area_ref;
    MapSpawn *spawn_rec;

    own = (actor->own_ids);
    if (own) {
        area = actor->area_id;
    } else {
        area_ref = actor->area;
        if (area_ref) {
            area = (*area_ref)->id;
        } else {
            area = 0;
        }
    }

    area_byte = area;
    if (own) {
        spawn = actor->spawn_id % 100;
    } else {
        area_ref = actor->area;
        spawn_idx = actor->spawn_index;
        spawn_rec = area_ref ? &(*area_ref)->spawns[spawn_idx] : NULL;
        if (spawn_rec) {
            spawn = spawn_rec->id % 100;
        } else {
            spawn = actor->spawn_id % 100;
        }
    }

    return (u16)(spawn + area_byte * 100);
}

u8 Ent_GetTypeByte(u16 *id) {
    return id ? *id : 0xFF;
}

u8 Enemy_GetTargetKind(Actor *actor) {
    return actor->enemy.target_kind;
}

void Enemy_SetTargetKind(Actor *actor, u8 value) {
    actor->enemy.target_kind = value;
}

s8 Enemy_GetSplatterKind(Actor *actor) {
    return actor->enemy.splatter_kind;
}

s8 Enemy_GetLastAttackKind(Actor *actor) {
    return actor->enemy.last_attack_kind;
}

void Enemy_SetLastAttackKind(Actor *actor, s32 value) {
    actor->enemy.last_attack_kind = value;
}

s8 Enemy_GetFloorType(Actor *actor) {
    return actor->enemy.floor_type;
}

void Enemy_SetFloorType(Actor *actor, s8 value) {
    actor->enemy.floor_type = value;
}

s32 Enemy_CanAct(Actor *actor) {
    if ((actor->enemy.remove_pending) != 0) {
        return 0;
    }

    if ((actor->enemy.removed) != 0) {
        return 0;
    }

    if ((actor->enemy.out_of_range) != 0) {
        return 0;
    }

    if (game_settings.enemy_visibility && (actor->enemy.visibility == 0.0f) &&
            (actor->def->move.base_visibility == 0.0f)) {
        return 0;
    }

    return 1;
}

void Enemy_SyncPosition(Actor *actor) {
    if (actor->enemy.air_state < ENEMY_AIR_HOVER) {
        if (actor->enemy.on_ground) {
            actor->enemy.floor_y = actor->body->ctl.body->pos.y;
        }
    } else {
        actor->enemy.floor_y = actor->body->ctl.body->pos.y;
    }
}

f32 Enemy_GetHeightAboveFloor(Actor *actor) {
    f32 height;

    height = actor->body->ctl.body->pos.y - actor->enemy.floor_y;
    if (height < 0.0f) {
        height = 0.0f;
    }

    return height;
}

void Enemy_SetActionFlags(Actor *actor, u8 set, s32 flags) {
    actor->enemy.action_flags[set] = flags;
}

u16 Enemy_GetActionFlags(Actor *actor) {
    return actor->enemy.action_flags[actor->enemy.motion_set];
}

void Enemy_SetRevealTimer(Actor *actor, f32 value) {
    actor->enemy.reveal_timer = value;
}

f32 Enemy_GetLookBlend(Actor *actor) {
    return actor->enemy.look_blend;
}

void Enemy_SetFadeInTime(Actor *actor, f32 value) {
    actor->enemy.fade_in_time = value;
}

f32 Enemy_GetStatusPulse(Actor *actor) {
    return actor->enemy.status_pulse;
}

void Enemy_SetFade(Actor *actor, f32 value) {
    actor->enemy.fade = value;
}

void Enemy_SetAlphaTarget(Actor *actor, f32 value) {
    actor->enemy.alpha_target = value;
}

void Enemy_SetForceVisible(Actor *actor, u8 value) {
    actor->enemy.force_visible = value;
}

void Enemy_SetAiStopsOnDeath(Actor *actor, u8 value) {
    actor->enemy.ai_stops_on_death = value;
}

u64 Enemy_GetAiStopsOnDeath(Actor *actor) {
    return actor->enemy.ai_stops_on_death;
}

u64 Enemy_GetStatusTint(Actor *actor) {
    return actor->enemy.status_tint;
}

void Enemy_AddStatusFlags(Actor *actor, u8 flags) {
    actor->enemy.status |= flags;
    if (flags) {
        actor->enemy.revealed = 1;
    }

    if ((u8)flags & ENEMY_STATUS_POISON) {
        actor->enemy.status_tint = 0;
    }

    if ((u8)flags & ENEMY_STATUS_DARK) {
        actor->enemy.status_tint = 1;
    }

    if ((u8)flags & ENEMY_STATUS_CURSE) {
        actor->enemy.status_tint = 2;
    }

    if ((u8)flags & ENEMY_STATUS_SEAL) {
        actor->enemy.status_tint = 3;
    }
}

u8 Enemy_GetStatus(Actor *actor) {
    return actor->enemy.status;
}

void Enemy_SetIgnorePlayer(Actor *actor, u8 value) {
    actor->enemy.ignore_player = value;
}

u64 Enemy_IsIgnoringPlayer(Actor *actor) {
    return actor->enemy.ignore_player;
}

void Enemy_SetFadingIn(Actor *actor, s32 value) {
    actor->enemy.fading_in = value;
}

void Enemy_SetSightTick(Actor *actor, s32 value) {
    actor->enemy.sight_tick = value;
}

u64 Enemy_IsSightTick(Actor *actor) {
    return actor->enemy.sight_tick;
}

void Enemy_SetHitWall(Actor *actor, s32 value) {
    actor->enemy.hit_wall = value;
}

s32 Enemy_HasHitWall(Actor *actor) {
    return actor->enemy.hit_wall;
}

void Enemy_SetHitActor(Actor *actor, s32 value) {
    actor->enemy.hit_actor = value;
}

s32 Enemy_HasHitActor(Actor *actor) {
    return actor->enemy.hit_actor;
}

void Enemy_SetBonusStats(Actor *actor, s32 value) {
    actor->enemy.bonus_stats = value;
}

void Enemy_SetNoReward(Actor *actor, s32 value) {
    actor->enemy.no_reward = value;
}

void Enemy_SetNoDrops(Actor *actor, s32 value) {
    actor->enemy.no_drops = value;
}

void Enemy_SetAirState(Actor *actor, u8 value) {
    actor->enemy.air_state = value;
}

u64 Enemy_GetAirState(Actor *actor) {
    return actor->enemy.air_state;
}

void Enemy_SetOnGround(Actor *actor, s32 value) {
    actor->enemy.on_ground = value;
}

u64 Enemy_IsOnGround(Actor *actor) {
    return actor->enemy.on_ground;
}

void Enemy_SetOneHitKill(Actor *actor, s32 value) {
    actor->enemy.one_hit_kill = value;
}

u64 Enemy_IsOneHitKill(Actor *actor) {
    return actor->enemy.one_hit_kill;
}

void Enemy_SetRemovePending(Actor *actor, s32 value) {
    actor->enemy.remove_pending = value;
}

void Enemy_SetDying(Actor *actor, u8 value) {
    if (actor->enemy.dying != value) {
        actor->enemy.dying = value;
        actor->enemy.fade = 1.0f;
    }
}

u64 Enemy_IsDying(Actor *actor) {
    return actor->enemy.dying;
}

u64 Enemy_IsRemoved(Actor *actor) {
    return actor->enemy.removed;
}

void Enemy_SetAlwaysActive(Actor *actor, u8 value) {
    actor->enemy.always_active = value;
}

void Enemy_SetNoWallCollision(Actor *actor, u8 value) {
    actor->enemy.no_wall_collision = value;
}

u64 Enemy_GetNoWallCollision(Actor *actor) {
    return actor->enemy.no_wall_collision;
}

void Enemy_SetNoActorCollision(Actor *actor, u8 value) {
    actor->enemy.no_actor_collision = value;
}

s32 Enemy_GetNoActorCollision(Actor *actor) {
    return actor->enemy.no_actor_collision;
}

void Enemy_SetNoObjectCollision(Actor *actor, u8 value) {
    actor->enemy.no_object_collision = value;
}

u64 Enemy_GetNoObjectCollision(Actor *actor) {
    return actor->enemy.no_object_collision;
}

void Enemy_SetImmovable(Actor *actor, u8 value) {
    actor->enemy.immovable = value;
}

u64 Enemy_IsImmovable(Actor *actor) {
    return actor->enemy.immovable;
}

void Enemy_SetInMotion(Actor *actor, u8 value) {
    actor->enemy.in_motion = value;
}

u64 Enemy_IsInMotion(Actor *actor) {
    return actor->enemy.in_motion;
}

void Enemy_SetEndMotion(Actor *actor, s32 value) {
    actor->enemy.end_motion = value;
}

u64 Enemy_GetEndMotion(Actor *actor) {
    return actor->enemy.end_motion;
}

void Enemy_SetUnk1Bit4IfIdle(Actor *actor, s32 value) {
    if (!actor->enemy.in_motion) {
        actor->enemy.unk_1_4 = value;
    }
}

u64 Enemy_GetUnk1Bit4(Actor *actor) {
    return actor->enemy.unk_1_4;
}

void Enemy_SetUnk1Bit3IfIdle(Actor *actor, s32 value) {
    if (!actor->enemy.in_motion) {
        actor->enemy.unk_1_3 = value;
    }
}

u64 Enemy_GetUnk1Bit3(Actor *actor) {
    return actor->enemy.unk_1_3;
}

void Enemy_SetCameraFocus(Actor *actor, s32 value) {
    actor->enemy.camera_focus = value;
}

s32 Enemy_HasCameraFocus(Actor *actor) {
    return actor->enemy.camera_focus;
}

void Enemy_SetTalkable(Actor *actor, u8 value) {
    actor->enemy.talkable = value;
}

u64 Enemy_IsTalkable(Actor *actor) {
    return actor->enemy.talkable;
}

void Enemy_SetTargetingPlayer(Actor *actor, s32 value) {
    actor->enemy.targeting_player = value;
}

u32 Enemy_IsTargetingPlayer(Actor *actor) {
    return actor->enemy.targeting_player;
}

void Enemy_SetFrameUnhittable(Actor *actor, s32 value) {
    actor->enemy.frame_unhittable = value;
}

u64 Enemy_IsFrameUnhittable(Actor *actor) {
    return actor->enemy.frame_unhittable;
}

void Enemy_SetFrameInvulnerable(Actor *actor, s32 value) {
    actor->enemy.frame_invulnerable = value;
}

u64 Enemy_IsFrameInvulnerable(Actor *actor) {
    return actor->enemy.frame_invulnerable;
}

void Enemy_SetInvulnerable(Actor *actor, u8 value) {
    actor->enemy.invulnerable = value;
}

s32 Enemy_IsInvulnerable(Actor *actor) {
    return actor->enemy.invulnerable;
}

void Enemy_SetAltEvents(Actor *actor, u8 value) {
    actor->enemy.alt_events = value;
}

u64 Enemy_GetAltEvents(Actor *actor) {
    return actor->enemy.alt_events;
}

void Enemy_SetAttackActive(Actor *actor, s32 value) {
    actor->enemy.attack_active = value;
}

u64 Enemy_GetAttackActive(Actor *actor) {
    return actor->enemy.attack_active;
}

void Enemy_SetMode(Actor *actor, u8 mode) {
    actor->enemy.mode = mode;
    if (mode < 4) {
        actor->enemy.move_mode = mode;
    }
}

void Enemy_SetUnk0Bit2(Actor *actor, u8 value) {
    actor->enemy.unk_0_2 = value;
}

void Enemy_SetUnk0Bit1(Actor *actor, u8 value) {
    actor->enemy.unk_0_1 = value;
}

void Enemy_SetMotionSet(Actor *actor, u8 value) {
    actor->enemy.motion_set = value;
}

s32 Enemy_GetMotionSet(Actor *actor) {
    return actor->enemy.motion_set;
}

u32 Enemy_PartSwitchesMotionSet(Actor *actor, u8 idx) {
    return actor->part_defs[idx]->switches_motion_set;
}
