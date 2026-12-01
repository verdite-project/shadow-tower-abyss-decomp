#include "common.h"
#include "game/player.h"

InventoryEntry *PlayerData_GetEquipEntry(void) {
    PlayerData *t = PlayerData_Get();
    s16 k;

    if (t->flags.b & 1) {
        k = t->equip[1];
    } else {
        k = t->equip[0];
    }
    if (k >= 0 && k <= 0x3FF) {
        return &t->inventory[k];
    }
    return NULL;
}
