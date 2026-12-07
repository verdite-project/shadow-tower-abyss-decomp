#include "game/map.h"
#include "game/enemy.h"
#include "game/player.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/math.h"
#include "game/entity.h"
#include "game/sound.h"
#include "game/effect.h"
#include "game/enemy_id.h"

/* Retail puts this local in a 16-byte aligned stack slot. */
typedef struct {
    Vec *p;
    s32 pad[2];
} QP __attribute__((aligned(16)));

Float2 enemy_se_radius = { 5000.0f, 0.0f };

/* As this unit calls them: the callers disagree on u8/s16 versus s32, so no header has them. */
void Enemy_Kill(Actor *, u8);
u8 Ent_GetTypeByte(u16 *);
s32 Enemy_GetCollider(Actor *, u8, Vec **, Vec **);

Vec *Enemy_GetCameraTargetPtr(Actor *actor) {
    return &actor->enemy.camera_target;
}

Vec *Enemy_GetBodyPosPtr(Actor *actor) {
    return &actor->enemy.body_pos;
}

Vec *Enemy_GetHeadPosPtr(Actor *actor) {
    return &actor->enemy.head_pos;
}

f32 Enemy_GetAngleToPlayer(Actor *actor) {
    Vec delta;
    f32 yaw;
    f32 unused;
    f32 angle;

    yaw = Player_GetRotationPtr()->y;
    Player_CopyPosition(&delta);
    sceVu0SubVector(&delta, &actor->body->ctl.body->pos, &delta);
    angle = PI + atan2f(delta.x, delta.z);
    angle = WRAP(angle);
    yaw = WRAP(yaw);
    yaw = angle - yaw;
    if (yaw > PI) {
        yaw -= TWO_PI;
    }

    if (yaw < -PI) {
        yaw += TWO_PI;
    }

    yaw /= PI;

    return yaw;
}

f32 Enemy_GetYawToPlayer(Actor *actor) {
    f32 yaw;
    f32 angle;
    Vec delta;

    yaw = actor->body->ctl.body->rot.y;
    Player_CopyPosition(&delta);
    sceVu0SubVector(&delta, &delta, &actor->body->ctl.body->pos);
    angle = PI + atan2f(delta.x, delta.z);
    angle = WRAP(angle) - yaw;
    if (!(angle <= PI)) {
        angle -= TWO_PI;
    }

    if (angle < -PI) {
        angle += TWO_PI;
    }

    angle /= PI;

    return angle;
}

f32 Enemy_GetDistToPlayer(Actor *actor) {
    Vec delta;

    Player_CopyPosition(&delta);
    sceVu0SubVector(&delta, &delta, &actor->body->ctl.body->pos);

    return sqrtf(sceVu0InnerProduct(&delta, &delta));
}

void Enemy_CopyTargetRot(Actor *actor, Vec *out) {
    sceVu0CopyVector(out, &actor->enemy.target_rot);
}

void Enemy_CopyTargetPos(Actor *actor, Vec *out) {
    sceVu0CopyVector(out, &actor->enemy.target_pos);
}

Vec *Enemy_GetHomeRotPtr(Actor *actor) {
    return &actor->enemy.home_rot;
}

void Enemy_CopyHomeRot(Actor *actor, Vec *out) {
    sceVu0CopyVector(out, &actor->enemy.home_rot);
}

Vec *Enemy_GetHomePosPtr(Actor *actor) {
    return &actor->enemy.home_pos;
}

void Enemy_CopyHomePos(Actor *actor, Vec *out) {
    sceVu0CopyVector(out, &actor->enemy.home_pos);
}

void Enemy_GetRightVector(Actor *actor, Vec *out) {
    f32 yaw = actor->body->ctl.body->rot.y;

    yaw += HALF_PI;
    out->x = -sinf(yaw);
    out->y = 0.0f;
    out->z = -cosf(yaw);
}

void Enemy_GetForwardVector(Actor *actor, Vec *out) {
    f32 yaw;

    yaw = actor->body->ctl.body->rot.y;
    out->x = -sinf(yaw);
    out->y = 0.0f;
    out->z = -cosf(yaw);
}

Vec *Enemy_GetRotationPtr(Actor *actor) {
    return &actor->body->ctl.body->rot;
}

void Enemy_CopyRotation(Actor *actor, Vec *out) {
    sceVu0CopyVector(out, &actor->body->ctl.body->rot);
}

Vec *Enemy_GetPositionPtr(Actor *actor) {
    return &actor->body->ctl.body->pos;
}

void Enemy_CopyPosition(Actor *actor, Vec *out) {
    sceVu0CopyVector(out, &actor->body->ctl.body->pos);
}

static inline u32 cv(f32 x) {
    return (u32)x;
}

#define H(a) (*(a)->script)

u8 EnemyScr_GetTargeting(
        Actor *actor, s32 prev, u32 targeting, f32 angle, f32 threshold, f32 extent, f32 dist) {
    s32 id;

    id = Script_SendEvent(H(actor), SCRIPT_EVENT_ENEMY_TARGETING, actor);
    Script_SetArgU8(H(actor), id, 0, prev);
    if (angle > 1.0f) {
        angle = 1.0f;
    }

    if (angle < 0.0f) {
        angle = 0.0f;
    }

    Script_SetArgU8(H(actor), id, 1, cv(100.0f * angle));
    if (threshold > 1.2f) {
        threshold = 1.2f;
    }

    Script_SetArgU8(H(actor), id, 2, cv(100.0f * threshold));
    if (extent > 1.2f) {
        extent = 1.2f;
    }

    Script_SetArgU8(H(actor), id, 3, cv(100.0f * extent));
    Script_SetArgU16(H(actor), id, 4, dist);
    Script_SetArgU8(H(actor), id, 5, targeting);
    while ((s8)Script_RunEvent(H(actor), id) != 0) {
    }

    return Script_GetResultU8(H(actor), id, 0);
}

void EnemyScr_GetActionBias(
        Actor *actor, s8 *bias, u32 angle_class, u32 yaw_class, u32 range_class) {
    s32 id;

    id = Script_SendEvent(H(actor), SCRIPT_EVENT_ENEMY_ACTION_BIAS, actor);
    Script_SetArgS8(H(actor), id, 0, bias[0]);
    Script_SetArgS8(H(actor), id, 1, bias[1]);
    Script_SetArgS8(H(actor), id, 2, bias[2]);
    Script_SetArgS8(H(actor), id, 3, bias[3]);
    Script_SetArgS8(H(actor), id, 4, bias[4]);
    Script_SetArgS8(H(actor), id, 5, bias[5]);
    Script_SetArgS8(H(actor), id, 6, bias[6]);
    Script_SetArgU8(H(actor), id, 7, angle_class);
    Script_SetArgU8(H(actor), id, 8, yaw_class);
    Script_SetArgU8(H(actor), id, 9, range_class);
    while ((s8)Script_RunEvent(H(actor), id) != 0) {
    }

    bias[0] = Script_GetResultS8(H(actor), id, 0);
    bias[1] = Script_GetResultS8(H(actor), id, 1);
    bias[2] = Script_GetResultS8(H(actor), id, 2);
    bias[3] = Script_GetResultS8(H(actor), id, 3);
    bias[4] = Script_GetResultS8(H(actor), id, 4);
    bias[5] = Script_GetResultS8(H(actor), id, 5);
    bias[6] = Script_GetResultS8(H(actor), id, 6);
}

static inline u16 EnemyScr_PackMoveInline(u16 lo, u16 hi) {
    return (u8)lo | ((u8)hi << 8);
}

u16 EnemyScr_GetMoveCmdAlt(Actor *actor, s32 cmd, f32 *out_x, f32 *out_y, f32 *out_z) {
    s32 query;
    s32 move;
    u16 kinds;

    move = Script_SendEvent(H(actor), SCRIPT_EVENT_ENEMY_MOVE_CMD_ALT, actor);
    query = Script_SendEvent(H(actor), SCRIPT_EVENT_ENEMY_HIDDEN, actor);
    Script_SetArgU8(H(actor), query, 0, 0);
    while ((s8)Script_RunEvent(H(actor), query) != 0) {
    }

    if ((u8)Script_GetResultU8(H(actor), query, 0) != 0) {
        Script_SetArgU8(H(actor), move, 0, 1);
        Script_SetArgU8(H(actor), move, 1, 1);
        Script_SetArgU8(H(actor), move, 2, cmd);
        Script_SetArgF32(H(actor), move, 3, Enemy_GetPositionPtr(actor)->x);
        Script_SetArgF32(H(actor), move, 4, Enemy_GetPositionPtr(actor)->z);
        Script_SetArgF32(H(actor), move, 5, Enemy_GetRotationPtr(actor)->y);
    } else {
        Script_SetArgU8(H(actor), move, 0, 8);
        Script_SetArgU8(H(actor), move, 1, 6);
        Script_SetArgU8(H(actor), move, 2, cmd);
        Script_SetArgF32(H(actor), move, 3, Enemy_GetHomePosPtr(actor)->x);
        Script_SetArgF32(H(actor), move, 4, Enemy_GetHomePosPtr(actor)->z);
        Script_SetArgF32(H(actor), move, 5, Enemy_GetHomeRotPtr(actor)->y);
    }

    while ((s8)Script_RunEvent(H(actor), move) != 0) {
    }

    query = (u8)Script_GetResultU8(H(actor), move, 0);
    kinds = EnemyScr_PackMoveInline(query, (u8)Script_GetResultU8(H(actor), move, 1));
    if (out_x) {
        *out_x = Script_GetResultF32(H(actor), move, 3);
    }

    if (out_y) {
        *out_y = Script_GetResultF32(H(actor), move, 4);
    }

    if (out_z) {
        *out_z = Script_GetResultF32(H(actor), move, 5);
    }

    return kinds;
}

void EnemyScr_GetGroundHeight(Actor *actor, u8 *out_mode, f32 *out_max_step, f32 *out_dy) {
    s32 h;

    h = Script_SendEvent(H(actor), SCRIPT_EVENT_ENEMY_GROUND_HEIGHT, actor);
    Script_SetArgU8(H(actor), h, 0, 0);
    Script_SetArgF32(H(actor), h, 1, 2.0f);
    Script_SetArgF32(H(actor), h, 2, 0.0f);
    while ((s8)Script_RunEvent(H(actor), h) != 0) {
    }

    if (out_mode) {
        *out_mode = Script_GetResultU8(H(actor), h, 0);
    }

    if (out_max_step) {
        *out_max_step = Script_GetResultF32(H(actor), h, 1);
    }

    if (out_dy) {
        *out_dy = Script_GetResultF32(H(actor), h, 2);
    }
}

void EnemyScr_DeathEnd(Actor *actor) {
    s32 h = Script_SendEvent(*actor->script, SCRIPT_EVENT_ENEMY_DEATH_END, actor);

    while ((s8)(s32)(s8)Script_RunEvent(*actor->script, h)) {
    }
}

s32 EnemyScr_IsAlwaysActive(Actor *actor) {
    s32 h = Script_SendEvent(*actor->script, SCRIPT_EVENT_ENEMY_ALWAYS_ACTIVE, actor);

    Script_SetArgU8(*actor->script, h, 0, 0);
    while ((s8)(s32)(s8)Script_RunEvent(*actor->script, h)) {
    }

    return (u8)Script_GetResultU8(*actor->script, h, 0);
}

s32 EnemyScr_IsHidden(Actor *actor) {
    s32 h = Script_SendEvent(*actor->script, SCRIPT_EVENT_ENEMY_HIDDEN, actor);

    Script_SetArgU8(*actor->script, h, 0, 0);
    while ((s8)(s32)(s8)Script_RunEvent(*actor->script, h)) {
    }

    return (u8)Script_GetResultU8(*actor->script, h, 0);
}

void EnemyScr_SendMessage(u8 area_id, u8 spawn_id, u32 sender, u32 value) {
    s32 it;
    Actor *actor;
    s32 h;

    it = 0;
    actor = ActorList_Next(&it);
    while (actor != NULL) {
        if (!Actor_IsPlayer(actor) && area_id == Enemy_GetAreaId(actor) &&
                spawn_id == (u8)Enemy_GetSpawnId(actor)) {
            h = Script_SendEvent(H(actor), SCRIPT_EVENT_ENEMY_MESSAGE, actor);
            Script_SetArgU8(H(actor), h, 0, sender);
            Script_SetArgU8(H(actor), h, 1, value);
            while ((s8)(s32)(s8)Script_RunEvent(H(actor), h)) {
            }

            return;
        }

        actor = ActorList_Next(&it);
    }
}

void EnemyScr_BroadcastMessage(u8 area_id, u8 group, u32 sender, u32 value) {
    s32 it;
    Actor *actor;
    s32 id;

    it = 0;
    actor = ActorList_Next(&it);
    if (actor != NULL) {
        do {
            if (!Actor_IsPlayer(actor) && Enemy_GetAreaId(actor) == area_id &&
                    (u8)Enemy_GetSpawnGroup(actor) == group) {
                id = Script_SendEvent(H(actor), SCRIPT_EVENT_ENEMY_MESSAGE, actor);
                Script_SetArgU8(H(actor), id, 0, sender);
                Script_SetArgU8(H(actor), id, 1, value);
                while ((s8)Script_RunEvent(H(actor), id) != 0) {
                }
            }

            actor = ActorList_Next(&it);
        } while (actor != NULL);
    }
}

void EnemyScr_CameraFocus(Actor *actor) {
    s32 h = Script_SendEvent(*actor->script, SCRIPT_EVENT_ENEMY_CAMERA_FOCUS, actor);

    while ((s8)(s32)(s8)Script_RunEvent(*actor->script, h)) {
    }
}

void EnemyScr_OnDeath(Actor *actor, s32 cause) {
    s32 h = Script_SendEvent(*actor->script, SCRIPT_EVENT_ENEMY_DEATH, actor);

    Script_SetArgU8(*actor->script, h, 0, cause);
    while ((s8)(s32)(s8)Script_RunEvent(*actor->script, h)) {
    }
}

u32 EnemyScr_MotionEndAlt(Actor *actor) {
    s32 h = Script_SendEvent(*actor->script, SCRIPT_EVENT_ENEMY_MOTION_END_ALT, actor);

    Script_SetArgU8(*actor->script, h, 0, 0);
    while ((s8)(s32)(s8)Script_RunEvent(*actor->script, h)) {
    }

    return (u8)Script_GetResultU8(*actor->script, h, 0);
}

u8 EnemyScr_BroadcastQuery(u32 param0, u32 param1) {
    s32 it;
    u8 count;
    Actor *actor;
    s32 area_id;
    s32 id;
    u8 type;

    count = 0;
    it = 0;
    actor = ActorList_Next(&it);
    if (actor != NULL) {
        do {
            if (!Actor_IsPlayer(actor)) {
                area_id = (u8)Enemy_GetAreaId(actor);
                type = Ent_GetTypeByte((u16 *)actor);
                if (type >= ENEMY_NEGA_MORDOLLY && type <= ENEMY_GARE_MORDOLL &&
                        !Enemy_IsDead(actor)) {
                    id = Script_SendEvent(H(actor), SCRIPT_EVENT_ENEMY_NOTIFY, actor);
                    Script_SetArgU8(H(actor), id, 0, 0);
                    Script_SetArgU8(H(actor), id, 1, area_id);
                    Script_SetArgU8(H(actor), id, 2, param0);
                    Script_SetArgU8(H(actor), id, 3, param1);
                    while ((s8)Script_RunEvent(H(actor), id) != 0) {
                    }

                    count += (u8)Script_GetResultU8(H(actor), id, 0);
                }
            }

            actor = ActorList_Next(&it);
        } while (actor != NULL);
    }

    return count;
}

u8 EnemyScr_Notify(Actor *actor, u32 area_id, u32 param0, u32 param1) {
    s32 id;

    id = Script_SendEvent(H(actor), SCRIPT_EVENT_ENEMY_NOTIFY, actor);
    Script_SetArgU8(H(actor), id, 0, 0);
    Script_SetArgU8(H(actor), id, 1, area_id);
    Script_SetArgU8(H(actor), id, 2, param0);
    Script_SetArgU8(H(actor), id, 3, param1);
    while ((s8)Script_RunEvent(H(actor), id) != 0) {
    }

    return Script_GetResultU8(H(actor), id, 0);
}

u8 EnemyScr_Talk(Actor *actor) {
    s32 h = Script_SendEvent(*actor->script, SCRIPT_EVENT_ENEMY_TALK, actor);

    Script_SetArgU8(*actor->script, h, 0, 0);
    while ((s8)(s32)(s8)Script_RunEvent(*actor->script, h)) {
    }

    return (u8)Script_GetResultU8(*actor->script, h, 0);
}

u16 EnemyScr_GetMoveCmd(Actor *actor, s32 cmd, f32 *out_x, f32 *out_y, f32 *out_z) {
    s32 query;
    s32 move;
    u16 kinds;

    move = Script_SendEvent(H(actor), SCRIPT_EVENT_ENEMY_MOVE_CMD, actor);
    query = Script_SendEvent(H(actor), SCRIPT_EVENT_ENEMY_HIDDEN, actor);
    Script_SetArgU8(H(actor), query, 0, 0);
    while ((s8)Script_RunEvent(H(actor), query) != 0) {
    }

    if ((u8)Script_GetResultU8(H(actor), query, 0) != 0) {
        Script_SetArgU8(H(actor), move, 0, 1);
        Script_SetArgU8(H(actor), move, 1, 1);
        Script_SetArgU8(H(actor), move, 2, cmd);
        Script_SetArgF32(H(actor), move, 3, Enemy_GetPositionPtr(actor)->x);
        Script_SetArgF32(H(actor), move, 4, Enemy_GetPositionPtr(actor)->z);
        Script_SetArgF32(H(actor), move, 5, Enemy_GetRotationPtr(actor)->y);
    } else {
        Script_SetArgU8(H(actor), move, 0, 8);
        Script_SetArgU8(H(actor), move, 1, 6);
        Script_SetArgU8(H(actor), move, 2, cmd);
        Script_SetArgF32(H(actor), move, 3, Enemy_GetHomePosPtr(actor)->x);
        Script_SetArgF32(H(actor), move, 4, Enemy_GetHomePosPtr(actor)->z);
        Script_SetArgF32(H(actor), move, 5, Enemy_GetHomeRotPtr(actor)->y);
    }

    while ((s8)Script_RunEvent(H(actor), move) != 0) {
    }

    query = (u8)Script_GetResultU8(H(actor), move, 0);
    kinds = EnemyScr_PackMoveInline(query, (u8)Script_GetResultU8(H(actor), move, 1));
    if (out_x) {
        *out_x = Script_GetResultF32(H(actor), move, 3);
    }

    if (out_y) {
        *out_y = Script_GetResultF32(H(actor), move, 4);
    }

    if (out_z) {
        *out_z = Script_GetResultF32(H(actor), move, 5);
    }

    return kinds;
}

void EnemyScr_Update(Actor *actor, f32 dt) {
    s32 id;

    id = Script_SendEvent(H(actor), SCRIPT_EVENT_ENEMY_UPDATE, actor);
    Script_SetArgF32(H(actor), id, 0, dt);
    while ((s8)Script_RunEvent(H(actor), id) != 0) {
    }
}

void EnemyScr_GetSightWeights(Actor *actor, f32 *out_sight, f32 *out_active, f32 *out_scale_c,
        f32 *out_scale_d, f32 *out_near) {
    s32 h;
    u32 sight_pct, active_pct, pct_c, pct_d, near_pct;

    h = Script_SendEvent(H(actor), SCRIPT_EVENT_ENEMY_SIGHT_WEIGHTS, actor);
    Script_SetArgU8(H(actor), h, 0, 100);
    Script_SetArgU8(H(actor), h, 1, 100);
    Script_SetArgU8(H(actor), h, 2, 100);
    Script_SetArgU8(H(actor), h, 3, 100);
    Script_SetArgU8(H(actor), h, 4, 100);
    while ((s8)Script_RunEvent(H(actor), h) != 0) {
    }

    sight_pct = (u8)Script_GetResultU8(H(actor), h, 0);
    active_pct = (u8)Script_GetResultU8(H(actor), h, 1);
    pct_c = (u8)Script_GetResultU8(H(actor), h, 2);
    pct_d = (u8)Script_GetResultU8(H(actor), h, 3);
    near_pct = (u8)Script_GetResultU8(H(actor), h, 4);
    if (out_sight) {
        *out_sight = sight_pct / 100.0f;
    }

    if (out_active) {
        *out_active = active_pct / 100.0f;
    }

    if (out_scale_c) {
        *out_scale_c = pct_c / 100.0f;
    }

    if (out_scale_d) {
        *out_scale_d = pct_d / 100.0f;
    }

    if (out_near) {
        *out_near = near_pct / 100.0f;
    }

    if (((u8)Enemy_GetStatus(actor) & ENEMY_STATUS_DARK) && out_sight) {
        *out_sight /= 2.0f;
    }
}

void EnemyScr_MotionSetChanged(Actor *actor) {
    s32 h = Script_SendEvent(*actor->script, SCRIPT_EVENT_ENEMY_MOTION_SET_CHANGED, actor);

    while ((s8)(s32)(s8)Script_RunEvent(*actor->script, h)) {
    }
}

void EnemyScr_AIUpdate(Actor *actor, s32 has_target, f32 dist, f32 cos_angle, f32 dy, f32 dt) {
    s32 h;
    u16 dist_u16;
    s32 dy_u16;

    h = Script_SendEvent(*actor->script, SCRIPT_EVENT_ENEMY_AI_UPDATE, actor);
    dist_u16 = (dist < 30000.0f) ? (u16)(u32)dist : 30000;
    dy_u16 = (dy < 30000.0f) ? (u16)(u32)dy : 30000;
    Script_SetArgU8(*actor->script, h, 0, has_target);
    Script_SetArgU16(*actor->script, h, 1, dist_u16);
    Script_SetArgF32(*actor->script, h, 2, cos_angle);
    Script_SetArgF32(*actor->script, h, 3, dt);
    Script_SetArgU16(*actor->script, h, 4, dy_u16);
    while ((s8)(s32)(s8)Script_RunEvent(*actor->script, h)) {
    }
}

void EnemyScr_PartBroken(Actor *actor, s32 part) {
    s32 h = Script_SendEvent(*actor->script, SCRIPT_EVENT_ENEMY_PART_BROKEN, actor);

    Script_SetArgU8(*actor->script, h, 0, part);
    while ((s8)(s32)(s8)Script_RunEvent(*actor->script, h)) {
    }
}

void EnemyScr_GetStatScale(
        Actor *actor, f32 *out_a, f32 *out_b, f32 *out_physical, f32 *out_magic) {
    s32 id;
    u32 pct_a, pct_b, physical_pct, magic_pct;

    id = Script_SendEvent(H(actor), SCRIPT_EVENT_ENEMY_STAT_SCALE, actor);
    Script_SetArgU8(H(actor), id, 0, 100);
    Script_SetArgU8(H(actor), id, 1, 100);
    Script_SetArgU8(H(actor), id, 2, 100);
    Script_SetArgU8(H(actor), id, 3, 100);
    while ((s8)Script_RunEvent(H(actor), id) != 0) {
    }

    pct_a = (u8)Script_GetResultU8(H(actor), id, 0);
    pct_b = (u8)Script_GetResultU8(H(actor), id, 1);
    physical_pct = (u8)Script_GetResultU8(H(actor), id, 2);
    magic_pct = (u8)Script_GetResultU8(H(actor), id, 3);
    if (out_a) {
        *out_a = u2f(pct_a) / 100.0f;
    }

    if (out_b) {
        *out_b = u2f(pct_b) / 100.0f;
    }

    if (out_physical) {
        *out_physical = u2f(physical_pct) / 100.0f;
    }

    if (out_magic) {
        *out_magic = u2f(magic_pct) / 100.0f;
    }
}

void EnemyScr_OnHit(Actor *actor, s32 attacker_type, s32 hp_percent) {
    s32 id;

    id = Script_SendEvent(H(actor), SCRIPT_EVENT_ENEMY_HIT_TAKEN, actor);
    Script_SetArgU8(H(actor), id, 0, attacker_type);
    Script_SetArgU8(H(actor), id, 1, hp_percent);
    while ((s8)Script_RunEvent(H(actor), id) != 0) {
    }

    Enemy_SetRevealTimer(actor, Enemy_GetRevealTime(actor));
    Enemy_CountHitTaken(actor);
}

void EnemyScr_HitLanded(Actor *actor, s32 target_type) {
    s32 h = Script_SendEvent(*actor->script, SCRIPT_EVENT_ENEMY_HIT_LANDED, actor);

    Script_SetArgU8(*actor->script, h, 0, target_type);
    while ((s8)(s32)(s8)Script_RunEvent(*actor->script, h)) {
    }

    Enemy_CountHitLanded(actor);
}

u8 EnemyScr_Move(Actor *actor, s32 motion) {
    s32 id;

    id = Script_SendEvent(H(actor), SCRIPT_EVENT_ENEMY_MOVE, actor);
    Script_SetArgU8(H(actor), id, 0, 0);
    Script_SetArgS16(H(actor), id, 1, motion);
    while ((s8)Script_RunEvent(H(actor), id) != 0) {
    }

    return Script_GetResultU8(H(actor), id, 0);
}

u8 EnemyScr_Turn(Actor *actor, s32 motion) {
    s32 id;

    id = Script_SendEvent(H(actor), SCRIPT_EVENT_ENEMY_TURN, actor);
    Script_SetArgU8(H(actor), id, 0, 0);
    Script_SetArgS16(H(actor), id, 1, motion);
    while ((s8)Script_RunEvent(H(actor), id) != 0) {
    }

    return Script_GetResultU8(H(actor), id, 0);
}

u8 EnemyScr_Attack(Actor *actor, u8 motion, s32 part) {
    s32 id;

    id = Script_SendEvent(H(actor), SCRIPT_EVENT_ENEMY_ATTACK, actor);
    Script_SetArgU8(H(actor), id, 0, 0);
    Script_SetArgS16(H(actor), id, 1, part);
    Script_SetArgU8(H(actor), id, 2, (u8)part);
    while ((s8)Script_RunEvent(H(actor), id) != 0) {
    }

    return Script_GetResultU8(H(actor), id, 0);
}

u8 EnemyScr_React(Actor *actor, s32 motion) {
    s32 id;

    id = Script_SendEvent(H(actor), SCRIPT_EVENT_ENEMY_REACT, actor);
    Script_SetArgU8(H(actor), id, 0, 0);
    Script_SetArgS16(H(actor), id, 1, motion);
    while ((s8)Script_RunEvent(H(actor), id) != 0) {
    }

    return Script_GetResultU8(H(actor), id, 0);
}

u32 EnemyScr_MotionEnd(Actor *actor) {
    s32 h = Script_SendEvent(*actor->script, SCRIPT_EVENT_ENEMY_MOTION_END, actor);

    Script_SetArgU8(*actor->script, h, 0, 0);
    while ((s8)(s32)(s8)Script_RunEvent(*actor->script, h)) {
    }

    return (u8)Script_GetResultU8(*actor->script, h, 0);
}

u8 EnemyScr_CanHit(Actor *actor, s32 target_type) {
    s32 h = Script_SendEvent(*actor->script, SCRIPT_EVENT_ENEMY_CAN_HIT, actor);

    Script_SetArgU8(*actor->script, h, 0, target_type);
    while ((s8)(s32)(s8)Script_RunEvent(*actor->script, h)) {
    }

    return (u8)Script_GetResultU8(*actor->script, h, 0);
}

void EnemyScr_EventInit(Actor *actor) {
    s32 h = Script_SendEvent(*actor->script, SCRIPT_EVENT_INIT, actor);

    while ((s8)(s32)(s8)Script_RunEvent(*actor->script, h)) {
    }
}

void EnemyScr_GetScriptPath(u8 type, char *path) {
    s32 id;

    sprintf(path, "scr/chrtest_.bin");
    id = type & 0xFF;
    if (id == 0x15) {
        sprintf(path, "scr/chr0021_.bin");
    }

    if (id == 0x16) {
        sprintf(path, "scr/chr0022_.bin");
    }

    if (id == 0x17) {
        sprintf(path, "scr/chr0023_.bin");
    }

    if (id == 0x18) {
        sprintf(path, "scr/chr0024_.bin");
    }

    if (id == 0x19) {
        sprintf(path, "scr/chr0025_.bin");
    }

    if (id == 0x1A) {
        sprintf(path, "scr/chr0026_.bin");
    }

    if (id == 0x1B) {
        sprintf(path, "scr/chr0027_.bin");
    }

    if (id == 0x1C) {
        sprintf(path, "scr/chr0028_.bin");
    }

    if (id == 0x1D) {
        sprintf(path, "scr/chr0029_.bin");
    }

    if (id == 0x1E) {
        sprintf(path, "scr/chr0030_.bin");
    }

    if (id == 0x1F) {
        sprintf(path, "scr/chr0031_.bin");
    }

    if (id == 0x20) {
        sprintf(path, "scr/chr0032_.bin");
    }

    if (id == 0x21) {
        sprintf(path, "scr/chr0033_.bin");
    }

    if (id == 0x22) {
        sprintf(path, "scr/chr0034_.bin");
    }

    if (id == 0x23) {
        sprintf(path, "scr/chr0035_.bin");
    }

    if (id == 0x24) {
        sprintf(path, "scr/chr0036_.bin");
    }

    if (id == 0x25) {
        sprintf(path, "scr/chr0037_.bin");
    }

    if (id == 0x26) {
        sprintf(path, "scr/chr0038_.bin");
    }

    if (id == 0x27) {
        sprintf(path, "scr/chr0039_.bin");
    }

    if (id == 0x28) {
        sprintf(path, "scr/chr0040_.bin");
    }

    if (id == 0x29) {
        sprintf(path, "scr/chr0041_.bin");
    }

    if (id == 0x2A) {
        sprintf(path, "scr/chr0042_.bin");
    }

    if (id == 0x2B) {
        sprintf(path, "scr/chr0043_.bin");
    }

    if (id == 0x2C) {
        sprintf(path, "scr/chr0044_.bin");
    }

    if (id == 0x2D) {
        sprintf(path, "scr/chr0045_.bin");
    }

    if (id == 0x2E) {
        sprintf(path, "scr/chr0046_.bin");
    }

    if (id == 0x2F) {
        sprintf(path, "scr/chr0047_.bin");
    }

    if (id == 0x30) {
        sprintf(path, "scr/chr0048_.bin");
    }

    if (id == 0x31) {
        sprintf(path, "scr/chr0049_.bin");
    }

    if (id == 0x32) {
        sprintf(path, "scr/chr0050_.bin");
    }

    if (id == 0x33) {
        sprintf(path, "scr/chr0051_.bin");
    }

    if (id == 0x34) {
        sprintf(path, "scr/chr0052_.bin");
    }

    if (id == 0x35) {
        sprintf(path, "scr/chr0053_.bin");
    }

    if (id == 0x36) {
        sprintf(path, "scr/chr0054_.bin");
    }

    if (id == 0x37) {
        sprintf(path, "scr/chr0055_.bin");
    }

    if (id == 0x38) {
        sprintf(path, "scr/chr0056_.bin");
    }

    if (id == 0x39) {
        sprintf(path, "scr/chr0057_.bin");
    }

    if (id == 0x3A) {
        sprintf(path, "scr/chr0058_.bin");
    }

    if (id == 0x3B) {
        sprintf(path, "scr/chr0059_.bin");
    }

    if (id == 0x3C) {
        sprintf(path, "scr/chr0060_.bin");
    }

    if (id == 0x3D) {
        sprintf(path, "scr/chr0061_.bin");
    }

    if (id == 0x3E) {
        sprintf(path, "scr/chr0062_.bin");
    }

    if (id == 0x3F) {
        sprintf(path, "scr/chr0063_.bin");
    }

    if (id == 0x40) {
        sprintf(path, "scr/chr0064_.bin");
    }

    if (id == 0x41) {
        sprintf(path, "scr/chr0065_.bin");
    }

    if (id == 0x42) {
        sprintf(path, "scr/chr0066_.bin");
    }

    if (id == 0x43) {
        sprintf(path, "scr/chr0067_.bin");
    }

    if (id == 0x44) {
        sprintf(path, "scr/chr0068_.bin");
    }

    if (id == 0x45) {
        sprintf(path, "scr/chr0069_.bin");
    }

    if (id == 0x46) {
        sprintf(path, "scr/chr0070_.bin");
    }

    if (id == 0x47) {
        sprintf(path, "scr/chr0071_.bin");
    }

    if (id == 0x48) {
        sprintf(path, "scr/chr0072_.bin");
    }

    if (id == 0x49) {
        sprintf(path, "scr/chr0073_.bin");
    }

    if (id == 0x51) {
        sprintf(path, "scr/chr0081_.bin");
    }

    if (id == 0x52) {
        sprintf(path, "scr/chr0082_.bin");
    }

    if (id == 0x53) {
        sprintf(path, "scr/chr0083_.bin");
    }

    if (id == 0x5B) {
        sprintf(path, "scr/chr0091_.bin");
    }

    if (id == 0x5C) {
        sprintf(path, "scr/chr0092_.bin");
    }

    if (id == 0x5E) {
        sprintf(path, "scr/chr0094_.bin");
    }

    if (id == 0x5F) {
        sprintf(path, "scr/chr0095_.bin");
    }

    if (id == 0x62) {
        sprintf(path, "scr/chr0098_.bin");
    }

    if (id == 0x65) {
        sprintf(path, "scr/chr0101_.bin");
    }

    if (id == 0x66) {
        sprintf(path, "scr/chr0102_.bin");
    }

    if (id == 0x67) {
        sprintf(path, "scr/chr0103_.bin");
    }

    if (id == 0x68) {
        sprintf(path, "scr/chr0104_.bin");
    }

    if (id == 0x69) {
        sprintf(path, "scr/chr0105_.bin");
    }

    if (id == 0x6B) {
        sprintf(path, "scr/chr0107_.bin");
    }

    if (id == 0x6C) {
        sprintf(path, "scr/chr0108_.bin");
    }

    if (id == 0x6D) {
        sprintf(path, "scr/chr0109_.bin");
    }

    if (id == 0x6E) {
        sprintf(path, "scr/chr0110_.bin");
    }

    if (id == 0x76) {
        sprintf(path, "scr/chr0118_.bin");
    }

    if (id == 0x77) {
        sprintf(path, "scr/chr0119_.bin");
    }

    if (id == 0x78) {
        sprintf(path, "scr/chr0120_.bin");
    }

    if (id == 0x7A) {
        sprintf(path, "scr/chr0122_.bin");
    }

    if (id == 0x7B) {
        sprintf(path, "scr/chr0123_.bin");
    }

    if (id == 0x7C) {
        sprintf(path, "scr/chr0124_.bin");
    }

    if (id == 0x7D) {
        sprintf(path, "scr/chr0125_.bin");
    }

    if (id == 0x7E) {
        sprintf(path, "scr/chr0126_.bin");
    }

    if (id == 0x7F) {
        sprintf(path, "scr/chr0127_.bin");
    }

    if (id == 0xBE) {
        sprintf(path, "scr/chr0200_.bin");
    }

    if (id == 0xBF) {
        sprintf(path, "scr/chr0200_.bin");
    }

    if (id == 0xC0) {
        sprintf(path, "scr/chr0200_.bin");
    }

    if (id == 0xC1) {
        sprintf(path, "scr/chr0200_.bin");
    }

    if (path != NULL) {
        path[11] = 'B';
    }
}

u8 Enemy_PickWaypointToward(MapRoute *route, Vec *origin, Vec *pos) {
    Vec rel;

    sceVu0SubVector(&rel, pos, origin);

    return Enemy_PickRandomWaypoint(route, pos);
}

u8 Enemy_PickRandomWaypoint(MapRoute *route, Vec *pos) {
    u8 candidates[16];
    u8 wp;
    u8 count;
    u8 i;
    u8 j;
    u8 next_wp;

    wp = Enemy_FindNearestWaypoint(route, pos);
    if (wp != 0xFF) {
        candidates[0] = wp;
        i = 0;
        count = 1;
        for (; i < 0xFF; i++) {
            next_wp = route->next[wp][i];
            if (next_wp != 0xFF) {
                for (j = 0; j < count; j++) {
                    if (candidates[j] == next_wp) {
                        break;
                    }
                }

                if (j == count) {
                    candidates[count++] = next_wp;
                }
            }
        }

        wp = candidates[(u8)((u32)Rand_Next() % count)];
    }

    return wp;
}

u8 Enemy_PickWaypointDir(MapRoute *route, Vec *origin, Vec *pos, u8 from, u8 to) {
    Vec rel;

    sceVu0SubVector(&rel, pos, origin);

    return Enemy_FindWaypointDir(route, &rel, from, to);
}

static inline Vec *Waypoint_GetInline(MapRoute *route, u8 wp) {
    Vec *p = &route->points[wp];

    if (route->points[wp].w <= 0.0f) {
        p = 0;
    }

    return p;
}

static inline u8 Waypoint_IsBetweenInline(MapRoute *route, Vec *pos, u8 from, u8 to) {
    Vec seg;
    Vec rel;
    Vec to_point;
    f32 len;
    f32 radius;
    u8 result;
    Vec *p;

    if (from == to) {
        return 1;
    }

    if (from != 0xFF && to != 0xFF) {
        sceVu0SubVector(&seg, Waypoint_GetInline(route, to), Waypoint_GetInline(route, from));
        sceVu0SubVector(&rel, pos, Waypoint_GetInline(route, from));
        len = sqrtf(sceVu0InnerProduct(&seg, &seg));
        sceVu0Normalize(&seg, &seg);
        {
            f32 t = sceVu0InnerProduct(&seg, &rel);

            if (!(t < 0.0f) && t <= len) {
                return 1;
            }
        }
        result = 0;
        if (from != 0xFF) {
            p = Waypoint_GetInline(route, from);
            radius = p->w;
            sceVu0SubVector(&to_point, p, pos);
            if (sqrtf(sceVu0InnerProduct(&to_point, &to_point)) - radius < 0.0f) {
                result = 1;
            }
        }

        return result;
    }

    return 1;
}

u8 Enemy_FindWaypointDir(MapRoute *route, Vec *pos, u8 from, u8 to) {
    return Waypoint_IsBetweenInline(route, pos, from, to);
}

u8 Enemy_IsWaypointReachable(MapRoute *route, Vec *origin, Vec *pos, u8 wp) {
    Vec rel;
    Vec delta;
    Vec *point;
    f32 radius;
    u8 inside;

    sceVu0SubVector(&rel, pos, origin);
    inside = 0;
    if (wp != 0xFF) {
        point = &route->points[wp];
        if (route->points[wp].w <= 0.0f) {
            point = NULL;
        }

        radius = point->w;
        sceVu0SubVector(&delta, point, &rel);
        if (sqrtf(sceVu0InnerProduct(&delta, &delta)) - radius < 0.0f) {
            inside = 1;
        }
    }

    return inside;
}

u8 Enemy_PickNearestWaypointToward(MapRoute *route, Vec *origin, Vec *pos) {
    Vec rel;

    sceVu0SubVector(&rel, pos, origin);

    return Enemy_FindNearestWaypoint(route, &rel);
}

static inline s32 Waypoint_IsValidInline(MapRoute *route, u8 wp) {
    return route->points[wp].w > 0.001f;
}

static inline u8 Waypoint_NextValidInline(MapRoute *route, u8 *it) {
    u8 wp = 0xFF;
    u8 i = *it;

    while (i < 0xFF) {
        if (Waypoint_IsValidInline(route, i)) {
            wp = i++;
            break;
        }

        i++;
    }

    *it = i;

    return wp;
}

u8 Enemy_FindNearestWaypoint(MapRoute *route, Vec *pos) {
    Vec delta;
    u8 best;
    u8 it;
    u8 i;
    f32 best_dist;
    f32 radius;
    f32 dist;
    Vec *point;

    best = 0xFF;
    best_dist = -100000.0f;
    it = 0;
    i = Waypoint_NextValidInline(route, &it);
    while (i != 0xFF) {
        point = Waypoint_GetInline(route, i);
        radius = point->w;
        sceVu0SubVector(&delta, point, pos);
        dist = sqrtf(sceVu0InnerProduct(&delta, &delta)) - radius;
        if (best == 0xFF || dist < best_dist) {
            best = i;
            best_dist = dist;
        }

        i = Waypoint_NextValidInline(route, &it);
    }

    return best;
}

u8 Waypoint_GetLink(MapRoute *route, u8 from, u8 to) {
    if (from == to) {
        return 0xFF;
    }

    return route->next[from][to];
}

Vec *Waypoint_Get(MapRoute *route, u8 wp) {
    Vec *point = &route->points[wp];

    if (route->points[wp].w <= 0.0f) {
        point = NULL;
    }

    return point;
}

void EnemyCmd_Nop(ScriptCmd *cmd) {}

void EnemyCmd_EndMotion(ScriptCmd *cmd) {
    Enemy_SetEndMotion(script_cur_slot->owner, 1);
}

void EnemyCmd_TestItemBit(ScriptCmd *cmd) {
    u16 bit = cmd->args[0].v.us;
    s8 *out = Script_GetArgPtr(cmd, 1);

    *out = Save_TestItemBit(bit);
}

void EnemyCmd_GetNewGamePlus(ScriptCmd *cmd) {
    s8 *out = Script_GetArgPtr(cmd, 0);

    *out = Save_GetNewGamePlus();
}

void EnemyCmd_SetForceVisible(ScriptCmd *cmd) {
    Enemy_SetForceVisible(script_cur_slot->owner, cmd->args[0].v.uc);
}

void EnemyCmd_SetAiStopsOnDeath(ScriptCmd *cmd) {
    Enemy_SetAiStopsOnDeath(script_cur_slot->owner, cmd->args[0].v.uc);
}

void EnemyCmd_SetAlphaTarget(ScriptCmd *cmd) {
    Enemy_SetAlphaTarget(script_cur_slot->owner, cmd->args[0].v.f);
}

void EnemyCmd_SetTargetKind(ScriptCmd *cmd) {
    Enemy_SetTargetKind(script_cur_slot->owner, cmd->args[0].v.uc);
}

/* EnemyCmd_SetCameraTarget's kind: what the camera target is copied from or built around. */
typedef enum EnemyCameraTarget {
    ENEMY_CAMERA_TARGET_HEAD = 0,
    ENEMY_CAMERA_TARGET_HOME = 1, /* home position plus the offset */
    ENEMY_CAMERA_TARGET_SELF = 2 /* self, offset by its forward/right axes */
} EnemyCameraTarget;

void EnemyCmd_SetCameraTarget(ScriptCmd *cmd) {
    Vec offset;
    Vec axis;
    Actor *actor;
    u8 kind;

    actor = script_cur_slot->owner;
    kind = cmd->args[0].v.uc;
    offset.x = cmd->args[1].v.f;
    offset.y = cmd->args[2].v.f;
    offset.z = cmd->args[3].v.f;
    offset.w = 0;
    switch (kind) {
    case ENEMY_CAMERA_TARGET_HEAD:
        sceVu0CopyVector(Enemy_GetCameraTargetPtr(actor), Enemy_GetHeadPosPtr(actor));
        break;
    case ENEMY_CAMERA_TARGET_HOME:
        sceVu0AddVector(Enemy_GetCameraTargetPtr(actor), Enemy_GetHomePosPtr(actor), &offset);
        break;
    case ENEMY_CAMERA_TARGET_SELF: {
        Vec v = { 0 };

        Enemy_GetForwardVector(actor, &axis);
        v.x += axis.x * offset.x;
        v.z += axis.z * offset.x;
        v.y += offset.y;
        Enemy_GetRightVector(actor, &axis);
        v.x += axis.x * offset.z;
        v.z += axis.z * offset.z;
        sceVu0AddVector(Enemy_GetCameraTargetPtr(actor), Enemy_GetPositionPtr(actor), &v);
        break;
    }
    }
}

void EnemyCmd_GetFloorType(ScriptCmd *cmd) {
    Actor *actor = script_cur_slot->owner;
    s8 *out = Script_GetArgPtr(cmd, 0);

    *out = Enemy_GetFloorType(actor);
}

void EnemyCmd_IsPlayerRunning(ScriptCmd *cmd) {
    s8 *out = Script_GetArgPtr(cmd, 0);

    *out = Player_IsRunning();
}

void EnemyCmd_SelectMotion(ScriptCmd *cmd) {
    Enemy_SelectMotion(script_cur_slot->owner, (s32)cmd->args[0].v.uc, (s64)cmd->args[1].v.s, 2);
}

void EnemyCmd_SetBusy(ScriptCmd *cmd) {
    Enemy_SetBusy(script_cur_slot->owner, cmd->args[0].v.uc);
}

void EnemyCmd_SetIgnorePlayer(ScriptCmd *cmd) {
    Enemy_SetIgnorePlayer(script_cur_slot->owner, cmd->args[0].v.uc);
}

void EnemyCmd_StartFadeIn(ScriptCmd *cmd) {
    f32 seconds = cmd->args[0].v.f;
    Actor *actor = script_cur_slot->owner;

    Enemy_SetFadingIn(actor, 1);
    Enemy_SetFadeInTime(actor, seconds);
    Enemy_SetFade(actor, 0.0f);
}

void EnemyCmd_GetSpawnGroup(ScriptCmd *cmd) {
    Actor *actor = script_cur_slot->owner;
    s8 *out = Script_GetArgPtr(cmd, 0);

    *out = Enemy_GetSpawnGroup(actor);
}

void EnemyCmd_ChooseActionByMode(ScriptCmd *cmd) {
    Actor *actor = script_cur_slot->owner;
    u8 mode = cmd->args[0].v.uc;
    void *p = Script_GetArgPtr(cmd, 1);
    void *q = Script_GetArgPtr(cmd, 2);
    void *r = Script_GetArgPtr(cmd, 3);

    Combat_ChooseActionByMode(actor, mode, p, q, r, Script_GetArgPtr(cmd, 4));
}

void EnemyCmd_SetActionFlags(ScriptCmd *cmd) {
    Enemy_SetActionFlags(script_cur_slot->owner, cmd->args[0].v.uc,
            (cmd->args[1].v.uc |
                    ((cmd->args[2].v.uc * 8) |
                            ((cmd->args[3].v.uc << 6) |
                                    ((cmd->args[5].v.uc << 0xA) | (cmd->args[4].v.uc << 9))))) &
                    0xFFFF);
}

void EnemyCmd_GetHomePos(ScriptCmd *cmd) {
    Actor *actor = script_cur_slot->owner;
    f32 *out_x = Script_GetArgPtr(cmd, 0);
    f32 *out_y = Script_GetArgPtr(cmd, 1);
    f32 *out_z = Script_GetArgPtr(cmd, 2);
    Vec v;

    Enemy_CopyHomePos(actor, &v);
    *out_x = v.x;
    *out_y = v.y;
    *out_z = v.z;
}

void EnemyCmd_UpdatePartStat(ScriptCmd *cmd) {
    Enemy_UpdatePartStat(script_cur_slot->owner, cmd->args[0].v.uc);
}

void EnemyCmd_HidePart(ScriptCmd *cmd) {
    Enemy_HidePartWrap(script_cur_slot->owner, cmd->args[0].v.uc);
}

void EnemyCmd_InitPart(ScriptCmd *cmd) {
    Enemy_InitPart(script_cur_slot->owner, cmd->args[0].v.uc);
}

void Enemy_PlaceOtherInFront(
        Actor *actor, s32 kind, s32 spawn_id, s32 side, s32 drop, s32 ahead, f32 yaw) {
    u8 area_id;
    Actor *other;
    s32 it;
    Vec fwd;
    Vec pos;
    CollHit hit;
    CollLine line;
    QP end_ref;
    QP start_ref;
    f32 yaw_sum;
    u8 i;
    u8 count;
    f32 unused_z;
    f32 unused_x;

    area_id = Enemy_GetAreaId(actor);
    it = 0;
    other = ActorList_Next(&it);
    if (other != NULL) {
        do {
            if (Actor_IsPlayer(other) == 0 && Enemy_GetAreaId(other) == area_id &&
                    (u8)Enemy_GetSpawnId(other) == (u8)spawn_id) {
                Enemy_CopyPosition(actor, &pos);
                Enemy_GetForwardVector(actor, &fwd);
                pos.x += fwd.x * ahead;
                pos.z += fwd.z * ahead;
                pos.x -= fwd.z * side;
                pos.z += fwd.x * side;
                pos.y -= drop;
                sceVu0CopyVector(&line.start, Enemy_GetPositionPtr(actor));
                line.start.y -= 100.0f;
                line.start.w = 1.0f;
                sceVu0CopyVector(&line.end, &pos);
                line.end.w = 1.0f;
                memset(&hit, 0, sizeof(hit));
                if (map_areas[0] != NULL) {
                    Enemy_RaycastMapC(*map_areas[0], &hit, &line, 6, 3);
                }

                if (hit.group_counts == 0 && map_areas[1] != NULL) {
                    Enemy_RaycastMapC(*map_areas[1], &hit, &line, 6, 3);
                }

                if (hit.group_counts != 0) {
                    sceVu0SubVector(&pos, &hit.contact[0], &line.start);
                    sceVu0ScaleVector(&pos, &pos, 0.9f);
                    sceVu0AddVector(&pos, &pos, &line.start);
                }

                count = Enemy_GetColliderCount(other);
                for (i = 0; i < count; i++) {
                    end_ref.p = NULL;
                    start_ref.p = NULL;
                    Enemy_GetCollider(other, i, &end_ref.p, &start_ref.p);
                    if (end_ref.p != NULL) {
                        end_ref.p->w = -100.0f;
                    }

                    if (start_ref.p != NULL) {
                        start_ref.p->w = -100.0f;
                    }
                }

                sceVu0CopyVector(Enemy_GetPositionPtr(other), &pos);
                sceVu0CopyVector(&other->body->ctl.pos, &pos);
                yaw_sum = yaw + (Enemy_GetRotationPtr(actor))->y;
                (Enemy_GetRotationPtr(other))->y = WRAP(yaw_sum);

                return;
            }

            other = ActorList_Next(&it);
        } while (other != NULL);
    }
}

void EnemyCmd_Reposition(ScriptCmd *cmd) {
    s32 kind;
    s32 spawn_id;
    s32 x, y, z;
    Actor *actor;
    Vec *pos;
    f32 yaw;

    kind = cmd->args[0].v.uc;
    spawn_id = cmd->args[1].v.uc;
    x = cmd->args[2].v.s;
    y = cmd->args[3].v.s;
    z = cmd->args[4].v.s;
    actor = script_cur_slot->owner;
    yaw = cmd->args[5].v.f;
    if (kind == 0) {
        Enemy_PlaceOtherInFront(actor, kind, spawn_id, x, y, z, yaw);
    } else if (kind == 1) {
        pos = Enemy_GetPositionPtr(actor);
        pos->x += x;
        pos->y += y;
        pos->z += z;
        sceVu0CopyVector(&actor->body->ctl.pos, pos);
    } else if (kind == 2) {
        pos = Enemy_GetHomePosPtr(actor);
        pos->x += x;
        pos->y += y;
        pos->z += z;
    }
}

void EnemyCmd_SendMessage(ScriptCmd *cmd) {
    u8 spawn_id = cmd->args[0].v.uc;
    u32 value = cmd->args[1].v.uc;
    Actor *actor = script_cur_slot->owner;
    u8 area_id = Enemy_GetAreaId(actor);

    EnemyScr_SendMessage(area_id, spawn_id, (u8)Enemy_GetSpawnId(actor), value);
}

void EnemyCmd_KillWithCause(ScriptCmd *cmd) {
    Enemy_Kill(script_cur_slot->owner, cmd->args[0].v.uc);
}

void EnemyCmd_DisableRewards(ScriptCmd *cmd) {
    Actor *actor = script_cur_slot->owner;
    u8 drops_off = cmd->args[0].v.uc;
    u8 reward_off = cmd->args[1].v.uc;

    if (drops_off) {
        Enemy_SetNoDrops(actor, 1);
    }

    if (reward_off) {
        Enemy_SetNoReward(actor, 1);
    }
}

void EnemyCmd_ReturnToTitle(ScriptCmd *cmd) {
    Game_RequestTitle();
}

void EnemyCmd_SetAirState(ScriptCmd *cmd) {
    Enemy_SetAirState(script_cur_slot->owner, cmd->args[0].v.uc);
}

void EnemyCmd_SetAlwaysActive(ScriptCmd *cmd) {
    Enemy_SetAlwaysActive(script_cur_slot->owner, cmd->args[0].v.uc);
}

void EnemyCmd_SetNoWallCollision(ScriptCmd *cmd) {
    Enemy_SetNoWallCollision(script_cur_slot->owner, cmd->args[0].v.uc);
}

void EnemyCmd_SetUnk0Bit2(ScriptCmd *cmd) {
    Enemy_SetUnk0Bit2(script_cur_slot->owner, cmd->args[0].v.uc);
}

void EnemyCmd_ClampHpFromFlag(ScriptCmd *cmd) {
    Actor *actor = script_cur_slot->owner;
    u16 stored = GameFlag_GetHalf(cmd->args[0].v.uc, cmd->args[1].v.uc);
    u16 hp = Enemy_GetHp(actor);

    if (stored < hp && stored > 0) {
        Enemy_AddHp(actor, stored - hp);
    }
}

void EnemyCmd_StoreHpToFlag(ScriptCmd *cmd) {
    u8 flag_group = cmd->args[0].v.uc;
    u8 flag_idx = cmd->args[1].v.uc;

    GameFlag_GetWordWrap(flag_group, flag_idx, (s32)Enemy_GetHp(script_cur_slot->owner));
}

void EnemyCmd_SetUnk1Bit4(ScriptCmd *cmd) {
    Enemy_SetUnk1Bit4IfIdle(script_cur_slot->owner, 1);
}

void EnemyCmd_ChooseAttack(ScriptCmd *cmd) {
    u8 list[8];
    CollHit hit;
    CollLine seg;
    f32 facing;
    u8 mask;
    f32 elapsed;
    u16 dist;
    Actor *actor;
    u8 *out;
    Attack *attack;
    u16 best_priority;
    u8 count;
    u8 i;
    u8 ready;
    u8 roll;
    u8 *flags;
    u8 check_line;

    facing = cmd->args[2].v.f;
    mask = cmd->args[0].v.uc;
    elapsed = cmd->args[3].v.f;
    dist = cmd->args[1].v.us;
    actor = script_cur_slot->owner;
    out = Script_GetArgPtr(cmd, 4);
    attack = Enemy_GetAttacks(actor);
    best_priority = 0xFFFF;
    count = 0;
    *out = 0xFF;
    actor->enemy.attack_flags[0] = 0;
    actor->enemy.attack_flags[1] = 0;
    actor->enemy.attack_flags[2] = 0;
    actor->enemy.attack_flags[3] = 0;
    actor->enemy.attack_flags[4] = 0;
    actor->enemy.attack_flags[5] = 0;
    actor->enemy.attack_flags[6] = 0;
    actor->enemy.attack_dist = dist;
    if (mask == 0) {
        return;
    }

    for (i = 0; i < 7; i++) {
        if (mask & (1 << i)) {
            actor->enemy.attack_flags[i] |= 1;
            if (!(actor->enemy.attack_cooldown[i] <= elapsed)) {
                actor->enemy.attack_cooldown[i] -= elapsed;
            } else {
                actor->enemy.attack_cooldown[i] = 0.0f;
            }
        }
    }

    if (Enemy_GetAltEvents(actor) != 0) {
        return;
    }

    if (Enemy_IsInMotion(actor) != 0) {
        return;
    }

    for (i = 0; i < 7; i++) {
        if (mask & 1) {
            ready = 0;
            flags = &actor->enemy.attack_flags[i];
            *flags |= 1;
            if (dist < attack->max_range && !(dist < attack->min_range)) {
                if (!(facing <= cosf(PI * (attack->angle / 180.0f)))) {
                    *flags |= 2;
                    if (actor->enemy.attack_cooldown[i] == 0.0f) {
                        actor->enemy.attack_cooldown[i] = attack->cooldown / 10.0f;
                        ready = 1;
                    }
                }
            }

            if (ready) {
                roll = (s32)Rand_Range(100);
                if (roll <= attack->chance) {
                    if (best_priority > attack->priority) {
                        list[0] = i;
                        best_priority = attack->priority;
                        count = 1;
                    } else if (best_priority == attack->priority) {
                        list[count++] = i;
                    }
                }
            }
        }

        mask >>= 1;
        attack++;
    }

    if (count) {
        *out = list[(u8)(s32)Rand_Range(count - 1)];
    } else {
        *out = 0xFF;
    }

    if (*out == 0xFF) {
        return;
    }

    check_line = 1;
    if ((u8)Ent_GetTypeByte((u16 *)actor) == 0x69) {
        check_line = 0;
    }

    if (!check_line) {
        return;
    }

    if (!Enemy_IsTargetingPlayer(actor)) {
        return;
    }

    sceVu0CopyVector(&seg.start, Enemy_GetPositionPtr(actor));
    seg.start.y -= 100.0f;
    seg.start.w = 1.0f;
    sceVu0CopyVector(&seg.end, &Player_GetBody()->pos);
    seg.end.w = 1.0f;
    memset(&hit, 0, sizeof(hit));
    if (map_areas[0]) {
        Enemy_RaycastMapB(*map_areas[0], &hit, &seg, 6, 7);
    }

    if (hit.group_counts == 0 && map_areas[1]) {
        Enemy_RaycastMapB(*map_areas[1], &hit, &seg, 6, 7);
    }

    if (hit.group_counts) {
        *out = 0xFF;
    }
}

void EnemyCmd_SetOneHitKill(ScriptCmd *cmd) {
    Enemy_SetOneHitKill(script_cur_slot->owner, 1);
}

void EnemyCmd_GetPosition(ScriptCmd *cmd) {
    Actor *actor = script_cur_slot->owner;
    f32 *out_x = Script_GetArgPtr(cmd, 0);
    f32 *out_y = Script_GetArgPtr(cmd, 1);
    f32 *out_z = Script_GetArgPtr(cmd, 2);
    Vec v;

    Enemy_CopyPosition(actor, &v);
    *out_x = v.x;
    *out_y = v.y;
    *out_z = v.z;
}

void EnemyCmd_RunGiveItem(ScriptCmd *cmd) {
    Vec pos;
    Vec dir;
    Vec rot;
    Actor *actor = script_cur_slot->owner;
    u16 item_id = cmd->args[0].v.us;
    s32 k = cmd->args[1].v.uc;
    s8 *out = Script_GetArgPtr(cmd, 2);
    f32 ahead = cmd->args[3].v.f;
    f32 up = cmd->args[4].v.f;
    f32 side = cmd->args[5].v.f;
    s8 result = Player_StepGiveItem();

    if (result == -1) {
        Enemy_CopyPosition(actor, &pos);
        Enemy_GetForwardVector(actor, &dir);
        pos.x = pos.x + dir.x * ahead;
        pos.z = pos.z + dir.z * ahead;
        pos.y = pos.y + up;
        Enemy_GetRightVector(actor, &dir);
        pos.x = pos.x + dir.x * side;
        pos.z = pos.z + dir.z * side;
        Enemy_CopyRotation(actor, &rot);
        result = Player_StartGiveItem((s16)item_id, (u8)k, &pos, &rot);
    }

    if (result == 0) {
        *out = 0;
    } else {
        *out = 1;
    }
}

void EnemyCmd_GetItemCount(u16 *cmd) {
    u16 item_id;
    u8 *out;
    u8 count;

    item_id = cmd[4];
    out = Script_GetArgPtr((ScriptCmd *)cmd, 1);
    count = Inventory_GetEntry(item_id)->count;
    if (count > 0x80) {
        *out = 0x80;

        return;
    }

    *out = count;
}

void EnemyCmd_RunReceiveItem(ScriptCmd *cmd) {
    Actor *actor = script_cur_slot->owner;
    u16 item_id = cmd->args[0].v.us;
    u8 *out = Script_GetArgPtr(cmd, 1);
    f32 ahead = cmd->args[2].v.f;
    f32 up = cmd->args[3].v.f;
    f32 side = cmd->args[4].v.f;
    s8 result = Player_StepReceiveItem();

    if (result == -1) {
        Vec pos;
        Vec dir;
        Vec rot;

        Enemy_CopyPosition(actor, &pos);
        Enemy_GetForwardVector(actor, &dir);
        pos.x += dir.x * ahead;
        pos.z += dir.z * ahead;
        pos.y += up;
        Enemy_GetRightVector(actor, &dir);
        pos.x += dir.x * side;
        pos.z += dir.z * side;
        Enemy_CopyRotation(actor, &rot);
        result = Player_StartReceiveItem((s16)item_id, &pos, &rot, 0);
    }

    if (result == 0) {
        *out = 0;
    } else {
        *out = 1;
    }
}

void EnemyCmd_StartDying(ScriptCmd *cmd) {
    Enemy_SetDying(script_cur_slot->owner, 1);
}

void EnemyCmd_Remove(ScriptCmd *cmd) {
    Enemy_SetRemovePending(script_cur_slot->owner, 1);
}

void EnemyCmd_SetNoActorCollision(ScriptCmd *cmd) {
    Enemy_SetNoActorCollision(script_cur_slot->owner, cmd->args[0].v.uc);
}

void EnemyCmd_BroadcastMessage(ScriptCmd *cmd) {
    u8 group = cmd->args[0].v.uc;
    u32 value = cmd->args[1].v.uc;
    Actor *actor = script_cur_slot->owner;
    u8 area_id = Enemy_GetAreaId(actor);

    EnemyScr_BroadcastMessage(area_id, group, (u8)Enemy_GetSpawnId(actor), value);
}

void EnemyCmd_SetNoObjectCollision(ScriptCmd *cmd) {
    Enemy_SetNoObjectCollision(script_cur_slot->owner, cmd->args[0].v.uc);
}

void EnemyCmd_SetImmovable(ScriptCmd *cmd) {
    Enemy_SetImmovable(script_cur_slot->owner, cmd->args[0].v.uc);
}

void EnemyCmd_BreakPart(ScriptCmd *cmd) {
    Enemy_BreakPart(script_cur_slot->owner, cmd->args[0].v.uc, 1);
}

void EnemyCmd_SetMotionSet(ScriptCmd *cmd) {
    Enemy_SetMotionSet(script_cur_slot->owner, cmd->args[0].v.uc);
}

void EnemyCmd_HealPercent(ScriptCmd *cmd) {
    Actor *actor;
    u8 pct;
    u16 hp;

    pct = cmd->args[0].v.uc;
    actor = script_cur_slot->owner;
    hp = Enemy_GetMaxHp(actor);
    Enemy_AddHp(actor, -hp);
    if (pct > 100) {
        pct = 100;
    }

    Enemy_AddHp(actor, hp * pct / 100);
}

void EnemyCmd_SetInMotion(ScriptCmd *cmd) {
    Enemy_SetInMotion(script_cur_slot->owner, 1);
}

void EnemyCmd_SetUnk1Bit3(ScriptCmd *cmd) {
    Enemy_SetUnk1Bit3IfIdle(script_cur_slot->owner, 1);
}

void EnemyCmd_SetCameraFocus(ScriptCmd *cmd) {
    Actor *actor = script_cur_slot->owner;
    s32 focus = cmd->args[0].v.uc;

    if (!(u8)Enemy_HasCameraFocus(actor) && focus) {
        Msg_Close();
    }

    Enemy_SetCameraFocus(actor, focus);
}

void EnemyCmd_GetAreaSpawnId(ScriptCmd *cmd) {
    Actor *actor = script_cur_slot->owner;
    s16 *out = Script_GetArgPtr(cmd, 0);

    *out = Enemy_GetAreaSpawnId(actor);
}

void EnemyCmd_SetTalkable(ScriptCmd *cmd) {
    Enemy_SetTalkable(script_cur_slot->owner, cmd->args[0].v.uc);
}

void EnemyCmd_RecordDefeat(ScriptCmd *cmd) {
    Enemy_RecordDefeat(script_cur_slot->owner, cmd->args[0].v.uc);
}

void EnemyCmd_RegisterKill(ScriptCmd *cmd) {
    s16 type = (u8)Ent_GetTypeByte(script_cur_slot->owner);

    Bestiary_MarkFought(type);
    Bestiary_WasKilled(type);
    Bestiary_MarkKilled(type);
}

void EnemyCmd_RegisterFight(ScriptCmd *cmd) {
    s16 type = (u8)Ent_GetTypeByte(script_cur_slot->owner);

    Bestiary_WasFought(type);
    Bestiary_MarkFought(type);
}

void EnemyCmd_SetInvulnerable(ScriptCmd *cmd) {
    Enemy_SetInvulnerable(script_cur_slot->owner, cmd->args[0].v.uc);
}

void EnemyCmd_SetGameFlag(ScriptCmd *cmd) {
    GameFlag_SetBit(cmd->args[0].v.uc, cmd->args[1].v.uc);
}

void EnemyCmd_TestGameFlag(ScriptCmd *cmd) {
    u8 flag_group = cmd->args[0].v.uc;
    u8 flag_idx = cmd->args[1].v.uc;
    s8 *out = Script_GetArgPtr(cmd, 2);

    *out = GameFlag_TestBit(flag_group, flag_idx);
}

void EnemyCmd_SetLookBlendRising(ScriptCmd *cmd) {
    Enemy_SetLookBlendRising(script_cur_slot->owner, cmd->args[0].v.uc);
}

void EnemyCmd_SetAltEvents(ScriptCmd *cmd) {
    Enemy_SetAltEvents(script_cur_slot->owner, cmd->args[0].v.uc);
}

void EnemyCmd_KillNoCause(ScriptCmd *cmd) {
    Enemy_Kill(script_cur_slot->owner, 0xFF);
}

void EnemyCmd_Random(ScriptCmd *cmd) {
    s8 *out = Script_GetArgPtr(cmd, 0);

    *out = (s32)Rand_Range(cmd->args[1].v.uc);
}

void EnemyCmd_GetType(ScriptCmd *cmd) {
    Actor *actor = script_cur_slot->owner;
    s8 *out = Script_GetArgPtr(cmd, 0);

    *out = Ent_GetTypeByte((u16 *)actor);
}

void EnemyCmd_SetUnk0Bit1(ScriptCmd *cmd) {
    Enemy_SetUnk0Bit1(script_cur_slot->owner, cmd->args[0].v.uc);
}

void EnemyCmd_AddHp(ScriptCmd *cmd) {
    Enemy_AddHp(script_cur_slot->owner, cmd->args[0].v.uc);
}

void EnemyCmd_GetMotionSet(ScriptCmd *cmd) {
    Actor *actor = script_cur_slot->owner;
    s8 *out = Script_GetArgPtr(cmd, 0);

    *out = Enemy_GetMotionSet(actor);
}

void EnemyCmd_SetMovement(ScriptCmd *cmd) {
    Actor *actor;
    u8 kind;
    s32 restart;
    u8 turn;
    u8 interval;

    actor = script_cur_slot->actor;
    kind = cmd->args[1].v.uc;
    restart = cmd->args[0].v.uc;
    turn = cmd->args[2].v.uc;
    interval = cmd->args[3].v.uc;
    if (kind != 0xFF) {
        actor->enemy.move_kind = kind;
    }

    if ((turn & 0xFF) != 0xFF) {
        actor->enemy.turn_speed = turn;
    }

    if (interval & 0xFF) {
        actor->enemy.move_interval = interval;
    }

    if (restart != 0) {
        actor->enemy.unk_61 = 0;
        actor->enemy.move_timer = 0;
    }
}

void EnemyCmd_GetHpPercent(ScriptCmd *cmd) {
    Actor *actor = script_cur_slot->owner;
    s8 *out = Script_GetArgPtr(cmd, 0);

    *out = Enemy_GetHpPercent(actor);
}

void EnemyCmd_SetMode(ScriptCmd *cmd) {
    Enemy_SetMode(script_cur_slot->owner, cmd->args[0].v.uc);
}

void EnemyCmd_SelectMotionB(ScriptCmd *cmd) {
    Enemy_SelectMotion(script_cur_slot->owner, (s32)cmd->args[0].v.uc, (s64)cmd->args[1].v.s, 1);
}

void EnemyCmd_SetSplatterKind(ScriptCmd *cmd) {
    ((Actor *)script_cur_slot->owner)->enemy.splatter_kind = (s8)cmd->args[0].v.c;
}

void EnemyCmd_RestoreHpMp(ScriptCmd *cmd) {
    u8 mask = cmd->args[0].v.uc;
    PlayerData *data = PlayerData_Get();
    u8 restored = 0;
    u8 i;

    if (mask & 1) {
        restored |= 1;
        data->summary.hp = data->summary.hp_max;
    }

    if (mask & 2) {
        restored |= 2;
        data->summary.mp = data->summary.mp_max;
    }

    if (restored) {
        Player_PlayLevelUpSe(0);
    }

    for (i = 0; i < 3; i++) {
        if (restored & (1 << i)) {
            Sfx_Spawn(FX_RECOVER_HP + i, 0, 1, 0);
        }
    }
}

void EnemyCmd_PlaySe(ScriptCmd *cmd) {
    ScriptSlot *slot;
    u16 se_id;
    u8 param;
    Vec pos;
    Float2 radius;
    Actor *actor;

    slot = script_cur_slot;
    actor = slot->owner;
    se_id = cmd->args[0].v.us;
    param = cmd->args[1].v.uc;
    radius = enemy_se_radius;
    sceVu0CopyVector(&pos, Enemy_GetBodyPosPtr(actor));
    SndCh_SetRadius(Snd_PlaySeAt(se_id, param, &pos), (f32 *)&radius);
}

void EnemyCmd_GetAreaOffset(ScriptCmd *cmd) {
    Actor *actor;
    f32 *out_x, *out_y, *out_z;
    Vec *offset;

    actor = script_cur_slot->owner;
    out_x = Script_GetArgPtr(cmd, 0);
    out_y = Script_GetArgPtr(cmd, 1);
    out_z = Script_GetArgPtr(cmd, 2);
    {
        Vec v = { 0 };

        offset = Enemy_GetAreaOffset(actor);
        if (offset) {
            sceVu0CopyVector(&v, offset);
        }

        *out_x = v.x;
        *out_y = v.y;
        *out_z = v.z;
    }
}

void EnemyCmd_ShowMessage(ScriptCmd *cmd) {
    u32 msg_id = cmd->args[0].v.u;
    u8 *out = Script_GetArgPtr(cmd, 1);
    u8 mode = cmd->args[2].v.u;
    void *msg = Map_FindMessage((u16)(msg_id / 1000), (u16)(msg_id % 1000));

    if (msg) {
        if (mode == 0) {
            *out = Msg_ShowWrap(msg, 0);
        }

        if (mode == 1) {
            *out = Msg_ShowWrap(msg, -1);
        }
    } else {
        *out = 3;
    }
}

void EnemyCmd_SetOverlayAlpha(ScriptCmd *cmd) {
    UiColorF color = { 0 };

    color.a = 256.0f * cmd->args[0].v.f;
    Menu_SetOverlayColor(&color);
}

void EnemyCmd_ResetVectors(ScriptCmd *cmd) {
    Enemy_ResetVectors(script_cur_slot->owner, cmd->args[0].v.uc);
}

s8 *script_enemy_ptrs[16] = { (s8 *)script_enemy_vars };

ScriptOpFn enemy_cmd_table[] = { EnemyCmd_ResetVectors, EnemyCmd_Nop, EnemyCmd_Nop, EnemyCmd_Nop,
    EnemyCmd_SetOverlayAlpha, EnemyCmd_ShowMessage, EnemyCmd_GetAreaOffset, EnemyCmd_PlaySe,
    EnemyCmd_RestoreHpMp, EnemyCmd_SetSplatterKind, EnemyCmd_SelectMotionB, EnemyCmd_SetMode,
    EnemyCmd_GetHpPercent, EnemyCmd_SetMovement, EnemyCmd_GetMotionSet, EnemyCmd_AddHp,
    EnemyCmd_SetUnk0Bit1, EnemyCmd_GetType, EnemyCmd_Random, EnemyCmd_KillNoCause,
    EnemyCmd_SetAltEvents, EnemyCmd_SetLookBlendRising, EnemyCmd_TestGameFlag, EnemyCmd_SetGameFlag,
    EnemyCmd_SetInvulnerable, EnemyCmd_RegisterFight, EnemyCmd_RegisterKill, EnemyCmd_RecordDefeat,
    EnemyCmd_SetTalkable, EnemyCmd_GetAreaSpawnId, EnemyCmd_SetCameraFocus, EnemyCmd_SetUnk1Bit3,
    EnemyCmd_SetInMotion, EnemyCmd_HealPercent, EnemyCmd_SetMotionSet, EnemyCmd_BreakPart,
    EnemyCmd_SetImmovable, EnemyCmd_SetNoObjectCollision, EnemyCmd_BroadcastMessage,
    EnemyCmd_SetNoActorCollision, EnemyCmd_Remove, EnemyCmd_StartDying, EnemyCmd_RunReceiveItem,
    (ScriptOpFn)EnemyCmd_GetItemCount, EnemyCmd_RunGiveItem, EnemyCmd_GetPosition,
    EnemyCmd_SetOneHitKill, EnemyCmd_ChooseAttack, EnemyCmd_SetUnk1Bit4, EnemyCmd_StoreHpToFlag,
    EnemyCmd_ClampHpFromFlag, EnemyCmd_SetUnk0Bit2, EnemyCmd_SetNoWallCollision,
    EnemyCmd_SetAlwaysActive, EnemyCmd_SetAirState, EnemyCmd_ReturnToTitle, EnemyCmd_DisableRewards,
    EnemyCmd_KillWithCause, EnemyCmd_SendMessage, EnemyCmd_Reposition, EnemyCmd_InitPart,
    EnemyCmd_HidePart, EnemyCmd_UpdatePartStat, EnemyCmd_GetHomePos, EnemyCmd_SetActionFlags,
    EnemyCmd_ChooseActionByMode, EnemyCmd_GetSpawnGroup, EnemyCmd_StartFadeIn,
    EnemyCmd_SetIgnorePlayer, EnemyCmd_SetBusy, EnemyCmd_SelectMotion, EnemyCmd_IsPlayerRunning,
    EnemyCmd_GetFloorType, EnemyCmd_SetCameraTarget, EnemyCmd_SetTargetKind,
    EnemyCmd_SetAlphaTarget, EnemyCmd_SetAiStopsOnDeath, EnemyCmd_SetForceVisible,
    EnemyCmd_GetNewGamePlus, EnemyCmd_TestItemBit, EnemyCmd_EndMotion, EnemyCmd_Nop, EnemyCmd_Nop,
    EnemyCmd_Nop, EnemyCmd_Nop, EnemyCmd_Nop, EnemyCmd_Nop, EnemyCmd_Nop, EnemyCmd_Nop,
    EnemyCmd_Nop, EnemyCmd_Nop, EnemyCmd_Nop, EnemyCmd_Nop, EnemyCmd_Nop, EnemyCmd_Nop,
    EnemyCmd_Nop, EnemyCmd_Nop, EnemyCmd_Nop, EnemyCmd_Nop, EnemyCmd_Nop };
