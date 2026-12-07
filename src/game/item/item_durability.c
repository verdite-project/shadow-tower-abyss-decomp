#include "game/item.h"
#include "game/player.h"

s32 Item_IsDurabilityLow(s32 item_id, s32 in_stock) {
    ItemDefinition *def = &Item_GetTable()[item_id];
    f32 ratio;

    if (in_stock == 0) {
        if (def->category == ITEM_CATEGORY_ARMOUR) {
            ratio = (f32)Inventory_GetEntry(item_id)->durability / (f32)def->max_durability;
        } else if (def->category == ITEM_CATEGORY_WEAPON) {
            ratio = (f32)Inventory_GetEntry(item_id)->durability / (f32)def->max_durability;
        } else {
            return 0;
        }

        if (ratio <= 0.2f || Inventory_GetEntry(item_id)->durability < 5) {
            return 1;
        }
    } else {
        if (def->category == ITEM_CATEGORY_ARMOUR) {
            ratio = (f32)Inventory_GetSlot(item_id)->durability / (f32)def->max_durability;
        } else if (def->category == ITEM_CATEGORY_WEAPON) {
            ratio = (f32)Inventory_GetSlot(item_id)->durability / (f32)def->max_durability;
        } else {
            return 0;
        }

        if (ratio <= 0.2f || Inventory_GetSlot(item_id)->durability < 5) {
            return 1;
        }
    }

    return 0;
}
