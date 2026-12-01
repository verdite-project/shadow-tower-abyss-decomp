#include "common.h"
#include "game/save.h"
#include "game/player.h"

void Player_SetStatByte(s32 arg0) {
    PlayerData *p;

    p = PlayerData_Get();
    if (p != NULL) {
        p->unk_E = arg0;
    }
    save_data_00201DC0->player.unk_E = arg0;
}
