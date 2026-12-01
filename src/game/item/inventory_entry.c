#include "game/item.h"

typedef struct {
    char pad[0xA0];
    InventoryEntry e[0x400];
} T;

void *PlayerData_Get(void);

InventoryEntry *Inventory_GetEntry(s16 i) {
    T *t = PlayerData_Get();

    if (i >= 0 && i <= 0x3FF) {
        return &t->e[i];
    }
    return NULL;
}
