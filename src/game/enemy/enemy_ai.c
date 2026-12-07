#include "game/enemy.h"
#include "game/entity.h"
#include "sdk/string.h"

static inline void Enemy_RunMoveCmdInline(Actor *actor, s32 cmd) {
    if (Enemy_GetAltEvents(actor)) {
        Enemy_ExecMoveCmd(actor, cmd);
    } else {
        Enemy_ExecMoveCmdInt(actor, cmd);
    }

    Enemy_UpdateMovement(actor);
    actor->enemy.move_timer = u2f(actor->enemy.move_interval) / 10.0f;
}

void Enemy_UpdateAI(Actor *actor, f32 dt) {
    f32 dist, cos_angle, dy;
    f32 hit_threshold, hit_extent, hit_dist;
    f32 hit_angle;
    s32 in_home;
    u8 move;
    u8 target;

    if (Enemy_GetAiStopsOnDeath(actor) && Enemy_IsDead(actor)) {
        return;
    }

    in_home = (u8)Enemy_IsInHomeArea(actor, NULL);
    target = Enemy_SelectTarget(actor, &dist, &cos_angle, &dy);
    EnemyScr_AIUpdate(actor, target, dist, cos_angle, dy, dt);
    hit_angle = Combat_CalcHitAngle(actor, &hit_threshold, &hit_extent, &hit_dist);
    actor->enemy.targeting_state = EnemyScr_GetTargeting(actor, actor->enemy.targeting_state,
            Enemy_IsTargetingPlayer(actor), hit_angle, hit_threshold, hit_extent, hit_dist);
    actor->enemy.move_timer -= dt;
    if (actor->enemy.move_timer <= 0.0f) {
        if (Enemy_GetAltEvents(actor)) {
            Enemy_ExecMoveCmd(actor, 0);
        } else {
            Enemy_ExecMoveCmdInt(actor, 0);
        }

        if (!Enemy_IsDead(actor) && !(u8)in_home) {
            Enemy_CopyHomePos(actor, &actor->enemy.goal_pos);
            Enemy_CopyHomeRot(actor, &actor->enemy.goal_rot);
            actor->enemy.move_interval = 0xFA;
        }

        Enemy_UpdateMovement(actor);
        actor->enemy.move_timer = u2f(actor->enemy.move_interval) / 10.0f;
    }

    if ((u8)Enemy_TurnTowardTarget(actor, dt)) {
        move = Enemy_UpdateMovement(actor);
        if (move == 1) {
            Enemy_RunMoveCmdInline(actor, 1);
        } else if (move == 2) {
            Enemy_RunMoveCmdInline(actor, 2);
        }
    }
}

void Enemy_InitState(Actor *actor) {
    EnemyState *state;
    Attack *attacks;
    u32 max_hp;
    u32 loss;
    u32 roll;

    state = &actor->enemy;
    memset(state, 0, sizeof(EnemyState));
    Enemy_UpdateModelMatrix(actor);
    state->flag_words[0] = 0;
    state->flag_words[1] = 0;
    state->motion_set = 0;
    state->unk_0_1 = 0;
    state->unk_0_2 = 0;
    state->mode = 0;
    state->alt_events = 0;
    state->invulnerable = 0;
    state->talkable = 0;
    state->camera_focus = 0;
    state->unk_1_3 = 0;
    state->unk_1_4 = 0;
    state->in_motion = 0;
    state->immovable = 0;
    state->no_object_collision = 0;
    state->no_actor_collision = 0;
    state->no_wall_collision = 0;
    state->always_active = 0;
    state->removed = 0;
    state->one_hit_kill = 0;
    state->air_state =
            (Enemy_GetMoveParams(actor)->unk_1C_0 == 2) ? ENEMY_AIR_SCRIPT : ENEMY_AIR_GROUND;
    state->spawn_frames = 0;
    state->dying = 0;
    state->remove_pending = 0;
    state->move_mode = 0;
    state->no_drops = 0;
    state->bonus_stats = 0;
    state->hit_actor = 0;
    state->hit_wall = 0;
    state->sight_tick = 0;
    state->fading_in = 0;
    state->ignore_player = 0;
    state->ai_stops_on_death = 1;
    state->force_visible = 0;
    state->revealed = 0;
    state->status = 0;
    state->status_tint = 0;
    state->mode_motion = 0;
    state->end_motion = 0;
    state->jump_pending = 0;
    state->no_reward = 0;
    state->frame_invulnerable = 0;
    state->frame_unhittable = 0;
    state->targeting_player = 0;
    state->out_of_range = 0;
    state->innate_poison = 0;
    state->innate_dark = 0;
    state->innate_curse = 0;
    state->innate_seal = 0;
    state->anim_frozen = 0;
    state->flash = 0;
    state->alpha_target = 1.0f;
    state->alpha = 1.0f;
    state->fade = 1.0f;
    state->status_pulse = 0.0f;
    state->fade_in_time = 1.0f;
    state->look_blend = 0.0f;
    state->poison_timer = 0.0f;
    state->visibility = 1.0f;
    state->reveal_timer = 0.0f;
    state->floor_y = Enemy_GetPositionPtr(actor)->y;
    state->attack_cooldown[0] = 0.0f;
    state->attack_flags[0] = 0;
    state->attack_cooldown[1] = 0.0f;
    state->attack_flags[1] = 0;
    state->attack_cooldown[2] = 0.0f;
    state->attack_flags[2] = 0;
    state->attack_cooldown[3] = 0.0f;
    state->attack_flags[3] = 0;
    state->attack_cooldown[4] = 0.0f;
    state->attack_flags[4] = 0;
    state->attack_cooldown[5] = 0.0f;
    state->attack_flags[5] = 0;
    state->attack_cooldown[6] = 0.0f;
    state->attack_flags[6] = 0;
    /* retail clears an eighth cooldown, one past the end: the first four attack_flags */
    *(f32 *)state->attack_flags = 0.0f;
    state->unk_53 = 0;
    state->attack_dist = 0;
    state->floor_type = -1;
    state->splatter_kind = -1;
    state->last_attack_kind = -1;
    state->target_kind = ENEMY_TARGET_PLAYER;
    state->move_kind = 0;
    state->unk_61 = 0;
    state->turn_speed = 2;
    state->move_interval = 10;
    state->move_timer = 0.0f;
    Enemy_CopyPosition(actor, &state->goal_pos);
    Enemy_CopyRotation(actor, &state->goal_rot);
    Enemy_CopyPosition(actor, &state->route_pos);
    Enemy_CopyRotation(actor, &state->route_rot);
    Enemy_CopyPosition(actor, &state->home_pos);
    Enemy_CopyRotation(actor, &state->home_rot);
    Enemy_CopyPosition(actor, &state->target_pos);
    Enemy_CopyRotation(actor, &state->target_rot);
    state->wall_push.x = 0.0f;
    state->wall_push.y = 0.0f;
    state->wall_push.z = 0.0f;
    state->wall_push.w = 0.0f;
    attacks = Enemy_GetAttacks(actor);
    state->near_range = attacks[7].min_range;
    state->far_range = attacks[7].max_range;
    state->action_flags[0] = 0;
    state->action_flags[1] = 0;
    state->hits_taken = 0;
    state->hits_landed = 0;
    state->hp_change = 0;
    state->home_extent = 0.0f;
    state->waypoint = 0xFF;
    state->targeting_state = 0;
    state->motion = -1;
    state->next_motion = -1;
    state->next_blend_adjust = 0;
    state->next_blend_adjust_b = 0;
    state->next_motion_flags = 0;
    Enemy_CopyPosition(actor, &state->head_pos);
    Enemy_CopyPosition(actor, &state->body_pos);
    Enemy_CopyPosition(actor, &state->camera_target);
    max_hp = Enemy_GetMaxHp(actor);
    max_hp *= Enemy_GetHpVariance(actor);
    roll = Rand_Range(100);
    loss = roll * max_hp;
    Enemy_AddHp(actor, -(loss / 10000));
    Enemy_SetUnk1Bit3IfIdle(actor, 1);
    Enemy_SetFadingIn(actor, 1);
    Enemy_SetFadeInTime(actor, 0.5f);
    Enemy_SetFade(actor, 0.0f);
    if (actor->area == 0) {
        actor->spawn_id = enemy_next_spawn_id;
        enemy_next_spawn_id++;
    }

    EnemyScr_EventInit(actor);
}

u8 enemy_next_spawn_id;
