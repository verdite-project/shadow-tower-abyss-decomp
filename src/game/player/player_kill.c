#include "common.h"
#include "game/player.h"

void Player_UpdateEquipModel(ActorCtl *, s32);

void Player_AddBaseStats(u16 *add) {
    ActorCtl *c;
    PlayerData *p;
    s32 i;

    p = PlayerData_Get();
    for (i = 0; i < 8; i++) {
        p->stats[i] += add[i];
        if ((s16)p->stats[i] < 0) {
            p->stats[i] = 0;
        }
        if ((s16)p->stats[i] > 999) {
            p->stats[i] = 999;
        }
    }
    Player_RecalcStats(3);
    c = Player_GetBodyState();
    if (c != NULL) {
        Player_UpdateEquipModel(c, 0);
        Player_UpdateEquipModelA(c, 0);
    }
}

s32 PlayerData_GetCunes(void) {
    return (s16)PlayerData_Get()->inventory[1].count;
}
