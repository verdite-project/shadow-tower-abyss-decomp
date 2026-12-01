#include "game/item.h"

InventoryEntry *Inventory_GetEntry(s16);
u8 *Inventory_GetSlot(s16);

s32 Item_GetStatValue(s32 idx, s32 flag) {
    ItemDefinition *e = &Item_GetTable()[idx];
    f32 r;

    if (flag == 0) {
        if (e->category == 1) {
            r = (f32)Inventory_GetEntry(idx)->durability / (f32)e->max_durability;
        } else if (e->category == 2) {
            r = (f32)Inventory_GetEntry(idx)->durability / (f32)e->max_durability;
        } else {
            return 0;
        }
        if (r <= 0.2f || Inventory_GetEntry(idx)->durability < 5) {
            return 1;
        }
    } else {
        if (e->category == 1) {
            r = (f32)*Inventory_GetSlot(idx) / (f32)e->max_durability;
        } else if (e->category == 2) {
            r = (f32)*Inventory_GetSlot(idx) / (f32)e->max_durability;
        } else {
            return 0;
        }
        if (r <= 0.2f || *Inventory_GetSlot(idx) < 5) {
            return 1;
        }
    }
    return 0;
}
