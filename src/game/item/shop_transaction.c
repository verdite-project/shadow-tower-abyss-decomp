#include "game/item.h"
#include "game/player.h"

static inline s16 Shop_RepairCost(u32 item_id) {
    s16 rate;
    ItemDefinition *items;
    InventoryEntry *entry;

    rate = 0;
    items = Item_GetTable();
    entry = Inventory_GetEntry(item_id);
    if (item_id == -1) {
        return -1;
    }

    switch (items[item_id].category) {
    case ITEM_CATEGORY_ARMOUR:
        rate = items[item_id].repair_cost;
        break;
    case ITEM_CATEGORY_WEAPON:
        rate = items[item_id].repair_cost;
        break;
    }

    if (entry->durability <= 0) {
        return (100 - entry->durability) * (rate / 5) * 2;
    }

    return (100 - entry->durability) * (rate / 5);
}

void Shop_ApplyTransaction(void) {
    s16 moved;
    s32 item_id;
    ItemDefinition *def;
    StockEntry *slot;
    InventoryEntry *entry;
    s16 price;
    s32 delta;

    switch (shop_deal.pending) {
    case SHOP_PAGE_NONE:
        break;
    case SHOP_PAGE_BUY: {
        s32 requested;
        s32 quantity;

        requested = shop_deal.count;
        if (requested == 0) {
            break;
        }

        quantity = (s16)requested;
        item_id = shop_deal.item;
        def = &Item_GetTable()[item_id];
        Inventory_GetSlot(item_id);
        Inventory_GetEntry(item_id)->durability = Inventory_GetSlot(item_id)->durability;
        Inventory_GetEntry(item_id)->rounds = Inventory_GetSlot(item_id)->rounds;
        Inventory_GetEntry(item_id)->wear = Inventory_GetSlot(item_id)->wear;
        Save_SetItemBit((s16)item_id);
        Inventory_AddCunes(-def->price * quantity);
        delta = -quantity;
        slot = Inventory_GetSlot(item_id);
        if (delta > 0) {
            slot->stock += delta;
            moved = delta;
        } else {
            delta = -delta;
            if (slot->stock <= delta) {
                moved = slot->stock;
                slot->state = STOCK_STATE_UNLISTED;
                slot->stock = 0;
            } else {
                slot->stock -= delta;
                moved = delta;
            }
        }

        Inventory_GetEntry(item_id)->count += moved;
        break;
    }
    case SHOP_PAGE_SELL:
        Player_RecalcStats(STATS_HAND_RIGHT | STATS_HAND_LEFT);
        item_id = shop_deal.item;
        Inventory_GetSlot(item_id)->durability = Inventory_GetEntry(item_id)->durability;
        Inventory_GetSlot(item_id)->rounds = Inventory_GetEntry(item_id)->rounds;
        Inventory_GetSlot(item_id)->wear = Inventory_GetEntry(item_id)->wear;
        Inventory_GetSlot(item_id)->stock = 1;
        Inventory_GetSlot(item_id)->state = STOCK_STATE_LISTED;
        Inventory_GetEntry(item_id)->count = 0;
        def = Item_GetTable();
        if (Inventory_GetSlot(item_id)->state == STOCK_STATE_2) {
            price = 5;
        } else if (Inventory_GetEntry(item_id)->durability <= 0) {
            price = 1;
        } else {
            price = def[item_id].sell_price;
        }

        Inventory_AddCunes(price);
        break;
    case SHOP_PAGE_PUT:
        moved = shop_deal.count;
        item_id = shop_deal.item;
        Inventory_GetSlot(item_id)->durability = Inventory_GetEntry(item_id)->durability;
        Inventory_GetSlot(item_id)->rounds = Inventory_GetEntry(item_id)->rounds;
        Inventory_GetSlot(item_id)->wear = Inventory_GetEntry(item_id)->wear;
        Inventory_GetEntry(item_id)->count -= moved;
        Inventory_GetSlot(item_id)->deposit += moved;
        break;
    case SHOP_PAGE_DRAW:
        moved = shop_deal.count;
        item_id = shop_deal.item;
        Inventory_GetEntry(item_id)->durability = Inventory_GetSlot(item_id)->durability;
        Inventory_GetEntry(item_id)->rounds = Inventory_GetSlot(item_id)->rounds;
        Inventory_GetEntry(item_id)->wear = Inventory_GetSlot(item_id)->wear;
        Save_SetItemBit((s16)item_id);
        Inventory_GetEntry(item_id)->count += moved;
        Inventory_GetSlot(item_id)->deposit -= moved;
        break;
    case SHOP_PAGE_HEALING:
        entry = Inventory_GetEntry((s16)shop_deal.item);
        item_id = shop_deal.item;
        Inventory_GetSlot(item_id)->durability = Inventory_GetEntry(item_id)->durability;
        Inventory_GetSlot(item_id)->rounds = Inventory_GetEntry(item_id)->rounds;
        Inventory_GetSlot(item_id)->wear = Inventory_GetEntry(item_id)->wear;
        Inventory_GetSlot(item_id)->stock = 1;
        Inventory_GetSlot(item_id)->state = STOCK_STATE_LISTED;
        Inventory_GetEntry(item_id)->count = 0;
        entry->count = 0;
        PlayerData_Get()->summary.hp = PlayerData_Get()->summary.hp_max;
        PlayerData_Get()->summary.mp = PlayerData_Get()->summary.mp_max;
        break;
    case SHOP_PAGE_REPAIR: {
        InventoryEntry *entry;
        ItemDefinition *e3;
        u16 u;
        s32 item_id;

        entry = Inventory_GetEntry((s16)shop_deal.item);
        u = shop_deal.item;
        e3 = &Item_GetTable()[item_id = u];
        PlayerData_Get()->summary.hp -= Shop_RepairCost(item_id);
        if (e3->category == ITEM_CATEGORY_ARMOUR) {
            entry->durability = e3->max_durability;
        } else if (e3->category == ITEM_CATEGORY_WEAPON) {
            entry->durability = e3->max_durability;
        }

        Equip_MarkWornItems(0);
        break;
    }
    }

    shop_deal.pending = SHOP_PAGE_NONE;
}
