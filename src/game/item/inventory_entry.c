#include "game/item.h"
#include "game/player.h"

InventoryEntry *Inventory_GetEntry(s16 i) {
    PlayerData *t = PlayerData_Get();

    if (i >= 0 && i <= 0x3FF) {
        return &t->inventory[i];
    }
    return NULL;
}
