#include "common.h"
#include "game/save.h"
#include "game/player.h"

extern PlayerData *player_data_00201DC0;

void Player_SetStatByte(s32 arg0) {
    s32 temp_2;

    temp_2 = PlayerData_Get();
    if (temp_2 != 0) {
        M2C_FIELD(temp_2, s8 *, 0xE) = arg0;
    }
    M2C_FIELD(player_data_00201DC0, s8 *, 0x2E) = arg0;
}
