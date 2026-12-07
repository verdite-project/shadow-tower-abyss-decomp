#include "game/item.h"
#include "game/player.h"
#include "game/item_id.h"

void Equip_SetSlot(s32 slot, s16 item_id) {
    PlayerData *pd = PlayerData_Get();

    Equip_Assign(pd->equip, slot, item_id);
    Player_RecalcStats(STATS_HAND_RIGHT | STATS_HAND_LEFT);
}

void Equip_Assign(s16 *slots, s32 slot, s16 id) {
    ItemDefinition *items = Item_GetTable();
    s32 cur;

    if (slot < 0 || slot >= EQUIP_SLOT_COUNT) {
        return;
    }

    if (slots == NULL) {
        return;
    }

    if (slot >= EQUIP_HEAD) {
        if (id == slots[slot]) {
            slots[slot] = -1;
        } else {
            slots[slot] = id;
        }

        return;
    }

    cur = slots[slot];
    if (id == -1 || id == cur) {
        if (cur <= 0) {
            return;
        }

        if (ItemType_IsTwoHandedInline(items[cur].type)) {
            slots[slot] = -1;
            slots[!slot] = -1;
        } else {
            slots[slot] = -1;
        }

        return;
    }

    if (ItemType_IsTwoHandedInline(items[id].type)) {
        slots[slot] = id;
        slots[!slot] = id;

        return;
    }

    if (cur > 0 && ItemType_IsTwoHandedInline(items[cur].type)) {
        slots[slot] = -1;
        slots[!slot] = -1;
    }

    slots[slot] = id;
    if (slots[!slot] == id) {
        slots[!slot] = -1;
    }
}

s32 Equip_IsStatusImmune(s32 status) {
    ItemDefinition *items = (ItemDefinition *)Item_GetTable();
    s32 i;
    s16 item_id;

    for (i = EQUIP_HEAD; i <= EQUIP_AMULET; i++) {
        item_id = Equip_SlotItemInline(i);
        if (item_id > 0 && items[item_id].category == ITEM_CATEGORY_ARMOUR) {
            switch (status) {
            case STATUS_POISON:
                if (items[item_id].armour.resist[0] >= 100) {
                    return 1;
                }

                break;
            case STATUS_PARALYZE:
                if (items[item_id].armour.resist[1] >= 100) {
                    return 1;
                }

                break;
            case STATUS_DARK:
                if (items[item_id].armour.resist[2] >= 100) {
                    return 1;
                }

                break;
            case STATUS_GRAVITY:
                if (items[item_id].armour.resist[4] >= 100) {
                    return 1;
                }

                break;
            case STATUS_CURSE:
                if (items[item_id].armour.resist[3] >= 100) {
                    return 1;
                }

                break;
            case STATUS_SEAL:
                if (items[item_id].armour.resist[5] >= 100) {
                    return 1;
                }

                break;
            }
        }
    }

    return 0;
}
