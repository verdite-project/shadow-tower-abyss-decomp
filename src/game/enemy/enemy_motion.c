#include "game/enemy.h"
#include "game/model.h"
#include "game/map.h"

/* As this unit calls them: the callers disagree on u8/s16 versus s32, so no header has them. */
void Enemy_SetBonusStats(Actor *, s32);
u8 EnemyScr_Turn(Actor *, s16);
u8 EnemyScr_React(Actor *, s16);

void Enemy_PlayMotion(
        Actor *actor, u8 part, s16 motion_id, s8 blend_adjust, s8 blend_adjust_b, u8 flags) {
    f32 scale;
    f32 blend;
    f32 blend_b;
    ActorCtl *ctl;
    MdlInst *inst;
    ActorPart *part_rec;
    ActorMotion *entry;
    u32 idx;

    scale = 1.0f;
    if ((u8)Enemy_GetStatus(actor) & ENEMY_STATUS_CURSE) {
        scale = 0.75f;
    }

    if (motion_id == -1) {
        return;
    }

    if (motion_id >= 1000 && part != 0xFF) {
        part_rec = Enemy_GetPart(actor, part);
        part_rec->motion_weight = 1.0f;
        part_rec->id = actor->motions[motion_id - 1000].motion;
        part_rec->motion_speed =
                scale * (u2f(actor->motions[motion_id - 1000].speed_scale) * FIX7_SCALE);
        part_rec->motion_frame = 0;

        return;
    }

    idx = (u16)motion_id;
    ctl = &actor->body->ctl;
    entry = &ctl->motions[idx];
    blend = 0.033333335f * (f32)(blend_adjust + entry->blend_adjust.blend_in);
    blend_b = 0.033333335f * (f32)(blend_adjust_b + entry->blend_adjust.blend_out);
    if (flags & 2) {
        blend = 0.0f;
        ctl->inst->blend_out = 0;
    } else if (flags & 1) {
        inst = ctl->inst;
        if (inst->motion_w == entry->motion &&
                !(inst->frame < Mdl_GetMotionLength(*ctl->model, entry->motion))) {
            blend = 0.0f;
            inst->blend_out = 0;
        }
    }

    Mdl_StartMotion(ctl->inst, ctl->motions[idx].motion,
            scale * (u2f(ctl->motions[idx].speed_scale) * FIX7_SCALE), blend, blend_b);
    sceVu0CopyVector(&ctl->body->prev_root_pos, &vec_zero);
}

/* Static, so CodeWarrior knows which registers it keeps and its callers do not reload them. */

static void Enemy_SetMotion(void *ptr, s16 motion, s8 blend_adjust, s8 blend_adjust_b, s32 flags) {
    Actor *actor = ptr;

    actor->enemy.next_motion = motion;
    actor->enemy.next_blend_adjust = blend_adjust;
    actor->enemy.next_blend_adjust_b = blend_adjust_b;
    actor->enemy.next_motion_flags = flags;
    if ((motion >= 8 && motion < 12) || (motion >= 16 && motion < 19) ||
            (motion >= 40 && motion < 44) || (motion >= 48 && motion < 51)) {
        actor->enemy.mode_motion = 1;
    } else {
        actor->enemy.mode_motion = 0;
    }
}

void Enemy_SelectMotion(Actor *actor, u8 kind, s16 value, s32 flags) {
    s16 motion = -1;

    switch (kind) {
    case 0:
        if (value == 0 && (actor->enemy.action_flags[actor->enemy.motion_set] & 0x400)) {
            value = !((Rand_Next() & 3) != 0);
        }

        motion = (actor->enemy.motion_set << 5) + (value | actor->enemy.unk_0_2);
        break;
    case 1:
        motion = (actor->enemy.motion_set << 5) + 2;
        break;
    case 2:
        motion = (actor->enemy.motion_set << 5) + 3;
        break;
    case 3:
        motion = value + ((actor->enemy.motion_set << 5) + 4) + actor->enemy.unk_0_1 * 2;
        break;
    case 4:
        if (actor->enemy.mode < 4) {
            motion = actor->enemy.mode + ((actor->enemy.motion_set << 5) + 8);
        } else {
            motion = (actor->enemy.mode - 4) + ((actor->enemy.motion_set << 5) + 0x10);
        }

        break;
    case 7:
        motion = (actor->enemy.motion_set << 5) + 0x14;
        break;
    case 8:
        motion = (actor->enemy.motion_set << 5) + 0x15;
        break;
    case 9:
        motion = (actor->enemy.motion_set << 5) + 0x16;
        break;
    case 13:
        motion = (actor->enemy.motion_set << 5) + 0x1A;
        break;
    case 14:
        motion = (actor->enemy.motion_set << 5) + 0x1B;
        break;
    case 15:
        motion = (actor->enemy.motion_set << 5) + 0x1C;
        break;
    case 16:
        motion = (actor->enemy.motion_set + 0xA0) + value * 2;
        break;
    case 0xFF:
        motion = value;
        break;
    }

    if (motion != -1) {
        Enemy_SetMotion(actor, motion, 5, 0, flags);
    }
}

s32 Enemy_StartIdleMotion(Actor *actor) {
    if (Enemy_IsInMotion(actor) == 0) {
        Enemy_SetMotion(actor, (actor->enemy.motion_set) * 32 + 0x13, 0, 0, 2);
        Enemy_SetInMotion(actor, 1);
    }

    return 0;
}

u8 Enemy_TryStartMoveMotion(Actor *actor) {
    u8 handled;
    s16 motion = (actor->enemy.move_mode & 3) + (actor->enemy.motion_set * 32 + 12);

    handled = EnemyScr_Move(actor, motion);
    if (!handled) {
        Enemy_SetMotion(actor, motion, 0, 0, 2);
    }

    Enemy_SetInMotion(actor, 1);

    return handled;
}

u8 Enemy_TryStartTurnMotion(Actor *actor) {
    u8 handled;
    s16 motion;

    motion = (actor->enemy.motion_set << 5) + 0x19;
    if ((u8)Enemy_GetAirState(actor) == ENEMY_AIR_HOVER) {
        motion = (actor->enemy.motion_set << 5) + 0x17;
        actor->enemy.jump_pending = 1;
    } else if ((u8)Enemy_GetAirState(actor) == ENEMY_AIR_FALL) {
        motion = (actor->enemy.motion_set << 5) + 0x17;
    }

    handled = EnemyScr_Turn(actor, motion);
    if (handled == 0) {
        Enemy_SetMotion(actor, motion, 0, 0, 2);
    }

    Enemy_SetInMotion(actor, 1);

    return handled;
}

u8 Enemy_TryStartAttackMotion(Actor *actor, u8 part, u8 variant) {
    u8 handled;
    s16 motion;

    if (part == 0xFF) {
        motion = (actor->enemy.motion_set << 5) + 0x18;
    } else {
        motion = Enemy_GetPartMotionBase(actor, part);
        motion += (s16)(actor->enemy.motion_set + 2 + variant * 2);
    }

    handled = EnemyScr_Attack(actor, motion, (u8)part);
    if (handled == 0) {
        Enemy_SetMotion(actor, motion, 0, 0, 2);
    }

    Enemy_SetInMotion(actor, 1);

    return handled;
}

u8 Enemy_TryStartReactMotion(Actor *actor, u8 part) {
    s16 motion;
    u8 handled;

    if ((u8)Enemy_GetAirState(actor) == ENEMY_AIR_HOVER) {
        motion = actor->enemy.motion_set * 32 + 0x17;
    } else if ((u8)Enemy_GetAirState(actor) == ENEMY_AIR_FALL) {
        motion = actor->enemy.motion_set * 32 + 0x17;
    } else if (part == 0xFF) {
        motion = actor->enemy.motion_set * 32 + 0x18;
    } else {
        motion = Enemy_GetPartMotionBase(actor, part);
        motion += (s32)actor->enemy.motion_set;
    }

    handled = EnemyScr_React(actor, motion);
    if (handled == 0) {
        Enemy_SetMotion(actor, motion, 0, 0, 2);
    }

    Enemy_SetInMotion(actor, 1);
    if ((u8)Enemy_GetAirState(actor) == ENEMY_AIR_HOVER) {
        actor->enemy.jump_pending = 1;
    }

    return handled;
}

static inline void Enemy_JumpInline(Actor *actor, f32 dt) {
    Vec step;
    ActorCtl *ctl = &actor->body->ctl;

    ctl->velocity.y = 333.2f * (u2f(actor->def->scale_y) / 4096.0f);
    sceVu0ScaleVector(&step, &ctl->velocity, dt);
    sceVu0AddVector(&ctl->pos, &step, &ctl->pos);
    Enemy_SetAirState(actor, ENEMY_AIR_FALL);
}

void Enemy_UpdateMotion(Actor *actor, f32 dt) {
    u8 step;
    u32 idx;
    ActorPart *part;
    f32 rem;
    f32 over;
    f32 length;
    f32 frame;
    MdlInst **inst;

    rem = dt;
    if ((u8)Enemy_GetAirState(actor) == ENEMY_AIR_HOVER) {
        if (actor->enemy.jump_pending) {
            Enemy_JumpInline(actor, dt);
            actor->enemy.jump_pending = 0;
        }
    } else {
        actor->enemy.jump_pending = 0;
    }

    if ((u8)Enemy_GetAirState(actor) == ENEMY_AIR_FALL && Enemy_IsOnGround(actor)) {
        Enemy_SetAirState(actor, ENEMY_AIR_GROUND);
        Enemy_SetMotion(actor,
                Enemy_IsDead(actor) ? (s16)((actor->enemy.motion_set << 5) + 0x1F)
                                    : (s16)((actor->enemy.motion_set << 5) + 0x1E),
                5, 0, 2);
        Enemy_SetInMotion(actor, 1);
    }

    for (step = 0; (rem > 0.0f) && step < 4; step++) {
        if (actor->enemy.next_motion >= 0) {
            if (actor->enemy.motion < 0) {
                actor->enemy.next_motion_flags = 2;
            }

            Enemy_PlayMotion(actor, 0xFF, actor->enemy.next_motion, actor->enemy.next_blend_adjust,
                    actor->enemy.next_blend_adjust_b, actor->enemy.next_motion_flags);
            actor->enemy.motion = actor->enemy.next_motion;
            actor->enemy.next_motion = -1;
        }

        if (Enemy_GetEndMotion(actor)) {
            Enemy_SetEndMotion(actor, 0);
            Enemy_SetUnk1Bit3IfIdle(actor, 0);
            Enemy_SetUnk1Bit4IfIdle(actor, 0);
        } else if (Enemy_GetUnk1Bit3(actor)) {
            Enemy_SetEndMotion(actor, 0);
            Enemy_SetUnk1Bit3IfIdle(actor, 0);
            Enemy_SetUnk1Bit4IfIdle(actor, 0);
        } else if (Enemy_GetUnk1Bit4(actor) && !actor->enemy.alt_events) {
            Enemy_SetEndMotion(actor, 0);
            Enemy_SetUnk1Bit3IfIdle(actor, 0);
            Enemy_SetUnk1Bit4IfIdle(actor, 0);
        } else {
            over = 0.0f;
            length = Enemy_GetMotionLength(actor, Enemy_GetMotion(actor));
            inst = &actor->body->ctl.inst;
            (*inst)->prev_frame = (*inst)->frame;
            (*inst)->frame = (*inst)->frame + rem * (*inst)->speed;
            if (!((*inst)->frame <= length)) {
                over = (*inst)->frame - length;
                (*inst)->frame = length;
            }

            rem = over;
            Enemy_SetEndMotion(actor, 0);
            Enemy_SetUnk1Bit3IfIdle(actor, 0);
            Enemy_SetUnk1Bit4IfIdle(actor, 0);
        }

        if (!(rem <= 0.0f)) {
            Enemy_SetInMotion(actor, 0);
            Enemy_SetBonusStats(actor, 0);
            if ((u8)Enemy_GetAirState(actor) == ENEMY_AIR_HOVER) {
                Enemy_JumpInline(actor, dt);
            }

            if ((u8)Enemy_GetAirState(actor) == ENEMY_AIR_FALL) {
                Enemy_SetMotion(actor, (actor->enemy.motion_set << 5) + 0x1D, 5, 0, 1);
                Enemy_SetInMotion(actor, 1);
            } else if (!actor->enemy.alt_events) {
                if (!Enemy_IsDead(actor) && !(u8)EnemyScr_MotionEnd(actor)) {
                    rem = 0.0f;
                }
            } else {
                if (!(u8)EnemyScr_MotionEndAlt(actor)) {
                    rem = 0.0f;
                }
            }
        }
    }

    if (!actor->enemy.alt_events && !(rem <= 0.0f) && Enemy_IsDead(actor)) {
        Enemy_SetNoActorCollision(actor, 1);
        Enemy_SetDying(actor, 1);
    }

    for (idx = 0; idx < actor->part_count; idx++) {
        part = Enemy_GetPart(actor, idx);
        if (part->motion_weight != 0.0f) {
            length = Mdl_GetMotionLength(*actor->body->ctl.model, part->id);
            frame = part->motion_frame;
            frame += dt * part->motion_speed;
            if (!(frame <= length)) {
                frame -= length;
            }

            part->motion_frame = frame;
        }
    }
}

void Enemy_ClearFlash(Actor *actor) {
    s32 zero = 0;

    actor->enemy.flash = zero;
}

u64 Enemy_IsFlashing(Actor *actor) {
    return actor->enemy.flash;
}

void Enemy_ResetVectors(Actor *actor, u8 unused) {
    Vec home;
    Vec home_rot;
    Vec pos;
    Vec rot;

    sceVu0CopyVector(&home, &actor->enemy.home_pos);
    sceVu0CopyVector(&home_rot, &actor->enemy.home_rot);
    sceVu0CopyVector(&pos, &actor->body->ctl.body->pos);
    sceVu0CopyVector(&rot, &actor->body->ctl.body->rot);
}

s32 Enemy_RaycastMapA(MapObjArea *area, CollHit *hit, CollSegment *seg, u8 mask, u8 flags) {
    CollSegment seg_copy;
    u16 i;

    seg_copy = *seg;
    if (flags & 1) {
        MapColl_SphereCastAll(area, hit, &seg_copy.p, mask, 0);
    }

    if ((flags & 2) && area != 0) {
        for (i = 0; i < area->entry_count; i++) {
            MapColl_SphereCast(area, hit, &seg_copy.p, i, mask, 0);
        }
    }

    return (sptr)hit->group_counts;
}

s32 Enemy_RaycastMapB(MapObjArea *area, CollHit *hit, CollLine *ray, u8 mask, u8 flags) {
    CollLine line;
    u16 j;

    line = *ray;
    if (flags & 1) {
        MapColl_CapsuleCastAll(area, hit, &line.start, mask, 1);
        if (hit->group_counts) {
            return (sptr)hit->group_counts;
        }
    }

    if ((flags & 2) && area) {
        for (j = 0; j < area->entry_count; j++) {
            MapColl_CapsuleCast(area, hit, &line.start, j, mask, 1);
            if (!(hit->group_counts != 0) == 0) {
                return (sptr)hit->group_counts;
            }
        }
    }

    return (sptr)hit->group_counts;
}

s32 Enemy_RaycastMapC(MapObjArea *area, CollHit *hit, CollLine *src, u8 mask, u8 flags) {
    CollLine line;
    u16 i;

    line = *src;
    if (flags & 1) {
        MapColl_CapsuleCastAll(area, hit, &line.start, mask, 0);
    }

    if ((flags & 2) && area != NULL) {
        for (i = 0; i < area->entry_count; i++) {
            MapColl_CapsuleCast(area, hit, &line.start, i, mask, 0);
        }
    }

    return (sptr)hit->group_counts;
}
