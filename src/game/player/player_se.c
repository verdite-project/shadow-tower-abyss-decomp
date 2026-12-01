#include "m2c.h"
#include "game/player.h"
#include "game/data.h"
#include "sdk/libvu0.h"
#include "obj3d.h"
#include "game/math.h"

typedef struct {
    u8 pad[0x9C];
    s16 id;
    u8 pad2[0xA];
    u8 b0 : 1;
    u8 b1 : 1;
} O;

extern s32 game_main_sbss_00201E94;

/* .bss, from the top down (CodeWarrior writes it in reverse) */
f32 D_004B5DC0[0x4];
f32 D_004B5DB0[0x4];

extern s32 player_sbss_002022BC;

s32 Snd_PlaySe(s32, s32);
s32 Rand_Next();
void Mtx_Lerp(f32, void *, void *, void *);
void ItemObj_GetScale(Obj3D *, Vec *);
void ItemObj_Free(O *);
s8 *ItemObj_SpawnAt(s32, s32, s32);
void ItemObj_GetMatrix(s8 *, s8 *);
void Inventory_ChangeCount(s32, s32, s32, s32);
void Inventory_Give(s32);

s32 Player_PlayStatusSe(u32 arg0) {
    switch (arg0) {
    case 0:
        return Snd_PlaySe(0x131, 0x7F);
    case 1:
        return Snd_PlaySe(0x12F, 0x7F);
    case 2:
        return Snd_PlaySe(0x12D, 0x7F);
    case 3:
        return Snd_PlaySe(0x137, 0x7F);
    case 4:
        return Snd_PlaySe(0x133, 0x7F);
    case 5:
        return Snd_PlaySe(0x135, 0x7F);
    case 7:
        return Snd_PlaySe(0x139, 0x7F);
    default:
        return -1;
    }
}

void Player_PlayHurtSe(s32 unused0) {
    Snd_PlaySe(0x13B, 0x7F);
}

void Player_PlayLandSe(void) {
    Snd_PlaySe(0x118, 0x7F);
}

s32 Player_PlayStepSe(s32 arg0) {
    switch (arg0) {
    case 0:
        return Snd_PlaySe(0x8EA, 0x7F);
    case 1:
        return Snd_PlaySe(0x8EB, 0x7F);
    case 2:
        return Snd_PlaySe(0x8EC, 0x7F);
    case 3:
        return Snd_PlaySe(0x8EE, 0x7F);
    case 4:
        return Snd_PlaySe(0x8ED, 0x7F);
    case 5:
        return Snd_PlaySe(0x8F0, 0x7F);
    case 6:
        return Snd_PlaySe(0x8F1, 0x7F);
    case 7:
        return Snd_PlaySe(0x8F3, 0x7F);
    case 8:
        return Snd_PlaySe(0x8EF, 0x7F);
    case 9:
        return Snd_PlaySe(0x8F5, 0x7F);
    case 10:
        return Snd_PlaySe(0x8F6, 0x7F);
    case 11:
        return Snd_PlaySe(0x8F4, 0x7F);
    case 12:
        return Snd_PlaySe(0x8EA, 0x7F);
    case 13:
        return Snd_PlaySe(0x8EC, 0x7F);
    case 14:
        return Snd_PlaySe(0x8F2, 0x7F);
    case 16:
        return Snd_PlaySe(0x127, 0x7F);
    default:
        return -1;
    }
}

s32 Player_PlayMoveSe(u32 arg0, s32 arg1) {
    s32 temp_16;

    temp_16 = (arg1 != 0) ? 0x7F : 0x35;
    switch (arg0) {
    case 0:
        return Snd_PlaySe((Rand_Next() & 3) + 0xC8, temp_16);
    case 1:
        return Snd_PlaySe((Rand_Next() & 3) + 0xCD, temp_16);
    case 2:
        return Snd_PlaySe((Rand_Next() & 3) + 0x8A2, temp_16);
    case 3:
        return Snd_PlaySe((Rand_Next() & 3) + 0x8AC, temp_16);
    case 4:
        return Snd_PlaySe((Rand_Next() & 3) + 0x8A7, temp_16);
    case 5:
        return Snd_PlaySe((Rand_Next() & 3) + 0x8B6, temp_16);
    case 6:
        return Snd_PlaySe((Rand_Next() & 3) + 0x8BB, temp_16);
    case 7:
        return Snd_PlaySe((Rand_Next() & 3) + 0x8C5, temp_16);
    case 8:
        return Snd_PlaySe((Rand_Next() & 3) + 0x8B1, temp_16);
    case 9:
        return Snd_PlaySe((Rand_Next() & 3) + 0x8CF, temp_16);
    case 10:
        return Snd_PlaySe((Rand_Next() & 3) + 0x8D4, temp_16);
    case 11:
        return Snd_PlaySe((Rand_Next() & 3) + 0x8CA, temp_16);
    case 12:
        return Snd_PlaySe(0x8DE, temp_16);
    case 13:
        return Snd_PlaySe(0x8E3, temp_16);
    case 14:
        return Snd_PlaySe((Rand_Next() & 3) + 0x8C0, temp_16);
    case 16:
        return Snd_PlaySe((Rand_Next() & 3) + 0x8D9, temp_16);
    default:
        return -1;
    }
}

void Player_PlayAttackSe(void) {
    Snd_PlaySe(0x94A, 0x7F);
}

s32 Player_PlayHitObjectSe(s32 arg0, s32 arg1) {
    switch (arg0) { /* irregular */
    case 1:
        return Snd_PlaySe(arg1 + 0x952, 0x7F);
    case 2:
        return Snd_PlaySe(arg1 + 0x952, 0x7F);
    case 3:
        return Snd_PlaySe(arg1 + 0x952, 0x7F);
    case 4:
        return Snd_PlaySe(arg1 + 0x952, 0x7F);
    default:
        return -1;
    }
}

s32 Player_PlayHitEnemySe(s32 arg0, s32 arg1) {
    switch (arg0) { /* irregular */
    case 1:
        return Snd_PlaySe((arg1 * 4) + 0x928, 0x7F);
    case 2:
        return Snd_PlaySe((arg1 * 4) + 0x92B, 0x7F);
    case 3:
        return Snd_PlaySe((arg1 * 4) + 0x929, 0x7F);
    case 4:
        return Snd_PlaySe((arg1 * 4) + 0x92A, 0x7F);
    default:
        return -1;
    }
}

void Player_PlaySeA(void) {
    Snd_PlaySe(0x91B, 0x7F);
}

void Player_PlayMagicSe(void) {
    Snd_PlaySe(0x940, 0x7F);
}

s32 Player_PlaySwitchSe(s32 arg0) {
    switch (arg0) { /* irregular */
    case 1:
        return Snd_PlaySe(0x924, 0x7F);
    case 2:
        return Snd_PlaySe(0x927, 0x7F);
    case 3:
        return Snd_PlaySe(0x925, 0x7F);
    case 4:
        return Snd_PlaySe(0x926, 0x7F);
    default:
        return -1;
    }
}

void Player_PlaySwingSe(void) {
    Snd_PlaySe(0x91A, 0x7F);
}

void Player_PlaySwingSeB(void) {
    Snd_PlaySe(0x91A, 0x7F);
}

void Player_PlayNullSe(void) {
    Snd_PlaySe(0x270F, 0x7F);
}

s8 Player_ThrowItem(void) {
    f32 m[16];
    f32 v[4];
    u8 f;

    if (player_se_sbss_002022F0 == NULL) {
        return -1;
    }
    switch (player_se_sbss_002022F4) {
    case 1:
        f = M2C_FIELD(player_se_sbss_002022F0, u8 *, 0xA8);
        if (((u64)((s64)f << 0x3E) >> 0x3F) == 0 && (f & 1)) {
            player_se_sbss_002022F4++;
        }
        player_se_sbss_002022F8 = 0;
        break;
    case 2:
        Player_GetHandMatrix(
                (f32 *)m, (s32)player_se_sbss_002022F0, 0, (u32)game_main_sbss_00201E94);
        Mtx_Lerp(1.0f - (f32)player_se_sbss_002022F8 / 15.0f, player_se_sbss_002022F0,
                player_se_sbss_002022F0, m);
        if (player_se_sbss_002022F8 < 0xF) {
            player_se_sbss_002022F8++;
        } else {
            player_se_sbss_002022F8 = 0;
            player_se_sbss_002022F4++;
        }
        break;
    case 3:
        ItemObj_GetScale(player_se_sbss_002022F0, v);
        Mtx_Compose(m, D_004B5DB0, D_004B5DC0, v);
        Mtx_Lerp(1.0f - (f32)player_se_sbss_002022F8 / 15.0f, player_se_sbss_002022F0,
                player_se_sbss_002022F0, m);
        player_se_sbss_002022F8++;
        if (player_se_sbss_002022F8 >= 0xF) {
            ItemObj_Free(player_se_sbss_002022F0);
            player_se_sbss_002022F0 = NULL;
            player_se_sbss_002022F4 = 0;
            player_se_sbss_002022F8 = 0;
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

s32 Player_HoldItem(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp80[4];
    s32 sp50[12];

    if (player_se_sbss_002022F0 != NULL) {
        ItemObj_Free(player_se_sbss_002022F0);
    }
    player_se_sbss_002022F0 = ItemObj_SpawnAt(arg0, arg2, arg3);
    if (player_se_sbss_002022F0 != NULL) {
        Player_GetHandMatrix(
                (f32 *)sp50, (s32)player_se_sbss_002022F0, 1, (u32)game_main_sbss_00201E94);
        sceVu0CopyVector(player_se_sbss_002022F0 + 0x40, sp80);
        ItemObj_GetMatrix(player_se_sbss_002022F0, player_se_sbss_002022F0);
        sceVu0CopyVector(D_004B5DB0, (void *)arg2);
        sceVu0CopyVector(D_004B5DC0, (void *)arg3);
        {
            s32 t = player_sbss_002022BC;

            M2C_FIELD(player_se_sbss_002022F0, s32 *, 0x8C) = t;
            player_se_sbss_002022F4 = 1;
            player_se_sbss_002022F8 = 0;
            Inventory_ChangeCount(arg0, -arg1, 0, t);
        }
        return 0;
    }
    player_se_sbss_002022F4 = 0;
    player_se_sbss_002022F8 = 0;
    return -1;
}

s32 Player_DropItem(void) {
    u8 buf[0x40];

    if (((O *)player_se_sbss_002022F0) == NULL) {
        return -1;
    }
    switch (player_se_sbss_002022F4) {
    case 1:
        if (!((O *)player_se_sbss_002022F0)->b1 && ((O *)player_se_sbss_002022F0)->b0) {
            player_se_sbss_002022F4++;
        }
        player_se_sbss_002022F8 = 0;
        break;
    case 2:
        if (player_se_sbss_002022F8 < 0xF) {
            player_se_sbss_002022F8++;
        }
        Player_GetHandMatrix(
                (f32 *)buf, (s32)((O *)player_se_sbss_002022F0), 0, (u32)game_main_sbss_00201E94);
        Mtx_Lerp(1.0f - (f32)player_se_sbss_002022F8 / 15.0f, ((O *)player_se_sbss_002022F0),
                ((O *)player_se_sbss_002022F0), buf);
        if (map_command_bss_00317238[0] & 0x2000) {
            Inventory_Give(((O *)player_se_sbss_002022F0)->id);
            player_se_sbss_002022F8 = 0;
            player_se_sbss_002022F4++;
        }
        break;
    case 3:
        Player_GetHandMatrix(
                (f32 *)buf, (s32)((O *)player_se_sbss_002022F0), 1, (u32)game_main_sbss_00201E94);
        Mtx_Lerp(1.0f - (f32)player_se_sbss_002022F8 / 15.0f, ((O *)player_se_sbss_002022F0),
                ((O *)player_se_sbss_002022F0), buf);
        player_se_sbss_002022F8++;
        if (player_se_sbss_002022F8 >= 0xF) {
            ItemObj_Free(((O *)player_se_sbss_002022F0));
            ((O *)player_se_sbss_002022F0) = NULL;
            player_se_sbss_002022F4 = 0;
            player_se_sbss_002022F8 = 0;
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

s32 Player_PlaceItem(s32 arg0, s32 arg1, s32 arg2) {
    if (player_se_sbss_002022F0 != NULL) {
        ItemObj_Free(player_se_sbss_002022F0);
    }
    player_se_sbss_002022F0 = ItemObj_SpawnAt(arg0, arg1, arg2);
    if (player_se_sbss_002022F0 != NULL) {
        M2C_FIELD(player_se_sbss_002022F0, s32 *, 0x8C) = (s32)player_sbss_002022BC;
        player_se_sbss_002022F4 = 1;
        player_se_sbss_002022F8 = 0;
        return 0;
    }
    player_se_sbss_002022F4 = 0;
    player_se_sbss_002022F8 = 0;
    return -1;
}

void Player_ReleaseHeldItem(void) {
    if (player_se_sbss_002022F0 != NULL) {
        ItemObj_Free(player_se_sbss_002022F0);
    }
    player_se_sbss_002022F0 = NULL;
    player_se_sbss_002022F4 = 0;
    player_se_sbss_002022F8 = 0;
    sceVu0CopyVector(D_004B5DB0, &zero_vec_003139A0);
    sceVu0CopyVector(D_004B5DC0, &zero_vec_003139A0);
}
