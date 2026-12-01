#include "common.h"
#include "game/save.h"
#include "game/player.h"

extern SaveData *player_data_00201DC0;

void Player_SetStatByte(s32 arg0) {
    PlayerData *p;

    p = PlayerData_Get();
    if (p != NULL) {
        p->unk_E = arg0;
    }
    M2C_FIELD(player_data_00201DC0, s8 *, 0x2E) = arg0;
}
