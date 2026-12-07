#include "game/map.h"
#include "game/enemy.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "game/player.h"
#include "game/entity.h"
#include "game/enemy_id.h"
#include "game/item.h"

/* Enemy_ExecMoveCmd's kinds word: the low byte picks the goal position, the high byte the
   goal rotation (EnemyScr_GetMoveCmd/GetMoveCmdAlt). */
typedef enum EnemyMovePosKind {
    ENEMY_MOVE_POS_OFFSET_AREA = 0, /* current position, x/z = x,y plus the area offset */
    ENEMY_MOVE_POS_PLAYER = 1,
    ENEMY_MOVE_POS_SELF = 2,
    ENEMY_MOVE_POS_PLAYER_OFFSET = 3, /* player, x/z += x,y */
    ENEMY_MOVE_POS_SELF_OFFSET = 4, /* self, x/z += x,y */
    ENEMY_MOVE_POS_PLAYER_LOCAL = 5, /* player's forward/right by x/y */
    ENEMY_MOVE_POS_SELF_LOCAL = 6, /* own forward/right by x/y */
    ENEMY_MOVE_POS_KEEP = 7,
    ENEMY_MOVE_POS_HOME = 8,
    ENEMY_MOVE_POS_HOME_OFFSET = 9,
    ENEMY_MOVE_POS_HOME_LOCAL = 10,
    ENEMY_MOVE_POS_TARGET = 11,
    ENEMY_MOVE_POS_HOME_WAYPOINT = 12 /* home, or the next waypoint from it */
} EnemyMovePosKind;

typedef enum EnemyMoveRotKind {
    ENEMY_MOVE_ROT_SELF_YAW = 0, /* own rotation, y = z */
    ENEMY_MOVE_ROT_PLAYER = 1,
    ENEMY_MOVE_ROT_SELF = 2,
    ENEMY_MOVE_ROT_FACE_PLAYER = 3,
    ENEMY_MOVE_ROT_FACE_AWAY = 4,
    ENEMY_MOVE_ROT_KEEP = 5,
    ENEMY_MOVE_ROT_HOME = 6,
    ENEMY_MOVE_ROT_TARGET = 7
} EnemyMoveRotKind;

typedef struct {
    u16 v[4];
} Ids;

Ids combat_default_target_ids = { 0x6400, 0x6400, 0x6400, 0x6400 };
u8 combat_side_mode = 1;

static u8 Enemy_CanSensePlayer(Actor *actor, f32 *out_dist, f32 *out_cos, f32 *out_dy);
/* As this unit calls them: the callers disagree on u8/s16 versus s32, so no header has them. */
void Enemy_Kill(Actor *, u8);
u8 Ent_GetTypeByte(u16 *);
void Enemy_SetBonusStats(Actor *, u8);
u8 Enemy_IsAiDisabled(void);
void EnemyScr_GetActionBias(Actor *, s8 *, u8, u8, u8);
u8 Enemy_GetDamagePart(Actor *, s32);

const u8 combat_motion_scores[] = { 2, 6, 8, 0xfe, 0xfe, 0xf8, 4, 4, 4, 0xf8, 0xfc, 0xfc, 2, 4, 4,
    4, 0xf8, 4, 4, 8, 4, 4, 4, 8, 0xf8, 6, 6, 1, 4, 4, 8, 6, 0xf8, 6, 1, 0xf8, 2, 8, 4, 4, 0xf8,
    0xff, 2, 6, 8, 0xfc, 0xfc, 0xf8, 0xf8, 6, 8, 0xfc, 0xfe, 0xfe, 0xf8, 1, 6, 8, 0xfc, 0xfe, 0xfe,
    0xf8, 1, 4, 8, 2, 0xfc, 0xfc, 0xf8, 0xfe, 4, 2, 0xf8, 6, 0xfc, 8, 0xfe, 0xfc, 4, 8, 0xfc, 0xfc,
    0xf8, 0xfc, 2, 6, 8, 0xfc, 0xfc, 0xf8, 0xf8, 6, 8, 0xfc, 0xfe, 0xfe, 0xf8, 1, 6, 8, 0xfc, 0xfe,
    0xfe, 0xf8, 1, 4, 2, 0xf8, 0xfc, 6, 8, 0xfe, 4, 8, 2, 0xfc, 0xfc, 0xf8, 0xfe, 0xfc, 4, 8, 0xfc,
    0xfc, 0xf8, 0xfc, 2, 6, 8, 0xf8, 0xf8, 0xf8, 0xf8, 6, 8, 8, 0xf8, 0xf8, 0xf8, 0xf8, 4, 8, 1,
    0xf8, 0xf8, 0xf8, 0xf8, 4, 8, 1, 0xf8, 0xf8, 0xf8, 0xf8, 4, 8, 1, 0xf8, 0xf8, 0xf8, 0xf8, 4, 8,
    1, 0xf8, 0xf8, 0xf8, 0xf8, 0, 0, 0, 0, 0, 0, 0, 0 };

static inline u8 Combat_SpreadClass(f32 value) {
    if (!(value <= -0.3f) && value < 0.3f) {
        return 0;
    }

    if (!(value <= -0.6f) && value < 0.6f) {
        if (value < 0.0f) {
            return 1;
        }

        return 2;
    }

    return 3;
}

void Combat_ChooseAction(
        Actor *actor, u8 mode, u8 *out_motion, u8 *out_variant, u8 *out_c, u8 *out_d) {
    u8 flag_a = 0;
    u8 flag_b = 0;
    u16 part_mask;
    f32 dist_sq, angle, yaw, near_range, far_range;
    s16 scores[7];
    s8 bias[7];
    u8 i;
    u8 angle_class, yaw_class, range_class, hits, count_b;
    s32 hits_b;
    s8 *row;
    u32 avg_damage;
    s32 max_hp;
    f32 ratio;
    u8 best;
    s8 best_score;

    part_mask = Enemy_GetActionFlags(actor);
    dist_sq = Enemy_GetDistToPlayer(actor);
    angle = Enemy_GetAngleToPlayer(actor);
    yaw = Enemy_GetYawToPlayer(actor);
    near_range = u2f(actor->enemy.near_range);
    far_range = u2f(actor->enemy.far_range);
    for (i = 0; i < 7; i++) {
        scores[i] = (s32)Rand_Range(16) - 8;
    }

    scores[3] -= 6;
    scores[4] -= 6;
    scores[5] -= 6;
    *out_motion = 0;
    *out_variant = 0;
    *out_c = 0;
    *out_d = 0;
    angle_class = Combat_SpreadClass(angle);
    yaw_class = Combat_SpreadClass(yaw);
    if (!(dist_sq <= far_range)) {
        row = ((s8(*)[6][7])combat_motion_scores)[angle_class][0];
        scores[0] += row[0];
        for (i = 1; i < 7; i++) {
            scores[i] += row[i];
        }

        range_class = 2;
    } else if (!(dist_sq <= (near_range + far_range) / 2.0f)) {
        row = ((s8(*)[6][7])(combat_motion_scores + 7))[angle_class][0];
        scores[0] += row[0];
        for (i = 1; i < 7; i++) {
            scores[i] += row[i];
        }

        range_class = 1;
    } else {
        row = ((s8(*)[7])(s8(*)[6][7])combat_motion_scores)[angle_class * 6 + 2 + yaw_class];
        scores[0] += row[0];
        for (i = 1; i < 7; i++) {
            scores[i] += row[i];
        }

        range_class = 0;
    }

    for (i = 0; i < 7; i++) {
        bias[i] = 0;
    }

    EnemyScr_GetActionBias(actor, bias, angle_class, yaw_class, range_class);
    for (i = 0; i < 1; i++) {
        scores[0] += bias[i];
    }

    for (i = 1; i < 7; i++) {
        scores[i] += bias[i];
    }

    if (range_class < 2 && bias[0] <= 0) {
        scores[0] = -127;
    }

    if ((u8)Enemy_HasHitActor(actor)) {
        scores[0] += 4;
        scores[1] -= 4;
        scores[2] -= 4;
        scores[3] += 4;
        scores[4] += 4;
        scores[5] += 4;
        scores[6] += 2;
    }

    Enemy_SetHitActor(actor, 0);
    if ((u8)Enemy_HasHitWall(actor)) {
        scores[0] -= 2;
        scores[1] += 4;
        scores[2] -= 2;
        scores[3] -= 4;
        scores[4] -= 4;
        scores[5] -= 4;
        scores[6] -= 2;
    }

    Enemy_SetHitWall(actor, 0);
    hits = Enemy_GetHitsTaken(actor);
    if (hits > 0) {
        max_hp = (u16)Enemy_GetMaxHp(actor);
        avg_damage = (u16)((max_hp - (u16)Enemy_GetHp(actor)) / hits);
        if (u2f(avg_damage) / (f32)Enemy_GetMaxHp(actor) < 0.15f) {
            scores[0] += 2;
            scores[1] += 2;
            scores[2] += 2;
            scores[3] -= 2;
            scores[4] -= 2;
            scores[5] -= 2;
            scores[6] -= 2;
        } else {
            scores[0] -= 1;
            scores[1] -= 1;
            scores[2] -= 2;
            scores[3] += 2;
            scores[4] += 2;
            scores[5] += 2;
            scores[6] += 2;
        }
    }

    hits_b = (u8)Enemy_GetHitsTaken(actor);
    count_b = Enemy_GetHitsLanded(actor);
    ratio = u2f(count_b);
    if ((u8)hits_b > 0) {
        ratio = u2f(count_b) / u2f(hits_b);
    }

    if (ratio < 0.5f) {
        scores[0] -= 1;
        scores[1] -= 1;
        scores[2] -= 2;
        scores[3] += 2;
        scores[4] += 2;
        scores[5] += 2;
        scores[6] += 1;
    } else if (ratio < 1.0f) {
        scores[0] -= 1;
        scores[1] -= 1;
        scores[2] -= 1;
        scores[3] += 1;
        scores[4] -= 1;
        scores[5] -= 1;
        scores[6] -= 1;
    } else {
        scores[0] += 4;
        scores[1] += 2;
        scores[2] -= 2;
        scores[3] -= 4;
        scores[4] -= 4;
        scores[5] -= 4;
        scores[6] -= 4;
    }

    if (!(part_mask & 1)) {
        scores[1] = -127;
    }

    if (!(part_mask & 7)) {
        scores[2] = -127;
    }

    if (!(part_mask & 0x38)) {
        scores[3] = -127;
    }

    if (!(part_mask & 0x38)) {
        scores[4] = -127;
    }

    if (!(part_mask & 0x1C0)) {
        scores[5] = -127;
    }

    scores[6] = -127;
    if (Player_IsAttacking() == 0) {
        scores[6] = -127;
    }

    best = 0;
    best_score = -126;
    for (i = 0; i < 7; i++) {
        if (best_score < scores[i]) {
            best_score = scores[i];
            best = i;
        }
    }

    switch (best) {
    case 0:
        *out_motion = 0;
        *out_variant = 0;
        flag_a = 0;
        *out_c = 0;
        flag_b = 0;
        *out_d = 0;
        break;
    case 1:
        if (part_mask & 1) {
            *out_motion = 3;
            *out_variant = 0;
            *out_c = 0;
            *out_d = 2;
            flag_a = 0;
            flag_b = 0;
        }

        break;
    case 2:
        if (part_mask & 2) {
            *out_motion = 3;
            *out_variant = 1;
            *out_c = 0;
            *out_d = 3;
            flag_a = 0;
            flag_b = 0;
        } else if (part_mask & 4) {
            *out_motion = 3;
            *out_variant = 1;
            *out_c = 0;
            *out_d = 3;
            flag_a = 1;
            flag_b = 0;
        } else if (part_mask & 1) {
            *out_motion = 3;
            *out_variant = 0;
            *out_c = 0;
            *out_d = 2;
            flag_a = 0;
            flag_b = 0;
        }

        break;
    case 3:
    case 4:
        if (part_mask & 8) {
            *out_motion = 0xD;
            *out_variant = 0;
            *out_c = 0;
            *out_d = 3;
            flag_a = 0;
            flag_b = 0;
        } else if (part_mask & 0x10) {
            *out_motion = 0xD;
            *out_variant = 0;
            *out_c = 0;
            *out_d = 3;
            flag_a = 0;
            flag_b = 0;
        } else if (part_mask & 0x20) {
            *out_motion = 0xD;
            *out_variant = 0;
            *out_c = 0;
            *out_d = 3;
            flag_a = 1;
            flag_b = 0;
        }

        if (best == 4 && *out_motion == 0xD) {
            *out_motion = 0xE;
        }

        break;
    case 5:
        if (part_mask & 0x40) {
            *out_motion = 0xF;
            *out_variant = 0;
            *out_c = 0;
            *out_d = 2;
            flag_a = 0;
            flag_b = 0;
        } else if (part_mask & 0x80) {
            *out_motion = 0xF;
            *out_variant = 0;
            *out_c = 0;
            *out_d = 2;
            flag_a = 0;
            flag_b = 0;
        } else if (part_mask & 0x100) {
            *out_motion = 0xF;
            *out_variant = 0;
            *out_c = 0;
            *out_d = 2;
            flag_a = 1;
            flag_b = 0;
        }

        break;
    case 6:
        if (part_mask & 0x200) {
            *out_motion = 2;
            *out_variant = 0;
            *out_c = 0;
            *out_d = 3;
            flag_a = 1;
            flag_b = flag_a;
        }

        break;
    }

    Enemy_SelectMotion(actor, *out_motion, *out_variant, 1);
    Enemy_SetInMotion(actor, flag_a);
    Enemy_SetBonusStats(actor, flag_b);
}

f32 Combat_CalcHitAngle(Actor *actor, f32 *out_threshold, f32 *out_extent, f32 *out_dist) {
    Vec delta_a;
    Vec delta_b;
    Vec delta_c;
    Vec horiz;
    f32 size_x;
    f32 size_y;
    /* kept for the match: removing it changes the code */
    f32 len_a, len_b;
    f32 dist;
    f32 threshold;
    f32 abs_dy;
    f32 extent;
    f32 factor;
    f32 tmp, far;
    Vec *pos;

    threshold = Enemy_GetHomeExtent(actor);
    size_x = 0.0f;
    size_y = 0.0f;
    Enemy_GetHomeAreaSize(actor, &size_x, &size_y);
    sceVu0SubVector(&delta_a, &actor->enemy.target_pos, Enemy_GetHomePosPtr(actor));
    pos = Enemy_GetPositionPtr(actor);
    sceVu0SubVector(&delta_b, pos, Enemy_GetHomePosPtr(actor));
    sceVu0SubVector(&delta_c, &actor->enemy.target_pos, Enemy_GetPositionPtr(actor));
    len_a = sqrtf(sceVu0InnerProduct(&delta_a, &delta_a));
    len_b = sqrtf(sceVu0InnerProduct(&delta_b, &delta_b));
    dist = sqrtf(sceVu0InnerProduct(&delta_c, &delta_c));
    sceVu0CopyVector(&horiz, &delta_a);
    abs_dy = horiz.y;
    abs_dy = (abs_dy < 0.0f) ? -abs_dy : abs_dy;
    horiz.y = 0.0f;
    extent = sqrtf(sceVu0InnerProduct(&horiz, &horiz)) / size_x;
    tmp = abs_dy / size_y;
    if (extent < tmp) {
        extent = tmp;
    }

    if (extent < threshold) {
        factor = 1.0f;
    } else if (threshold < 0.3f) {
        factor = 0.9f;
    } else if (extent < 0.8f) {
        factor = 0.8f;
    } else {
        far = u2f(actor->enemy.far_range);
        tmp = u2f(actor->enemy.near_range);
        if (dist < tmp) {
            factor = 0.8f;
        } else if (dist < far) {
            factor = 0.5f;
        } else {
            factor = 0.2f;
        }
    }

    if (out_threshold) {
        *out_threshold = threshold;
    }

    if (out_extent) {
        *out_extent = extent;
    }

    if (out_dist) {
        *out_dist = dist;
    }

    return factor;
}

void Combat_RollStatusEffects(Actor *actor, Attack *attack, ActorStats *stats) {
    s32 chance;

    chance = attack->hit.inflict[ITEM_STATUS_POISON] - stats->status_resist[ENEMY_RESIST_POISON];
    if ((s32)Rand_Range(0x63) < chance) {
        Enemy_AddStatusFlags(actor, ENEMY_STATUS_POISON);
    }

    chance = attack->hit.inflict[ITEM_STATUS_DARK] - stats->status_resist[ENEMY_RESIST_DARK];
    if ((s32)Rand_Range(0x63) < chance) {
        Enemy_AddStatusFlags(actor, ENEMY_STATUS_DARK);
    }

    chance = attack->hit.inflict[ITEM_STATUS_CURSE] - stats->status_resist[ENEMY_RESIST_CURSE];
    if ((s32)Rand_Range(0x63) < chance) {
        Enemy_AddStatusFlags(actor, ENEMY_STATUS_CURSE);
    }

    chance = attack->hit.inflict[ITEM_STATUS_SEAL] - stats->status_resist[ENEMY_RESIST_SEAL];
    if ((s32)Rand_Range(0x63) < chance) {
        Enemy_AddStatusFlags(actor, ENEMY_STATUS_SEAL);
    }

    if (stats->status_resist[ENEMY_RESIST_POISON] < 0x64 && actor->enemy.innate_poison) {
        Enemy_AddStatusFlags(actor, ENEMY_STATUS_POISON);
    }

    if (stats->status_resist[ENEMY_RESIST_DARK] < 0x64 && actor->enemy.innate_dark) {
        Enemy_AddStatusFlags(actor, ENEMY_STATUS_DARK);
    }

    if (stats->status_resist[ENEMY_RESIST_CURSE] < 0x64 && actor->enemy.innate_curse) {
        Enemy_AddStatusFlags(actor, ENEMY_STATUS_CURSE);
    }

    if (stats->status_resist[ENEMY_RESIST_SEAL] < 0x64 && actor->enemy.innate_seal) {
        Enemy_AddStatusFlags(actor, ENEMY_STATUS_SEAL);
    }
}

s32 Enemy_TurnTowardTarget(Actor *actor, f32 rate) {
    Vec to_target;
    Vec dir;
    Vec push_dir;
    f32 turn_rate;
    f32 mult;
    f32 target_yaw;
    f32 max_turn;
    f32 dist;
    f32 wrap;
    f32 yaw;
    f32 diff;
    MapRoute *route;
    Vec *area_offset;

    turn_rate = Enemy_GetTurnRateRad(actor);
    mult = 0.0f;
    switch (actor->enemy.turn_speed) {
    case ENEMY_TURN_NONE:
        mult = 0.0f;
        break;
    case ENEMY_TURN_HALF:
        mult = 0.5f;
        break;
    case ENEMY_TURN_NORMAL:
        mult = 1.0f;
        break;
    case ENEMY_TURN_FAST:
        mult = 1.5f;
        break;
    }

    if (actor->enemy.mode_motion && EnemyScr_IsHidden(actor)) {
        sceVu0SubVector(&to_target, &actor->enemy.target_pos, Enemy_GetPositionPtr(actor));
    } else {
        sceVu0SubVector(&to_target, &actor->enemy.route_pos, Enemy_GetPositionPtr(actor));
    }

    if (Enemy_HasHitWall(actor)) {
        if (!(sceVu0InnerProduct(&actor->enemy.wall_push, &actor->enemy.wall_push) <= 0.1f)) {
            sceVu0Normalize(&dir, &to_target);
            sceVu0Normalize(&push_dir, &actor->enemy.wall_push);
            sceVu0InterVector(&dir, &dir, &push_dir, 0.7f);
            target_yaw = Vec_YawAngle(&dir);
        } else {
            target_yaw = Vec_YawAngle(&to_target);
        }
    } else {
        target_yaw = Vec_YawAngle(&to_target);
    }

    diff = WRAP(target_yaw);
    if (Enemy_GetRotationPtr(actor)->y + PI < 0.0f) {
        wrap = TWO_PI;
    } else {
        wrap = 0.0f;
    }

    yaw = (Enemy_GetRotationPtr(actor)->y + PI) -
          TWO_PI * (s32)(INV_TWO_PI * (Enemy_GetRotationPtr(actor)->y + PI));
    diff -= yaw + wrap - PI;
    if (!(diff <= PI)) {
        diff -= TWO_PI;
    }

    if (diff < -PI) {
        diff += TWO_PI;
    }

    max_turn = mult * (turn_rate * rate);
    if (!(diff <= max_turn)) {
        diff = max_turn;
    }

    if (diff < -max_turn) {
        diff = -max_turn;
    }

    diff = WRAP(diff);
    Enemy_GetRotationPtr(actor)->y += diff;
    if (actor->enemy.waypoint == 0xFF) {
        to_target.y = 0.0f;
        dist = sqrtf(sceVu0InnerProduct(&to_target, &to_target));
        if (dist < 100.0f) {
            return 2;
        }

        if (dist < 300.0f) {
            return 1;
        }
    } else {
        route = Enemy_GetRoute(actor);
        area_offset = Enemy_GetAreaOffset(actor);
        if ((u8)(s32)Enemy_IsWaypointReachable(
                    route, area_offset, Enemy_GetPositionPtr(actor), actor->enemy.waypoint)) {
            return 2;
        }
    }

    return 0;
}

void Enemy_CalcAimOffset(Actor *actor, Vec *pos, Vec *tgt) {
    Vec to_pos;
    Vec side;
    Vec fwd;
    f32 len;
    f32 dy;
    f32 dot;

    sceVu0SubVector(&to_pos, pos, Enemy_GetPositionPtr(actor));
    to_pos.y = 0.0f;
    len = sqrtf(sceVu0InnerProduct(&to_pos, &to_pos));
    dy = tgt->y - Enemy_GetRotationPtr(actor)->y;
    if (len == 0.0f) {
        if (dy == 0.0f) {
            return;
        }
    } else {
        to_pos.x /= len;
        to_pos.y /= len;
        to_pos.z /= len;
    }

    Enemy_GetForwardVector(actor, &fwd);
    if (combat_side_mode == 0) {
        side.x = sinf(tgt->y);
        side.y = 0.0f;
        side.z = cosf(tgt->y);
    }

    if (combat_side_mode == 1) {
        side.x = -sinf(tgt->y);
        side.y = 0.0f;
        side.z = -cosf(tgt->y);
    }

    if (combat_side_mode == 2) {
        side.x = cosf(tgt->y);
        side.y = 0.0f;
        side.z = -sinf(tgt->y);
    }

    if (combat_side_mode == 3) {
        side.x = -cosf(tgt->y);
        side.y = 0.0f;
        side.z = sinf(tgt->y);
    }

    dot = sceVu0InnerProduct(&side, &to_pos);
    if (dot < -0.70710677f) {
        side.y = side.x;
        side.x = -side.z;
        side.z = side.y;
        side.y = 0.0f;
        dot = sceVu0InnerProduct(&side, &to_pos);
        if (len < 300.0f) {
            len = 500.0f;
        }

        if (!(len <= 600.0f)) {
            len = 400.0f;
        }

        if (dot < 0.0f) {
            pos->x += side.x * len;
            pos->z += side.z * len;
        } else {
            pos->x -= side.x * len;
            pos->z -= side.z * len;
        }
    } else if (dot < 0.70710677f) {
        if (len < 300.0f) {
            len = 500.0f;
        }

        if (!(len <= 600.0f)) {
            len = 400.0f;
        }

        pos->x -= side.x * len;
        pos->z -= side.z * len;
    }
}

u8 Enemy_UpdateMovement(Actor *actor) {
    Vec goal;
    Vec goal_rot;
    Vec to_goal;
    MapRoute *route;
    Vec *area_offset;
    u8 from_wp;
    u8 to_wp;
    u8 next_wp;
    f32 dist;

    sceVu0CopyVector(&goal, &actor->enemy.goal_pos);
    sceVu0CopyVector(&goal_rot, &actor->enemy.goal_rot);
    switch (actor->enemy.move_kind) {
    case ENEMY_MOVE_COPY_ROT:
        Enemy_CopyRotation(actor, &goal_rot);
        break;
    case ENEMY_MOVE_AIM:
        Enemy_CalcAimOffset(actor, &goal, &goal_rot);
        break;
    case ENEMY_MOVE_CIRCLE: {
        f32 ang;
        f32 x;
        f32 y;
        f32 z;

        ang = Enemy_GetRotationPtr(actor)->y + 0.17453293f;
        x = 200.0f * sinf(ang - PI);
        y = goal.y;
        z = 200.0f * cosf(ang - PI);
        goal.x = x;
        goal.y = y;
        goal.z = z;
        goal_rot.y = WRAP(ang);
        break;
    }
    case ENEMY_MOVE_BACK: {
        Vec away;
        f32 len;

        sceVu0SubVector(&away, &goal, Enemy_GetPositionPtr(actor));
        away.y = 0.0f;
        len = sqrtf(sceVu0InnerProduct(&away, &away));
        away.x /= len;
        away.y /= len;
        away.z /= len;
        away.x *= 8.0f;
        away.y *= 8.0f;
        away.z *= 8.0f;
        sceVu0SubVector(&goal, Enemy_GetPositionPtr(actor), &away);
        break;
    }
    }

    route = Enemy_GetRoute(actor);
    area_offset = Enemy_GetAreaOffset(actor);
    if (route) {
        from_wp = Enemy_PickNearestWaypointToward(route, area_offset, Enemy_GetPositionPtr(actor));
        to_wp = Enemy_PickNearestWaypointToward(route, area_offset, &goal);
        if (from_wp != 0xFF && to_wp != 0xFF && from_wp != to_wp) {
            next_wp = Waypoint_GetLink(route, from_wp, to_wp);
            if (!Enemy_PickWaypointDir(
                        route, area_offset, Enemy_GetPositionPtr(actor), from_wp, next_wp)) {
                next_wp = from_wp;
            }

            if (next_wp == to_wp) {
                next_wp = 0xFF;
            }

            if (next_wp != 0xFF) {
                Vec *q = Waypoint_Get(route, next_wp);

                if (q) {
                    sceVu0AddVector(&goal, q, area_offset);
                }
            }

            actor->enemy.waypoint = next_wp;
        } else {
            actor->enemy.waypoint = 0xFF;
        }
    } else {
        actor->enemy.waypoint = 0xFF;
    }

    sceVu0CopyVector(&actor->enemy.route_pos, &goal);
    sceVu0CopyVector(&actor->enemy.route_rot, &goal_rot);
    sceVu0SubVector(&to_goal, &actor->enemy.goal_pos, Enemy_GetPositionPtr(actor));
    to_goal.y = 0.0f;
    dist = sqrtf(sceVu0InnerProduct(&to_goal, &to_goal));
    if (dist < 100.0f) {
        return 2;
    }

    if (!(dist < 300.0f)) {
        return 0;
    }

    return 1;
}

void Enemy_ExecMoveCmd(Actor *actor, s32 cmd) {
    f32 x, y, z;
    u16 kinds;
    u8 pos_kind, rot_kind;

    kinds = EnemyScr_GetMoveCmdAlt(actor, cmd, &x, &y, &z);
    pos_kind = kinds & 0xFF;
    rot_kind = kinds >> 8;
    switch (pos_kind) {
    case ENEMY_MOVE_POS_OFFSET_AREA: {
        Vec *p;

        Enemy_CopyPosition(actor, &actor->enemy.goal_pos);
        p = Enemy_GetAreaOffset(actor);
        actor->enemy.goal_pos.x = x;
        actor->enemy.goal_pos.z = y;
        if (p) {
            actor->enemy.goal_pos.x += p->x;
            actor->enemy.goal_pos.z += p->z;
        }

        break;
    }
    case ENEMY_MOVE_POS_PLAYER:
        Player_CopyPosition(&actor->enemy.goal_pos);
        break;
    case ENEMY_MOVE_POS_SELF:
        Enemy_CopyPosition(actor, &actor->enemy.goal_pos);
        break;
    case ENEMY_MOVE_POS_PLAYER_OFFSET:
        Player_CopyPosition(&actor->enemy.goal_pos);
        actor->enemy.goal_pos.x += x;
        actor->enemy.goal_pos.z += y;
        break;
    case ENEMY_MOVE_POS_SELF_OFFSET:
        Enemy_CopyPosition(actor, &actor->enemy.goal_pos);
        actor->enemy.goal_pos.x += x;
        actor->enemy.goal_pos.z += y;
        break;
    case ENEMY_MOVE_POS_PLAYER_LOCAL: {
        Vec v;

        Player_CopyPosition(&actor->enemy.goal_pos);
        Player_GetForwardVector(&v);
        actor->enemy.goal_pos.x += v.x * x;
        actor->enemy.goal_pos.z += v.z * x;
        Player_GetRightVector((f32 *)&v);
        actor->enemy.goal_pos.x += v.x * y;
        actor->enemy.goal_pos.z += v.z * y;
        break;
    }
    case ENEMY_MOVE_POS_SELF_LOCAL: {
        Vec v;

        Enemy_CopyPosition(actor, &actor->enemy.goal_pos);
        Enemy_GetForwardVector(actor, &v);
        actor->enemy.goal_pos.x += v.x * x;
        actor->enemy.goal_pos.z += v.z * x;
        Enemy_GetRightVector(actor, &v);
        actor->enemy.goal_pos.x += v.x * y;
        actor->enemy.goal_pos.z += v.z * y;
        break;
    }
    case ENEMY_MOVE_POS_KEEP:
        break;
    case ENEMY_MOVE_POS_HOME:
        Enemy_CopyHomePos(actor, &actor->enemy.goal_pos);
        break;
    case ENEMY_MOVE_POS_HOME_OFFSET:
        Enemy_CopyHomePos(actor, &actor->enemy.goal_pos);
        actor->enemy.goal_pos.x += x;
        actor->enemy.goal_pos.z += y;
        break;
    case ENEMY_MOVE_POS_HOME_LOCAL: {
        Vec v;

        Enemy_CopyHomePos(actor, &actor->enemy.goal_pos);
        Enemy_GetForwardVector(actor, &v);
        actor->enemy.goal_pos.x += v.x * x;
        actor->enemy.goal_pos.z += v.z * x;
        Enemy_GetRightVector(actor, &v);
        actor->enemy.goal_pos.x += v.x * y;
        actor->enemy.goal_pos.z += v.z * y;
        break;
    }
    case ENEMY_MOVE_POS_TARGET:
        Enemy_CopyTargetPos(actor, &actor->enemy.goal_pos);
        break;
    case ENEMY_MOVE_POS_HOME_WAYPOINT: {
        MapRoute *route = Enemy_GetRoute(actor);
        Vec *area_offset = Enemy_GetAreaOffset(actor);

        Enemy_CopyHomePos(actor, &actor->enemy.goal_pos);
        if (route) {
            u8 wp = Enemy_PickWaypointToward(route, area_offset, Enemy_GetPositionPtr(actor));

            if (wp != 0xFF) {
                sceVu0AddVector(&actor->enemy.goal_pos, Waypoint_Get(route, wp), area_offset);
            }
        }

        break;
    }
    }

    switch (rot_kind) {
    case ENEMY_MOVE_ROT_SELF_YAW:
        Enemy_CopyRotation(actor, &actor->enemy.goal_rot);
        actor->enemy.goal_rot.y = z;
        break;
    case ENEMY_MOVE_ROT_PLAYER:
        Player_CopyRotation(&actor->enemy.goal_rot);
        break;
    case ENEMY_MOVE_ROT_SELF:
        Enemy_CopyRotation(actor, &actor->enemy.goal_rot);
        break;
    case ENEMY_MOVE_ROT_FACE_PLAYER: {
        Vec v;
        Vec *p = Player_GetPosition();

        sceVu0SubVector(&v, p, Enemy_GetPositionPtr(actor));
        v.y = 0.0f;
        actor->enemy.goal_rot.y = Vec_YawAngle(&v);
        break;
    }
    case ENEMY_MOVE_ROT_FACE_AWAY: {
        Vec v;

        sceVu0SubVector(&v, Enemy_GetPositionPtr(actor), Player_GetPosition());
        v.y = 0.0f;
        actor->enemy.goal_rot.y = Vec_YawAngle(&v);
        break;
    }
    case ENEMY_MOVE_ROT_KEEP:
        break;
    case ENEMY_MOVE_ROT_HOME:
        Enemy_CopyHomeRot(actor, &actor->enemy.goal_rot);
        break;
    case ENEMY_MOVE_ROT_TARGET:
        Enemy_CopyTargetRot(actor, &actor->enemy.goal_rot);
        break;
    }
}

void Enemy_ExecMoveCmdInt(Actor *actor, s32 cmd) {
    f32 x, y, z;
    u16 kinds;
    u8 pos_kind, rot_kind;

    kinds = EnemyScr_GetMoveCmd(actor, cmd, &x, &y, &z);
    pos_kind = kinds & 0xFF;
    rot_kind = kinds >> 8;
    switch (pos_kind) {
    case ENEMY_MOVE_POS_PLAYER:
        Player_CopyPosition(&actor->enemy.goal_pos);
        break;
    case ENEMY_MOVE_POS_SELF:
        Enemy_CopyPosition(actor, &actor->enemy.goal_pos);
        break;
    case ENEMY_MOVE_POS_KEEP:
        break;
    case ENEMY_MOVE_POS_HOME:
        Enemy_CopyHomePos(actor, &actor->enemy.goal_pos);
        break;
    case ENEMY_MOVE_POS_TARGET:
        Enemy_CopyTargetPos(actor, &actor->enemy.goal_pos);
        break;
    case ENEMY_MOVE_POS_HOME_WAYPOINT: {
        MapRoute *route = Enemy_GetRoute(actor);
        Vec *area_offset = Enemy_GetAreaOffset(actor);

        Enemy_CopyHomePos(actor, &actor->enemy.goal_pos);
        if (route) {
            u8 wp = Enemy_PickWaypointToward(route, area_offset, Enemy_GetPositionPtr(actor));

            if (wp != 0xFF) {
                sceVu0AddVector(&actor->enemy.goal_pos, Waypoint_Get(route, wp), area_offset);
            }
        }

        break;
    }
    }

    switch (rot_kind) {
    case ENEMY_MOVE_ROT_SELF_YAW:
        break;
    case ENEMY_MOVE_ROT_PLAYER:
        Player_CopyRotation(&actor->enemy.goal_rot);
        break;
    case ENEMY_MOVE_ROT_SELF:
        Enemy_CopyRotation(actor, &actor->enemy.goal_rot);
        break;
    case ENEMY_MOVE_ROT_FACE_PLAYER: {
        Vec v;
        Vec *p = Player_GetPosition();

        sceVu0SubVector(&v, p, Enemy_GetPositionPtr(actor));
        v.y = 0.0f;
        actor->enemy.goal_rot.y = Vec_YawAngle(&v);
        break;
    }
    case ENEMY_MOVE_ROT_FACE_AWAY: {
        Vec v;

        sceVu0SubVector(&v, Enemy_GetPositionPtr(actor), Player_GetPosition());
        v.y = 0.0f;
        actor->enemy.goal_rot.y = Vec_YawAngle(&v);
        break;
    }
    case ENEMY_MOVE_ROT_KEEP:
        break;
    case ENEMY_MOVE_ROT_HOME:
        Enemy_CopyHomeRot(actor, &actor->enemy.goal_rot);
        break;
    case ENEMY_MOVE_ROT_TARGET:
        Enemy_CopyTargetRot(actor, &actor->enemy.goal_rot);
        break;
    }
}

u8 Enemy_SelectTarget(Actor *actor, f32 *out_dist, f32 *out_cos, f32 *out_dy) {
    s32 it;
    s32 it2;
    Ids ids;
    Vec delta;
    Vec to_target;
    Vec fwd;
    u8 target_kind;
    u8 i;
    Actor *other;
    Actor *target;
    u16 param_idx;
    u32 other_idx;
    Actor *other_b;
    u8 type;
    f32 min_dist_sq;
    f32 dist_sq;
    f32 len;
    f32 cos_angle;
    f32 dy;

    target_kind = Enemy_GetTargetKind(actor);
    if (target_kind == ENEMY_TARGET_PLAYER) {
        return Enemy_CanSensePlayer(actor, out_dist, out_cos, out_dy);
    }

    target = NULL;
    Enemy_SetTargetingPlayer(actor, 0);
    if (target_kind == ENEMY_TARGET_PARTNER) {
        param_idx = Enemy_GetAreaSpawnId(actor);
        ids = combat_default_target_ids;
        switch (param_idx) {
        case 0x1068:
        case 0x1069:
            ids.v[0] = 0x106C;
            ids.v[1] = 0x106D;
            break;
        case 0x106A:
        case 0x106B:
            ids.v[0] = 0x106D;
            ids.v[1] = 0x106C;
            break;
        case 0x106C:
            ids.v[0] = 0x106B;
            ids.v[1] = 0x1068;
            ids.v[2] = 0x1069;
            ids.v[3] = 0x106A;
            break;
        case 0x106D:
            ids.v[0] = 0x106B;
            ids.v[1] = 0x106A;
            ids.v[2] = 0x1069;
            ids.v[3] = 0x1068;
            break;
        case 0x1078:
            ids.v[0] = 0x1079;
            break;
        case 0x1079:
            ids.v[0] = 0x1078;
            break;
        }

        it = 0;
        for (other = ActorList_Next(&it); other != NULL; other = ActorList_Next(&it)) {
            if (!Actor_IsPlayer(other) && !Enemy_IsDead(other)) {
                other_idx = (u16)Enemy_GetAreaSpawnId(other);
                for (i = 0; i < 4; i++) {
                    if (other_idx == ids.v[i]) {
                        target = other;
                        Enemy_CopyPosition(other, &actor->enemy.target_pos);
                        Enemy_CopyRotation(other, &actor->enemy.target_rot);
                        break;
                    }
                }
            }

            if (target) {
                break;
            }
        }
    } else if (target_kind == ENEMY_TARGET_GRUNDAM) {
        min_dist_sq = 4000000.0f;
        it2 = 0;
        for (other_b = ActorList_Next(&it2); other_b != NULL; other_b = ActorList_Next(&it2)) {
            if (!Actor_IsPlayer(other_b) && !Enemy_IsDead(other_b)) {
                type = Ent_GetTypeByte((u16 *)other_b);
                if (type >= ENEMY_MI_GRUNDAM && type < ENEMY_MI_GRUNDAMIS + 1 &&
                        Enemy_GetFloorType(other_b) == 0xF) {
                    sceVu0SubVector(
                            &delta, Enemy_GetPositionPtr(other_b), Enemy_GetPositionPtr(actor));
                    dist_sq = sceVu0InnerProduct(&delta, &delta);
                    if (dist_sq < min_dist_sq) {
                        min_dist_sq = dist_sq;
                        target = other_b;
                        Enemy_CopyPosition(other_b, &actor->enemy.target_pos);
                        Enemy_CopyRotation(other_b, &actor->enemy.target_rot);
                    }
                }
            }
        }
    }

    if (target != NULL) {
        sceVu0SubVector(&to_target, Enemy_GetPositionPtr(target), Enemy_GetPositionPtr(actor));
        sqrtf(sceVu0InnerProduct(&to_target, &to_target));
        dy = to_target.y;
        dy = dy < 0.0f ? -dy : dy;
        to_target.y = 0.0f;
        len = sqrtf(sceVu0InnerProduct(&to_target, &to_target));
        if (len > 0.0f) {
            to_target.x /= len;
            to_target.y /= len;
            to_target.z /= len;
        }

        Enemy_GetForwardVector(actor, &fwd);
        cos_angle = sceVu0InnerProduct(&to_target, &fwd);
        if (out_dist) {
            *out_dist = len;
        }

        if (out_cos) {
            *out_cos = cos_angle;
        }

        if (out_dy) {
            *out_dy = dy;
        }

        if (target_kind == ENEMY_TARGET_PARTNER) {
            dy = Enemy_GetPositionPtr(actor)->y - Player_GetPosition()->y;
            if (dy < -500.0f || !(dy <= 500.0f)) {
                return 0;
            }
        }

        return 1;
    }

    return Enemy_CanSensePlayer(actor, out_dist, out_cos, out_dy);
}

static u8 Enemy_CanSensePlayer(Actor *actor, f32 *out_dist, f32 *out_cos, f32 *out_dy) {
    f32 sight_scale;
    f32 active_scale;
    f32 scale_c;
    f32 scale_d;
    f32 near_scale;
    Vec to_player;
    Vec fwd;
    CollHit hit;
    CollLine seg;
    u8 sensed;
    ActorSenses *senses;
    f32 dist;
    f32 len;
    f32 cos_angle;
    f32 dy;

    sensed = 0;
    senses = Enemy_GetSenses(actor);
    Enemy_SetTargetingPlayer(actor, 1);
    EnemyScr_GetSightWeights(actor, &sight_scale, &active_scale, &scale_c, &scale_d, &near_scale);
    sceVu0SubVector(&to_player, Player_GetPosition(), Enemy_GetPositionPtr(actor));
    dist = sqrtf(sceVu0InnerProduct(&to_player, &to_player));
    dy = to_player.y;
    dy = dy < 0.0f ? -dy : dy;
    to_player.y = 0.0f;
    len = sqrtf(sceVu0InnerProduct(&to_player, &to_player));
    if (len > 0.0f) {
        to_player.x /= len;
        to_player.y /= len;
        to_player.z /= len;
    }

    Enemy_GetForwardVector(actor, &fwd);
    cos_angle = sceVu0InnerProduct(&to_player, &fwd);
    if (dist < u2fScale(senses->near_range, near_scale)) {
        sensed = 1;
    }

    if (sensed == 0) {
        if (Player_IsAttacking() || Player_IsCasting() || Player_IsRunning()) {
            if (dist < u2fScale(senses->active_range, active_scale)) {
                sensed = 1;
            }
        }
    }

    if (sensed == 0 && Enemy_IsSightTick(actor)) {
        if (len < u2fScale(senses->sight_range, sight_scale) && dy < u2f(senses->sight_height) &&
                !(cos_angle <= cosf(PI * u2f(senses->sight_angle) / 180.0f))) {
            sceVu0CopyVector(&seg.start, Enemy_GetPositionPtr(actor));
            seg.start.y -= 100.0f;
            seg.start.w = 1.0f;
            sceVu0CopyVector(&seg.end, Player_GetPosition());
            seg.end.y -= 100.0f;
            seg.end.w = 1.0f;
            memset(&hit, 0, sizeof(hit));
            if (map_areas[0]) {
                Enemy_RaycastMapB(*map_areas[0], &hit, &seg, 6, 7);
            }

            if (hit.group_counts == 0 && map_areas[1]) {
                Enemy_RaycastMapB(*map_areas[1], &hit, &seg, 6, 7);
            }

            if (hit.group_counts == 0) {
                sensed = 1;
            }
        }
    }

    if (out_dist) {
        *out_dist = len;
    }

    if (out_cos) {
        *out_cos = cos_angle;
    }

    if (out_dy) {
        *out_dy = dy;
    }

    if (Enemy_IsIgnoringPlayer(actor)) {
        sensed = 0;
    }

    Player_CopyPosition(&actor->enemy.target_pos);
    Player_CopyRotation(&actor->enemy.target_rot);

    return sensed;
}

void Combat_ChooseActionByMode(
        Actor *actor, u8 mode, u8 *out_motion, u8 *out_variant, u8 *out_c, u8 *out_d) {
    *out_motion = 0;
    *out_variant = 0;
    *out_c = 0;
    *out_d = 0;
    switch (mode) {
    case COMBAT_CHOOSE_SCORED:
        Combat_ChooseAction(actor, mode, out_motion, out_variant, out_c, out_d);
        break;
    case COMBAT_CHOOSE_HOME:
        Combat_ChooseHomeAction(actor, mode, out_motion, out_variant, out_c, out_d);
        break;
    }
}

s32 Combat_ApplyDamage(Actor *target, s32 part, Attack *attack, u8 attacker_type, s32 *out) {
    u8 part_idx;
    u8 attack_kind;
    u16 resist[8];
    u16 part_resist[8];
    ActorStats *stats;
    s32 damage;
    s32 neg_damage;
    u16 hp;
    s32 chance;
    u8 show_splatter;
    Vec *splatter_pos;

    part_idx = Enemy_GetDamagePart(target, part);
    attack_kind = attack->kind;
    if (out != NULL) {
        *out = 0;
    }

    if (Enemy_IsAiDisabled()) {
        return 0;
    }

    if (Enemy_IsDead(target)) {
        return 0;
    }

    if (Enemy_IsInvulnerable(target)) {
        return 0;
    }

    if (Enemy_IsFrameInvulnerable(target)) {
        return 0;
    }

    if ((u8)Enemy_GetAirState(target) == 2) {
        part_idx = 0xFF;
    }

    if ((u8)Enemy_GetAirState(target) == 1) {
        part_idx = 0xFF;
    }

    Enemy_SetLastAttackKind(target, (s8)attack_kind);
    if (part_idx == 0xFF) {
        stats = Enemy_GetStats(target);
        Enemy_ScaleStats(target, stats, resist);
        if (attacker_type == 0) {
            damage = Combat_CalcDamage(&attack->hit, resist, attack->magic);
        } else {
            damage = Combat_SumDamage(attack->hit.damage, resist);
        }

        Combat_RollStatusEffects(target, attack, stats);
        hp = Enemy_AddHp(target, -damage);
        if (Enemy_IsOneHitKill(target)) {
            hp = Enemy_AddHp(target, -(u16)Enemy_GetMaxHp(target) - 1);
        }

        if (hp > 0) {
            show_splatter = 1;
            Enemy_TryStartReactMotion(target, 0xFF);
        } else {
            show_splatter = 1;
            Enemy_TryStartTurnMotion(target);
            Enemy_Kill(target, attacker_type);
        }
    } else {
        Enemy_ScaleStats(target, &Enemy_GetPartValue(target, part_idx)->stats, part_resist);
        if (attacker_type == 0) {
            damage = Combat_CalcDamage(&attack->hit, part_resist, attack->magic);
        } else {
            damage = Combat_SumDamage(attack->hit.damage, part_resist);
        }

        Combat_RollStatusEffects(target, attack, Enemy_GetStats(target));
        neg_damage = -damage;
        hp = Enemy_AddHp(target, neg_damage);
        if (Enemy_IsOneHitKill(target)) {
            hp = Enemy_AddHp(target, -(u16)Enemy_GetMaxHp(target) - 1);
        }

        if (Enemy_AddPartValue(target, part_idx, neg_damage) > 0) {
            u16 hp_left = hp;

            show_splatter = 1;
            if (hp_left > 0) {
                Enemy_TryStartReactMotion(target, part_idx);
            } else {
                Enemy_TryStartTurnMotion(target);
                Enemy_Kill(target, attacker_type);
            }
        } else if (Enemy_IsPartFatal(target, part_idx)) {
            show_splatter = 0;
            Enemy_BreakPart(target, part_idx, 0);
            Enemy_TryStartAttackMotion(target, part_idx, attack_kind);
            Enemy_Kill(target, attacker_type);
            if (Enemy_PartSwitchesMotionSet(target, part_idx)) {
                Enemy_SetMotionSet(target, 1);
                EnemyScr_MotionSetChanged(target);
            }
        } else if (hp > 0) {
            show_splatter = 0;
            Enemy_BreakPart(target, part_idx, 0);
            Enemy_TryStartAttackMotion(target, part_idx, attack_kind);
            if (Enemy_PartSwitchesMotionSet(target, part_idx)) {
                Enemy_SetMotionSet(target, 1);
                EnemyScr_MotionSetChanged(target);
            }
        } else {
            show_splatter = 1;
            Enemy_TryStartTurnMotion(target);
            Enemy_Kill(target, attacker_type);
        }
    }

    if (show_splatter && damage > 0) {
        if (part_idx == 0xFF) {
            chance = damage * 50 / (u16)Enemy_GetMaxHp(target) + 0x19;
            if (chance > 0x4B) {
                chance = 0x4B;
            }

            if ((u32)(s32)Rand_Range(0x63) < chance) {
                splatter_pos = Enemy_GetBodyPosPtr(target);
                Hud_AddSplatter(splatter_pos, Enemy_GetSplatterKind(target));
            }
        } else {
            chance = damage * 50 / Enemy_GetPartMaxValue(target, part_idx) + 0x19;
            if (chance > 0x4B) {
                chance = 0x4B;
            }

            if ((u32)(s32)Rand_Range(0x63) < chance) {
                splatter_pos = Enemy_GetBoneMatrix(target, part_idx);
                Hud_AddSplatter(splatter_pos, Enemy_GetSplatterKind(target));
            }
        }
    }

    if (out != NULL) {
        *out = damage;
    }

    return 1;
}
