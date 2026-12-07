#include "game/enemy.h"
#include "game/player.h"

u16 Enemy_GetPartMaxValue(Actor *actor, u8 part) {
    return actor->part_defs[part]->max_value;
}

u16 Enemy_AddPartValue(Actor *actor, u8 idx, s32 delta) {
    ActorPart *part = &actor->parts[idx];
    s32 value = part->value + delta;
    s32 max = actor->part_defs[idx]->max_value;

    if (value < 0) {
        value = 0;
    }

    if (max < value) {
        value = max;
    }

    part->value = value;

    return (u16)value;
}

u32 Enemy_GetHpPercent(Actor *actor) {
    f32 hp = u2f((u16)actor->body->hp);
    f32 max_hp = u2f(actor->def->max_hp);

    return 0.5f + 100.0f * (hp / max_hp);
}

u16 Enemy_GetMaxHp(Actor *actor) {
    return actor->def->max_hp;
}

u16 Enemy_AddHp(Actor *actor, s32 delta) {
    s32 *hp_ptr;
    s32 hp;
    s32 max_hp;

    hp_ptr = &actor->body->hp;
    hp = (u16)*hp_ptr + delta;
    max_hp = actor->def->max_hp;
    if (hp < 0) {
        hp = 0;
    }

    if (max_hp < hp) {
        hp = max_hp;
    }

    *hp_ptr = (u16)hp;
    actor->enemy.hp_change = delta;

    return hp;
}

u16 Enemy_GetHp(Actor *actor) {
    return actor->body->hp;
}

void Enemy_RecordDefeat(Actor *actor, u8 count_kill) {
    u8 own;
    u8 spawn;
    s32 area;
    u16 spawn_idx;
    MapObjArea **area_ref;
    MapSpawn *spawn_rec;

    own = actor->own_ids;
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

    MapState_IncCounter(area, spawn);
    MapState_GetCounter(area, spawn);
    if (count_kill) {
        MapState_AddKill(area);
    }
}

u64 Enemy_IsOutOfRange(Actor *actor) {
    return actor->enemy.out_of_range;
}

void Enemy_SetOutOfRange(Actor *actor, s32 value) {
    actor->enemy.out_of_range = value;
}

s32 Enemy_CheckOutOfRange(Actor *actor) {
    f32 range;
    Vec player_pos;
    Vec ahead;
    Vec delta;

    if ((u8)(actor->id == 0)) {
        return 0;
    }

    if ((actor->enemy.spawn_frames) < 3) {
        return 0;
    }

    if (actor->enemy.always_active) {
        return 0;
    }

    if (actor->enemy.air_state == ENEMY_AIR_HOVER) {
        return 0;
    }

    if (actor->enemy.air_state == ENEMY_AIR_FALL) {
        return 0;
    }

    if (actor->enemy.air_state == ENEMY_AIR_GROUND && !actor->enemy.on_ground) {
        return 0;
    }

    if (actor->body->ctl.base->dead) {
        return 0;
    }

    if (EnemyScr_IsAlwaysActive(actor)) {
        return 0;
    }

    if ((actor->enemy.spawn_frames) == 3) {
        range = 1000.0f;
        if (actor->area && *actor->area) {
            range = 100.0f * u2f((*actor->area)->sys->out_of_range_vertical);
        }

        Player_GetFootPos(&player_pos);
        {
            f32 dy = player_pos.y - actor->body->ctl.body->pos.y;

            if (dy < -range || !(dy <= range)) {
                return 1;
            }
        }
        range = 4000.0f;
        if (actor->area && *actor->area) {
            range = 100.0f * u2f((*actor->area)->sys->out_of_range_horizontal);
        }

        Player_GetForwardVector(&ahead);
        sceVu0ScaleVector(&ahead, &ahead, 0.5f * range);
        sceVu0AddVector(&ahead, &ahead, &player_pos);
        sceVu0SubVector(&delta, &actor->body->ctl.body->pos, &ahead);
        if (!(sceVu0InnerProduct(&delta, &delta) <= range * range)) {
            return 1;
        }
    }

    return 0;
}

u8 Enemy_GetCollider(Actor *actor, u8 collider, Vec **end, Vec **start) {
    u8 active = 0;
    ActorPart *part;

    if (actor->collider_count == 0) {
        *end = NULL;
        *start = NULL;

        return active;
    }

    part = &actor->parts[actor->collider_parts[collider]];
    *end = &part->collider_end;
    *start = &part->collider_start;
    if (!part->part_flags.f.broken) {
        active = 1;
    }

    return active;
}

u8 Enemy_GetColliderCount(Actor *actor) {
    return actor->collider_count;
}
