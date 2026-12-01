#include "game/item.h"

InventoryEntry *Inventory_GetEntry(s16);
ItemDefinition *Item_GetTable(void);
u8 *Inventory_GetSlot(s16);

s32 Item_GetStatValue(s32 idx, s32 flag) {
    ItemDefinition *e = &Item_GetTable()[idx];
    f32 r;

    if (flag == 0) {
        if (e->xA == 1) {
            r = (f32)Inventory_GetEntry(idx)->x0 / (f32)e->x3C;
        } else if (e->xA == 2) {
            r = (f32)Inventory_GetEntry(idx)->x0 / (f32)e->x3C;
        } else {
            return 0;
        }
        if (r <= 0.2f || Inventory_GetEntry(idx)->x0 < 5) {
            return 1;
        }
    } else {
        if (e->xA == 1) {
            r = (f32)*Inventory_GetSlot(idx) / (f32)e->x3C;
        } else if (e->xA == 2) {
            r = (f32)*Inventory_GetSlot(idx) / (f32)e->x3C;
        } else {
            return 0;
        }
        if (r <= 0.2f || *Inventory_GetSlot(idx) < 5) {
            return 1;
        }
    }
    return 0;
}
