#include "game/input.h"
#include "game/input_port.h"
#include "game/map.h"
#include "game/player.h"
#include "obj3d.h"
#include "game/sound.h"

Vec player_held_item_rot;
Vec player_held_item_pos;
s32 player_held_item_frames;
s32 player_held_item_step;
Obj3D *player_held_item;

/* item.h is not included: its ItemObj_SpawnAt takes s16, this unit passes an s32 untouched. */
void Inventory_ChangeCount(s32 id, s32 n, s32 durability);
Obj3D *ItemObj_SpawnAt(s32 id, Vec *pos, Vec *rot);
void Inventory_Give(s32 item_id_in);
void ItemObj_GetScale(Obj3D *n, Vec *out);
void ItemObj_Free(Obj3D *o);
void ItemObj_GetMatrix(Obj3D *n, Mtx *out);

void Player_UpdateStatusSounds(void) {
    StatusSeInterval intervals;
    ActorCtl *ctl;
    PlayerData *pd;
    u32 dark_level;
    s8 status;
    PlayerData *pd2;
    s32 low_hp;
    s32 hp;
    s32 vol;

    ctl = Player_GetCtl();
    intervals = status_se_intervals;
    if (ctl != 0) {
        pd = PlayerData_Get();
        if (pd->immunity[STATUS_DARK] == 0 && pd->status[STATUS_DARK] != 0) {
            dark_level = pd->status[STATUS_DARK] >> 24;
        } else {
            dark_level = 0;
        }

        if (dark_level != 0 && frame_counter % intervals.w[dark_level - 1] == 0) {
            Player_PlayStatusSe(STATUS_DARK);
        }

        status = ctl->worst_status;
        if (status != -1) {
            if (frame_counter % intervals.w[ctl->worst_status_level - 1] == 0) {
                Player_PlayStatusSe(status);
            }
        }

        pd2 = ctl->status;
        low_hp = 0.3f * pd2->summary.hp_max;
        if (low_hp == 0) {
            low_hp = 1;
        }

        hp = pd2->summary.hp;
        if (hp <= low_hp) {
            vol = SE_VOLUME_MAX - (hp << 6) / low_hp;
            if (frame_counter % (hp * 10 / low_hp + 20) == 0) {
                Snd_PlaySe(SE_HEARTBEAT, vol);
                Vibe_StartLarge(0.8f, 1.0f, 0.0f, 0.2f, 2.0f);
            }
        }
    }
}

StatusSeInterval status_se_intervals = { .w = { 90, 45 } };

s32 Player_PlayStatusSe(u32 status) {
    switch (status) {
    case STATUS_POISON:
        return Snd_PlaySe(SE_STATUS_POISON, SE_VOLUME_MAX);
    case STATUS_PARALYZE:
        return Snd_PlaySe(SE_STATUS_PARALYZE, SE_VOLUME_MAX);
    case STATUS_DARK:
        return Snd_PlaySe(SE_STATUS_DARK, SE_VOLUME_MAX);
    case STATUS_GRAVITY:
        return Snd_PlaySe(SE_STATUS_GRAVITY, SE_VOLUME_MAX);
    case STATUS_CURSE:
        return Snd_PlaySe(SE_STATUS_CURSE, SE_VOLUME_MAX);
    case STATUS_SEAL:
        return Snd_PlaySe(SE_STATUS_SEAL, SE_VOLUME_MAX);
    case STATUS_OVERWEIGHT:
        return Snd_PlaySe(SE_STATUS_OVERWEIGHT, SE_VOLUME_MAX);
    default:
        return -1;
    }
}

void Player_PlayHurtSe(s32 unused0) {
    Snd_PlaySe(SE_PLAYER_HURT, SE_VOLUME_MAX);
}

void Player_PlayFallSe(void) {
    Snd_PlaySe(SE_PLAYER_FALL, SE_VOLUME_MAX);
}

s32 Player_PlayLandingSe(s32 surface) {
    switch (surface) {
    case 0:
        return Snd_PlaySe(SE_LAND_0, SE_VOLUME_MAX);
    case 1:
        return Snd_PlaySe(SE_LAND_1, SE_VOLUME_MAX);
    case 2:
        return Snd_PlaySe(SE_LAND_2, SE_VOLUME_MAX);
    case 3:
        return Snd_PlaySe(SE_LAND_3, SE_VOLUME_MAX);
    case 4:
        return Snd_PlaySe(SE_LAND_4, SE_VOLUME_MAX);
    case 5:
        return Snd_PlaySe(SE_LAND_5, SE_VOLUME_MAX);
    case 6:
        return Snd_PlaySe(SE_LAND_6, SE_VOLUME_MAX);
    case 7:
        return Snd_PlaySe(SE_LAND_7, SE_VOLUME_MAX);
    case 8:
        return Snd_PlaySe(SE_LAND_8, SE_VOLUME_MAX);
    case 9:
        return Snd_PlaySe(SE_LAND_9, SE_VOLUME_MAX);
    case 10:
        return Snd_PlaySe(SE_LAND_10, SE_VOLUME_MAX);
    case 11:
        return Snd_PlaySe(SE_LAND_11, SE_VOLUME_MAX);
    case 12:
        return Snd_PlaySe(SE_LAND_0, SE_VOLUME_MAX);
    case 13:
        return Snd_PlaySe(SE_LAND_2, SE_VOLUME_MAX);
    case 14:
        return Snd_PlaySe(SE_LAND_14, SE_VOLUME_MAX);
    case SURFACE_WATER:
        return Snd_PlaySe(SE_PLAYER_LAND_WATER, SE_VOLUME_MAX);
    default:
        return -1;
    }
}

s32 Player_PlayFootstepSe(u32 surface, s32 loud) {
    s32 volume;

    volume = (loud != 0) ? 0x7F : 0x35;
    switch (surface) {
    case 0:
        return Snd_PlaySe((Rand_Next() & 3) + SE_FOOTSTEP_0, volume);
    case 1:
        return Snd_PlaySe((Rand_Next() & 3) + SE_FOOTSTEP_1, volume);
    case 2:
        return Snd_PlaySe((Rand_Next() & 3) + SE_FOOTSTEP_2, volume);
    case 3:
        return Snd_PlaySe((Rand_Next() & 3) + SE_FOOTSTEP_3, volume);
    case 4:
        return Snd_PlaySe((Rand_Next() & 3) + SE_FOOTSTEP_4, volume);
    case 5:
        return Snd_PlaySe((Rand_Next() & 3) + SE_FOOTSTEP_5, volume);
    case 6:
        return Snd_PlaySe((Rand_Next() & 3) + SE_FOOTSTEP_6, volume);
    case 7:
        return Snd_PlaySe((Rand_Next() & 3) + SE_FOOTSTEP_7, volume);
    case 8:
        return Snd_PlaySe((Rand_Next() & 3) + SE_FOOTSTEP_8, volume);
    case 9:
        return Snd_PlaySe((Rand_Next() & 3) + SE_FOOTSTEP_9, volume);
    case 10:
        return Snd_PlaySe((Rand_Next() & 3) + SE_FOOTSTEP_10, volume);
    case 11:
        return Snd_PlaySe((Rand_Next() & 3) + SE_FOOTSTEP_11, volume);
    case 12:
        return Snd_PlaySe(SE_FOOTSTEP_12, volume);
    case 13:
        return Snd_PlaySe(SE_FOOTSTEP_13, volume);
    case 14:
        return Snd_PlaySe((Rand_Next() & 3) + SE_FOOTSTEP_14, volume);
    case SURFACE_WATER:
        return Snd_PlaySe((Rand_Next() & 3) + SE_FOOTSTEP_WATER, volume);
    default:
        return -1;
    }
}

void Player_PlayReloadSe(void) {
    Snd_PlaySe(SE_RELOAD, SE_VOLUME_MAX);
}

s32 Player_PlayHitObjectSe(s32 attack_kind, s32 material) {
    switch (attack_kind) {
    case 1:
        return Snd_PlaySe(material + SE_HIT_OBJECT, SE_VOLUME_MAX);
    case 2:
        return Snd_PlaySe(material + SE_HIT_OBJECT, SE_VOLUME_MAX);
    case 3:
        return Snd_PlaySe(material + SE_HIT_OBJECT, SE_VOLUME_MAX);
    case 4:
        return Snd_PlaySe(material + SE_HIT_OBJECT, SE_VOLUME_MAX);
    default:
        return -1;
    }
}

s32 Player_PlayHitEnemySe(s32 attack_kind, s32 material) {
    switch (attack_kind) {
    case 1:
        return Snd_PlaySe((material * 4) + SE_HIT_ENEMY, SE_VOLUME_MAX);
    case 2:
        return Snd_PlaySe((material * 4) + (SE_HIT_ENEMY + 3), SE_VOLUME_MAX);
    case 3:
        return Snd_PlaySe((material * 4) + (SE_HIT_ENEMY + 1), SE_VOLUME_MAX);
    case 4:
        return Snd_PlaySe((material * 4) + (SE_HIT_ENEMY + 2), SE_VOLUME_MAX);
    default:
        return -1;
    }
}

void Player_PlayGunshotSe(void) {
    Snd_PlaySe(SE_GUNSHOT, SE_VOLUME_MAX);
}

void Player_PlayBowReleaseSe(void) {
    Snd_PlaySe(SE_BOW_RELEASE, SE_VOLUME_MAX);
}

s32 Player_PlayMeleeSwingSe(s32 kind) {
    switch (kind) {
    case 1:
        return Snd_PlaySe(SE_SWING_1, SE_VOLUME_MAX);
    case 2:
        return Snd_PlaySe(SE_SWING_2, SE_VOLUME_MAX);
    case 3:
        return Snd_PlaySe(SE_SWING_3, SE_VOLUME_MAX);
    case 4:
        return Snd_PlaySe(SE_SWING_4, SE_VOLUME_MAX);
    default:
        return -1;
    }
}

void Player_PlayRaiseGunSe(void) {
    Snd_PlaySe(SE_WEAPON_RAISE, SE_VOLUME_MAX);
}

void Player_PlayDrawBowSe(void) {
    Snd_PlaySe(SE_WEAPON_RAISE, SE_VOLUME_MAX);
}

void Player_PlayNullSe(void) {
    Snd_PlaySe(SE_NONE, SE_VOLUME_MAX);
}

s8 Player_StepGiveItem(void) {
    Mtx mtx;
    Vec scale;

    if (player_held_item == NULL) {
        return -1;
    }

    switch (player_held_item_step) {
    case PLAYER_HELD_ITEM_SETTLE:
        if (!player_held_item->state.f.loading && player_held_item->state.f.loaded) {
            player_held_item_step++;
        }

        player_held_item_frames = 0;
        break;
    case PLAYER_HELD_ITEM_TO_HAND:
        Player_GetHandMatrix(&mtx, player_held_item, 0, frame_counter);
        Mtx_Lerp((Mtx *)player_held_item, (Mtx *)player_held_item, &mtx,
                1.0f - (f32)player_held_item_frames / 15.0f);
        if (player_held_item_frames < 0xF) {
            player_held_item_frames++;
        } else {
            player_held_item_frames = 0;
            player_held_item_step++;
        }

        break;
    case PLAYER_HELD_ITEM_FINISH:
        ItemObj_GetScale(player_held_item, &scale);
        Mtx_Compose(&mtx, &player_held_item_pos, &player_held_item_rot, &scale);
        Mtx_Lerp((Mtx *)player_held_item, (Mtx *)player_held_item, &mtx,
                1.0f - (f32)player_held_item_frames / 15.0f);
        player_held_item_frames++;
        if (player_held_item_frames >= 0xF) {
            ItemObj_Free(player_held_item);
            player_held_item = NULL;
            player_held_item_step = 0;
            player_held_item_frames = 0;

            return 1;
        }

        break;
    default:
        return 1;
    }

    return 0;
}

s32 Player_StartGiveItem(s32 item_id, s32 count, Vec *pos, Vec *rot) {
    s32 tmp_pos[sizeof(Vec) / sizeof(s32)];
    s32 hand_mtx[3 * sizeof(Vec) / sizeof(s32)];

    if (player_held_item != NULL) {
        ItemObj_Free(player_held_item);
    }

    player_held_item = ItemObj_SpawnAt(item_id, pos, rot);
    if (player_held_item != NULL) {
        Player_GetHandMatrix((Mtx *)hand_mtx, player_held_item, 1, frame_counter);
        sceVu0CopyVector(&player_held_item->pos, (Vec *)tmp_pos);
        ItemObj_GetMatrix(player_held_item, (Mtx *)player_held_item);
        sceVu0CopyVector(&player_held_item_pos, pos);
        sceVu0CopyVector(&player_held_item_rot, rot);
        {
            MapObjArea **area = player_map_area;

            player_held_item->area = area;
            player_held_item_step = PLAYER_HELD_ITEM_SETTLE;
            player_held_item_frames = 0;
            Inventory_ChangeCount(item_id, -count, 0);
        }

        return 0;
    }

    player_held_item_step = 0;
    player_held_item_frames = 0;

    return -1;
}

s32 Player_StepReceiveItem(void) {
    Mtx hand_mtx;

    if (player_held_item == NULL) {
        return -1;
    }

    switch (player_held_item_step) {
    case PLAYER_HELD_ITEM_SETTLE:
        if (!player_held_item->state.f.loading && player_held_item->state.f.loaded) {
            player_held_item_step++;
        }

        player_held_item_frames = 0;
        break;
    case PLAYER_HELD_ITEM_TO_HAND:
        if (player_held_item_frames < 0xF) {
            player_held_item_frames++;
        }

        Player_GetHandMatrix(&hand_mtx, player_held_item, 0, frame_counter);
        Mtx_Lerp((Mtx *)player_held_item, (Mtx *)player_held_item, &hand_mtx,
                1.0f - (f32)player_held_item_frames / 15.0f);
        if (input_ports[0].pressed & PAD_CIRCLE) {
            Inventory_Give(player_held_item->item_id);
            player_held_item_frames = 0;
            player_held_item_step++;
        }

        break;
    case PLAYER_HELD_ITEM_FINISH:
        Player_GetHandMatrix(&hand_mtx, player_held_item, 1, frame_counter);
        Mtx_Lerp((Mtx *)player_held_item, (Mtx *)player_held_item, &hand_mtx,
                1.0f - (f32)player_held_item_frames / 15.0f);
        player_held_item_frames++;
        if (player_held_item_frames >= 0xF) {
            ItemObj_Free(player_held_item);
            player_held_item = NULL;
            player_held_item_step = 0;
            player_held_item_frames = 0;

            return 1;
        }

        break;
    default:
        return 1;
    }

    return 0;
}

s32 Player_StartReceiveItem(s32 item_id, Vec *pos, Vec *rot, s32 unused) {
    if (player_held_item != NULL) {
        ItemObj_Free(player_held_item);
    }

    player_held_item = ItemObj_SpawnAt(item_id, pos, rot);
    if (player_held_item != NULL) {
        player_held_item->area = player_map_area;
        player_held_item_step = PLAYER_HELD_ITEM_SETTLE;
        player_held_item_frames = 0;

        return 0;
    }

    player_held_item_step = 0;
    player_held_item_frames = 0;

    return -1;
}

void Player_ReleaseHeldItem(void) {
    if (player_held_item != NULL) {
        ItemObj_Free(player_held_item);
    }

    player_held_item = NULL;
    player_held_item_step = 0;
    player_held_item_frames = 0;
    sceVu0CopyVector(&player_held_item_pos, &vec_zero);
    sceVu0CopyVector(&player_held_item_rot, &vec_zero);
}
