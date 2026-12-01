#include "game/item.h"
#include "game/ui.h"
#include "game/player.h"
#include "game/save.h"

static inline s16 equipmentCost(u32 id) {
    s16 v;
    ItemDefinition *e;
    InventoryEntry *q;

    v = 0;
    e = Item_GetTable();
    q = Inventory_GetEntry(id);
    if (id == -1) {
        return -1;
    }
    switch (e[id].category) {
    case 1:
        v = e[id].unk_3D;
        break;
    case 2:
        v = e[id].unk_3D;
        break;
    }
    if (q->durability <= 0) {
        return (100 - q->durability) * (v / 5) * 2;
    }
    return (100 - q->durability) * (v / 5);
}

void Shop_ApplyTransaction(void) {
    s16 n;
    s32 id;
    ItemDefinition *e;
    StockEntry *q;
    InventoryEntry *p;
    s16 v;
    s32 k;

    switch (shop_bss_004A3318[0]) {
    case 0:
        break;
    case 1: {
        s32 requested;
        s32 quantity;

        requested = D_004A3312[0];
        if (requested == 0) {
            break;
        }
        quantity = (s16)requested;
        id = shop_bss_004A3310[0];
        e = &Item_GetTable()[id];
        Inventory_GetSlot(id);
        Inventory_GetEntry(id)->durability = Inventory_GetSlot(id)->durability;
        Inventory_GetEntry(id)->rounds = Inventory_GetSlot(id)->rounds;
        Inventory_GetEntry(id)->wear = Inventory_GetSlot(id)->wear;
        Save_SetItemBit((s16)id);
        Inventory_RemoveOne(-e->unk_06 * quantity);
        k = -quantity;
        q = Inventory_GetSlot(id);
        if (k > 0) {
            q->stock += k;
            n = k;
        } else {
            k = -k;
            if (q->stock <= k) {
                n = q->stock;
                q->state = 0;
                q->stock = 0;
            } else {
                q->stock -= k;
                n = k;
            }
        }
        Inventory_GetEntry(id)->count += n;
        break;
    }
    case 2:
        Player_RecalcStats(3);
        id = shop_bss_004A3310[0];
        Inventory_GetSlot(id)->durability = Inventory_GetEntry(id)->durability;
        Inventory_GetSlot(id)->rounds = Inventory_GetEntry(id)->rounds;
        Inventory_GetSlot(id)->wear = Inventory_GetEntry(id)->wear;
        Inventory_GetSlot(id)->stock = 1;
        Inventory_GetSlot(id)->state = 1;
        Inventory_GetEntry(id)->count = 0;
        e = Item_GetTable();
        if (Inventory_GetSlot(id)->state == 2) {
            v = 5;
        } else if (Inventory_GetEntry(id)->durability <= 0) {
            v = 1;
        } else {
            v = e[id].unk_07;
        }
        Inventory_RemoveOne(v);
        break;
    case 3:
        n = D_004A3312[0];
        id = shop_bss_004A3310[0];
        Inventory_GetSlot(id)->durability = Inventory_GetEntry(id)->durability;
        Inventory_GetSlot(id)->rounds = Inventory_GetEntry(id)->rounds;
        Inventory_GetSlot(id)->wear = Inventory_GetEntry(id)->wear;
        Inventory_GetEntry(id)->count -= n;
        Inventory_GetSlot(id)->deposit += n;
        break;
    case 4:
        n = D_004A3312[0];
        id = shop_bss_004A3310[0];
        Inventory_GetEntry(id)->durability = Inventory_GetSlot(id)->durability;
        Inventory_GetEntry(id)->rounds = Inventory_GetSlot(id)->rounds;
        Inventory_GetEntry(id)->wear = Inventory_GetSlot(id)->wear;
        Save_SetItemBit((s16)id);
        Inventory_GetEntry(id)->count += n;
        Inventory_GetSlot(id)->deposit -= n;
        break;
    case 5:
        p = Inventory_GetEntry(*(s16 *)shop_bss_004A3310);
        id = shop_bss_004A3310[0];
        Inventory_GetSlot(id)->durability = Inventory_GetEntry(id)->durability;
        Inventory_GetSlot(id)->rounds = Inventory_GetEntry(id)->rounds;
        Inventory_GetSlot(id)->wear = Inventory_GetEntry(id)->wear;
        Inventory_GetSlot(id)->stock = 1;
        Inventory_GetSlot(id)->state = 1;
        Inventory_GetEntry(id)->count = 0;
        p->count = 0;
        PlayerData_Get()->hp = PlayerData_Get()->hp_max;
        PlayerData_Get()->mp = PlayerData_Get()->mp_max;
        break;
    case 6: {
        InventoryEntry *p;
        ItemDefinition *e3;
        u16 u;
        s32 id;

        p = Inventory_GetEntry(*(s16 *)shop_bss_004A3310);
        u = shop_bss_004A3310[0];
        e3 = &Item_GetTable()[id = u];
        PlayerData_Get()->hp -= equipmentCost(id);
        if (e3->category == 1) {
            p->durability = e3->max_durability;
        } else if (e3->category == 2) {
            p->durability = e3->max_durability;
        }
        Equip_SelectBest(0);
        break;
    }
    }
    shop_bss_004A3318[0] = 0;
}
