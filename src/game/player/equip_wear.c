#include "game/item.h"
#include "game/player.h"
#include "sdk/stdlib.h"
#include "game/sound.h"
#include "game/item_id.h"

static inline InventoryEntry *Equip_SlotEntryInline(s32 slot) {
    PlayerData *pd = PlayerData_Get();

    if (slot >= 0 && slot < 10 && pd->equip[slot] != -1) {
        return &pd->inventory[pd->equip[slot]];
    }

    return 0;
}

void Equip_WearRing(u32 concentration) {
    ItemDefinition *items;
    s32 ring;
    s32 slot;
    InventoryEntry *entry;

    items = Item_GetTable();
    ring = PlayerData_Get()->equip[EQUIP_RING];
    if (ring > 0) {
        if (Equip_AddWear(
                    ring, (1.0f - 0.0007f * u2f(concentration)) * u2f(items[ring].cast_wear))) {
            Snd_PlaySe(SE_EQUIP_BREAK, SE_VOLUME_MAX);
        }

        for (slot = 0; slot <= 6; slot++) {
            entry = Equip_SlotEntryInline(slot);
            if (entry && entry->durability <= 0) {
                Equip_Assign(PlayerData_Get()->equip, slot, -1);
                Player_RecalcStats(STATS_HAND_RIGHT | STATS_HAND_LEFT);
            }
        }
    }
}

void Equip_WearActiveWeapon(void) {
    s32 slot;
    InventoryEntry *entry;

    if (Equip_AddWear(Equip_SlotItemInline(PlayerData_Get()->flags.f.left_hand), 1)) {
        Snd_PlaySe(SE_EQUIP_BREAK, SE_VOLUME_MAX);
    }

    for (slot = 0; slot <= 6; slot++) {
        entry = Equip_SlotEntryInline(slot);
        if (entry && entry->durability <= 0) {
            Equip_Assign(PlayerData_Get()->equip, slot, -1);
            Player_RecalcStats(STATS_HAND_RIGHT | STATS_HAND_LEFT);
        }
    }
}

void Equip_WearWeaponOnHit(s32 wear, s32 material) {
    PlayerData *pd;
    s32 factor;
    s32 slot;
    InventoryEntry *entry;

    pd = PlayerData_Get();
    if (material == 1) {
        factor = 1;
    } else if (material == 0) {
        factor = 2;
    } else {
        factor = 4;
    }

    wear *= factor;
    if (Equip_AddWear(Equip_SlotItemInline(pd->flags.f.left_hand), wear)) {
        Snd_PlaySe(SE_EQUIP_BREAK, SE_VOLUME_MAX);
    }

    for (slot = 0; slot <= 6; slot++) {
        entry = Equip_SlotEntryInline(slot);
        if (entry && entry->durability <= 0) {
            Equip_Assign(PlayerData_Get()->equip, slot, -1);
            Player_RecalcStats(STATS_HAND_RIGHT | STATS_HAND_LEFT);
        }
    }
}

void Equip_WearArmor(s32 damage, u32 solvent, s32 material, s32 part) {
    PlayerData *pd;
    s32 broken;
    s32 heavy;
    s32 factor;
    s32 wear;
    s32 slot;
    InventoryEntry *entry;

    pd = PlayerData_Get();
    broken = 0;
    if (part == ATTACK_PART_ANY) {
        part = rand() % 4;
    }

    if (damage * 100 / pd->summary.hp_max >= 5) {
        heavy = 3;
    } else {
        heavy = 1;
    }

    if (material == 1) {
        factor = 1;
    } else if (material == 0) {
        factor = 2;
    } else {
        factor = 4;
    }

    if (part == ATTACK_PART_HEAD) {
        wear = solvent * 0.01f + heavy * 3 * factor;
    } else {
        wear = solvent * 0.01f + heavy * factor;
    }

    if (Equip_AddWear(PlayerData_Get()->equip[EQUIP_HEAD], wear)) {
        broken = 1;
    }

    if (part == ATTACK_PART_BODY) {
        wear = solvent * 0.01f + heavy * 3 * factor;
    } else {
        wear = solvent * 0.01f + heavy * factor;
    }

    if (Equip_AddWear(PlayerData_Get()->equip[EQUIP_BODY], wear)) {
        broken = 1;
    }

    if (part == ATTACK_PART_ARMS) {
        wear = solvent * 0.01f + heavy * 3 * factor;
    } else {
        wear = solvent * 0.01f + heavy * factor;
    }

    if (Equip_AddWear(PlayerData_Get()->equip[EQUIP_ARMS], wear)) {
        broken = 1;
    }

    if (part == ATTACK_PART_LEGS) {
        wear = solvent * 0.01f + heavy * 3 * factor;
    } else {
        wear = solvent * 0.01f + heavy * factor;
    }

    if (Equip_AddWear(PlayerData_Get()->equip[EQUIP_LEGS], wear)) {
        broken = 1;
    }

    for (slot = 0; slot <= 6; slot++) {
        entry = Equip_SlotEntryInline(slot);
        if (entry && entry->durability <= 0) {
            Equip_Assign(PlayerData_Get()->equip, slot, -1);
            Player_RecalcStats(STATS_HAND_RIGHT | STATS_HAND_LEFT);
        }
    }

    if (broken) {
        Snd_PlaySe(SE_EQUIP_BREAK, SE_VOLUME_MAX);
    }
}

s32 Equip_AddWear(s16 id, s32 wear) {
    PlayerData *pd;
    ItemDefinition *items;
    s32 total;
    s32 divisor;
    s32 points;

    pd = PlayerData_Get();
    items = Item_GetTable();
    if (id < 0 || id >= ITEM_MAX) {
        return 0;
    }

    if (items[id].category == ITEM_CATEGORY_CONSUMABLE) {
        return 0;
    }

    if (pd->inventory[id].count <= 0) {
        return 0;
    }

    divisor = items[id].wear_divisor;
    total = pd->inventory[id].wear + wear;
    if (divisor <= 0) {
        divisor = 1;
    }

    points = total / divisor;
    if (pd->inventory[id].durability >= points) {
        pd->inventory[id].durability -= points;
    } else {
        pd->inventory[id].durability = 0;
    }

    pd->inventory[id].wear = total % divisor;

    return (u8)!pd->inventory[id].durability;
}

InventoryEntry *Equip_GetSlotEntry(s32 slot) {
    PlayerData *pd = PlayerData_Get();

    if (slot >= 0 && slot < 10) {
        s16 item_id = pd->equip[slot];

        if (item_id != -1) {
            return &pd->inventory[item_id];
        }
    }

    return NULL;
}

s32 Equip_GetSlotItem(s32 slot) {
    PlayerData *pd = PlayerData_Get();

    if (slot >= 0 && slot < 10) {
        return pd->equip[slot];
    }

    return -1;
}
