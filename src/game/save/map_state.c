#include "game/save.h"
#include "game/item.h"
#include "game/item_id.h"

s16 map_state_ids[] = { 0xa, 0xb, 0xc, 0xd, 0x16, 0x21, 0x28, 0x29, 0x2a, 0x2b, 0x32, 0x33, 0x34,
    0x35, 0x3c, 0x3d, 0x3e, 0x3f, 0x40, 0x46, 0x47, 0x50, 0x51, 0x52, 0x53, 0x5a, 0x5b, 0x5c, 0x64,
    0x65, 0x6e, 0x6f, 0x70, 0x78, 0x79, 0x7a, 0x7b, 0x82, 0x83, 0x84, 0x8c, 0x96, 0, 0, 0, 0, 0,
    0 };

static inline u32 MapState_FindSlot(s32 id) {
    u32 i;

    for (i = 0; i < 42; i++) {
        if (id == map_state_ids[i]) {
            return i;
        }
    }

    return -1;
}

void Inventory_AddItem(s16 item_id, u8 count) {
    ItemDefinition *items;
    StockEntry *entry;
    MapState *state;
    s32 j;
    s32 k;
    s32 on_map;

    items = Item_GetTable();
    if (0 > item_id || item_id >= ITEM_MAX) {
        entry = NULL;
    } else {
        entry = &save_data->stock[item_id];
    }

    if (count == 0 || entry == NULL) {
        return;
    }

    if (items[item_id].category != ITEM_CATEGORY_CONSUMABLE) {
        if (Inventory_GetCount(item_id) != 0) {
            return;
        }

        if ((save_data->stock[item_id].state ? save_data->stock[item_id].stock : 0) != 0) {
            return;
        }

        if (save_data->stock[item_id].deposit != 0) {
            return;
        }

        on_map = 0;
        state = save_data->map.states;
        for (j = 0; j < 42; j++, state++) {
            for (k = 0; k < 16; k++) {
                if (item_id == state->items.ids[k]) {
                    on_map++;
                }
            }
        }

        if (on_map != 0) {
            return;
        }
    }

    switch (items[item_id].category) {
    case ITEM_CATEGORY_CONSUMABLE:
        entry->stock += count;
        if (entry->stock > 99) {
            entry->stock = 99;
        }

        entry->state = STOCK_STATE_NEW;
        break;
    case ITEM_CATEGORY_ARMOUR:
        entry->durability = items[item_id].max_durability;
        entry->wear = 0;
        entry->stock = 1;
        entry->rounds = 0;
        entry->deposit = 0;
        entry->state = STOCK_STATE_NEW;
        break;
    case ITEM_CATEGORY_WEAPON:
        entry->durability = items[item_id].max_durability;
        entry->wear = 0;
        entry->stock = 1;
        entry->rounds = 0;
        entry->deposit = 0;
        entry->state = STOCK_STATE_NEW;
        if (ItemType_GetRangedKind(items[item_id].type) == WEAPON_RANGED_GUN) {
            entry->rounds = items[item_id].magazine_size;
        }

        break;
    }
}

StockEntry *Inventory_GetSlot(s16 item_id) {
    if (0 > item_id || item_id >= ITEM_MAX) {
        return NULL;
    }

    return &save_data->stock[item_id];
}

void MapState_ClearItems(s32 map_id) {
    s32 slot;
    s32 item_idx;

    slot = MapState_FindSlot(map_id);
    if (slot != -1) {
        for (item_idx = 0; item_idx < 16; item_idx++) {
            save_map->states[slot].items.ids[item_idx] = -1;
            sceVu0CopyVector(&save_map->states[slot].items.pos[item_idx], &vec_zero);
        }
    }
}

s16 MapState_GetObjectPos(s32 map_id, u32 item_idx, Vec *pos, Vec *rot) {
    u32 slot = MapState_FindSlot(map_id);

    if (slot == -1) {
        return 0;
    }

    if (pos) {
        pos->x = save_map->states[slot].items.pos[item_idx].x;
        pos->y = save_map->states[slot].items.pos[item_idx].y;
        pos->z = save_map->states[slot].items.pos[item_idx].z;
        pos->w = 1.0f;
    }

    if (rot) {
        rot->y = save_map->states[slot].items.pos[item_idx].w;
        rot->w = 0.0f;
        rot->z = 0.0f;
        rot->x = 0.0f;
    }

    return save_map->states[slot].items.ids[item_idx];
}

void MapState_SetObjectPos(s32 map_id, s32 item_idx, s16 item_id, Vec *pos, Vec *rot) {
    u32 slot = MapState_FindSlot(map_id);

    if (slot == -1) {
        return;
    }

    save_map->states[slot].items.ids[item_idx] = item_id;
    if (item_id != -1) {
        save_map->states[slot].items.pos[item_idx].x = pos->x;
        save_map->states[slot].items.pos[item_idx].y = pos->y;
        save_map->states[slot].items.pos[item_idx].z = pos->z;
        save_map->states[slot].items.pos[item_idx].w = rot->y;
    } else {
        save_map->states[slot].items.pos[item_idx].w = 0.0f;
        save_map->states[slot].items.pos[item_idx].z = 0.0f;
        save_map->states[slot].items.pos[item_idx].y = 0.0f;
        save_map->states[slot].items.pos[item_idx].x = 0.0f;
    }
}

s32 Save_TestItemBit(s16 item_id) {
    return (save_data->item_bits[item_id / 32] & (1 << (item_id % 32))) != 0;
}

void Save_SetItemBit(s32 item_id_in) {
    s16 item_id = item_id_in;

    save_data->item_bits[item_id / 32] |= 1 << (item_id % 32);
}

s32 MapState_TestBit(s32 map_id, s16 bit) {
    s32 slot = MapState_FindSlot(map_id);

    if (slot == -1) {
        return 0;
    }

    return (save_map->states[slot].bits[bit / 32] & (1 << (bit % 32))) != 0;
}

void MapState_SetBit(s32 map_id, s16 bit) {
    u32 slot = MapState_FindSlot(map_id);

    if (slot != -1) {
        save_map->states[slot].bits[bit / 32] |= 1 << (bit % 32);
    }
}

s32 MapState_GetField(u32 map_id, u16 field) {
    u32 slot = MapState_FindSlot(map_id);
    s32 shift;
    s32 bit;

    if (slot == -1) {
        return 0;
    }

    bit = field * 2;
    shift = bit % 32;

    return ((3 << shift) & save_map->states[slot].fields[bit / 32]) >> shift;
}

void MapState_SetField(s32 map_id, u16 field, u8 value) {
    u32 slot = MapState_FindSlot(map_id);

    if (slot != -1) {
        s32 bit = field * 2;

        save_map->states[slot].fields[bit / 32] |= (value & 3) << (bit % 32);
    }
}

s32 Bestiary_WasKilled(s16 creature_id) {
    if (0 > creature_id || creature_id > 0x80) {
        return 0;
    }

    return save_bestiary[creature_id].killed;
}

void Bestiary_MarkKilled(s16 creature_id) {
    if (0 > creature_id || creature_id > 0x80) {
        return;
    }

    save_bestiary[creature_id].killed = 1;
}

s32 Bestiary_WasFought(s16 creature_id) {
    if (0 > creature_id || creature_id > 0x80) {
        return 0;
    }

    return save_bestiary[creature_id].fought;
}

void Bestiary_MarkFought(s16 creature_id) {
    if (0 > creature_id || creature_id > 0x80) {
        return;
    }

    save_bestiary[creature_id].fought = 1;
}

u16 MapState_GetBestKills(s32 map_id) {
    u32 slot = MapState_FindSlot(map_id);

    if (slot == -1) {
        return 0;
    }

    return save_map->area_best_kills[map_id / 10 - 1];
}

u16 MapState_GetKills(s32 map_id) {
    if (MapState_FindSlot(map_id) == -1) {
        return 0;
    }

    return save_map->area_kills[map_id / 10 - 1];
}

void MapState_AddKill(s32 map_id) {
    u32 slot = MapState_FindSlot(map_id);

    if (slot != -1) {
        s32 area = map_id / 10 - 1;

        save_map->area_kills[area]++;
        if (save_map->area_best_kills[area] < save_map->area_kills[area]) {
            save_map->area_best_kills[area] = save_map->area_kills[area];
        }
    }
}

u32 MapState_GetCounter(s32 map_id, s16 spawn_id) {
    s32 slot = MapState_FindSlot(map_id);

    if (slot == -1) {
        return 0;
    }

    return (save_map->states[slot].kills[spawn_id / 8] >> (spawn_id % 8 * 4)) & 0xF;
}

static inline u32 MapState_GetCounterInline(s32 map_id, s16 spawn_id) {
    u32 slot = MapState_FindSlot(map_id);

    if (slot == -1) {
        return 0;
    }

    return (save_map->states[slot].kills[spawn_id / 8] >> (spawn_id % 8 * 4)) & 0xF;
}

void MapState_IncCounter(s32 map_id, s16 spawn_id) {
    u32 slot = MapState_FindSlot(map_id);
    u32 count = MapState_GetCounterInline(map_id, spawn_id) + 1;

    if (slot != -1) {
        if (count > 16) {
            count = 16;
        }

        save_map->states[slot].kills[spawn_id / 8] &= ~(0xF << (spawn_id % 8 * 4));
        save_map->states[slot].kills[spawn_id / 8] |= count << (spawn_id % 8 * 4);
    }
}

s32 MapState_IsVisited(s32 map_id) {
    s32 slot = MapState_FindSlot(map_id);

    if (slot == -1) {
        return 0;
    }

    return save_map->states[slot].visited.f.visited;
}

void MapState_SetVisited(s32 map_id) {
    u32 slot = MapState_FindSlot(map_id);

    if (slot != -1) {
        save_map->states[slot].visited.f.visited = 1;
    }
}

s32 MapState_GetWord(s32 map_id, s16 word) {
    s32 slot = MapState_FindSlot(map_id);

    if (slot == -1) {
        return 0;
    }

    return save_map->states[slot].flags[word];
}

void MapState_SetWord(s32 map_id, s16 word, u32 value) {
    u32 slot = MapState_FindSlot(map_id);

    if (slot != -1) {
        save_map->states[slot].flags[word] = value;
    }
}

s32 MapState_CountItem(s16 item_id) {
    MapState *states;
    s32 j;
    s32 i;
    s32 count;

    count = 0;
    states = save_data->map.states;
    for (j = 0; j < 42; j++) {
        for (i = 0; i < 16; i++) {
            if (item_id == states[j].items.ids[i]) {
                count++;
            }
        }
    }

    return count;
}

s32 Inventory_GetDeposit(s16 item_id) {
    return save_data->stock[item_id].deposit;
}

s32 Inventory_GetStock(s16 item_id) {
    if (save_data->stock[item_id].state) {
        return save_data->stock[item_id].stock;
    }

    return 0;
}

SaveData *save_data = &save_image;
SaveMapData *save_map = &save_image.map;
BestiaryEntry *save_bestiary = save_image.bestiary;

#pragma explicit_zero_data on

s32 map_state_unused_a = 0;
s32 map_state_unused_b[] = { 0, 0 };
s32 map_state_unused_c[] = { 0, 0 };
s32 map_state_unused_d[] = { 0, 0 };
s32 map_state_unused_e[] = { 0, 0 };
s32 map_state_unused_f[] = { 0, 0 };
s32 map_state_unused_g[] = { 0, 0 };

#pragma explicit_zero_data reset
