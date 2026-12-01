#include "game/save.h"
#include "game/data.h"
#include "sdk/libvu0.h"
#include "game/item.h"

s16 D_001F37B0[0x30] = { 0xa, 0xb, 0xc, 0xd, 0x16, 0x21, 0x28, 0x29, 0x2a, 0x2b, 0x32, 0x33, 0x34,
    0x35, 0x3c, 0x3d, 0x3e, 0x3f, 0x40, 0x46, 0x47, 0x50, 0x51, 0x52, 0x53, 0x5a, 0x5b, 0x5c, 0x64,
    0x65, 0x6e, 0x6f, 0x70, 0x78, 0x79, 0x7a, 0x7b, 0x82, 0x83, 0x84, 0x8c, 0x96, 0, 0, 0, 0, 0,
    0 };

static inline u32 MapState_FindSlot(s32 id) {
    u32 i;

    for (i = 0; i < 42; i++) {
        if (id == D_001F37B0[i]) {
            return i;
        }
    }
    return -1;
}

void Inventory_AddItem(s16 id, u8 n) {
    ItemDefinition *base;
    StockEntry *slot;
    MapState *g;
    s32 j;
    s32 k;
    s32 cnt;

    base = Item_GetTable();
    if (0 > id || id >= 0x400) {
        slot = NULL;
    } else {
        slot = &save_data_00201DC0->stock[id];
    }
    if (n == 0 || slot == NULL) {
        return;
    }
    if (base[id].category != 0) {
        if (Inventory_GetFlag(id) != 0) {
            return;
        }
        if ((save_data_00201DC0->stock[id].state ? save_data_00201DC0->stock[id].stock : 0) != 0) {
            return;
        }
        if (save_data_00201DC0->stock[id].deposit != 0) {
            return;
        }
        cnt = 0;
        g = save_data_00201DC0->map.states;
        for (j = 0; j < 0x2A; j++, g++) {
            for (k = 0; k < 0x10; k++) {
                if (id == g->items.ids[k]) {
                    cnt++;
                }
            }
        }
        if (cnt != 0) {
            return;
        }
    }
    switch (base[id].category) {
    case 0:
        slot->stock += n;
        if (slot->stock > 99) {
            slot->stock = 99;
        }
        slot->state = 3;
        break;
    case 1:
        slot->durability = base[id].max_durability;
        slot->wear = 0;
        slot->stock = 1;
        slot->rounds = 0;
        slot->deposit = 0;
        slot->state = 3;
        break;
    case 2:
        slot->durability = base[id].max_durability;
        slot->wear = 0;
        slot->stock = 1;
        slot->rounds = 0;
        slot->deposit = 0;
        slot->state = 3;
        if (ItemType_GetRangedKind(base[id].type) == 1) {
            slot->rounds = base[id].magazine_size;
        }
        break;
    }
}

StockEntry *Inventory_GetSlot(s16 i) {
    if (0 > i || i >= 0x400) {
        return NULL;
    }
    return &save_data_00201DC0->stock[i];
}

void MapState_OffsetObjects(s32 k) {
    s32 i;
    s32 j;

    i = MapState_FindSlot(k);
    if (i != -1) {
        for (j = 0; j < 16; j++) {
            save_map_00201DC4->states[i].items.ids[j] = -1;
            sceVu0CopyVector(&save_map_00201DC4->states[i].items.pos[j], &zero_vec_003139A0);
        }
    }
}

s16 MapState_GetObjectPos(s32 id, u32 k, Vec *a, Vec *b) {
    u32 i = MapState_FindSlot(id);

    if (i == -1) {
        return 0;
    }
    if (a) {
        a->x = save_map_00201DC4->states[i].items.pos[k].x;
        a->y = save_map_00201DC4->states[i].items.pos[k].y;
        a->z = save_map_00201DC4->states[i].items.pos[k].z;
        a->w = 1.0f;
    }
    if (b) {
        b->y = save_map_00201DC4->states[i].items.pos[k].w;
        b->w = 0.0f;
        b->z = 0.0f;
        b->x = 0.0f;
    }
    return save_map_00201DC4->states[i].items.ids[k];
}

void MapState_SetObjectPos(s32 id, s32 k, s16 h, Vec *a, Vec *b) {
    u32 i = MapState_FindSlot(id);

    if (i == -1) {
        return;
    }
    save_map_00201DC4->states[i].items.ids[k] = h;
    if (h != -1) {
        save_map_00201DC4->states[i].items.pos[k].x = a->x;
        save_map_00201DC4->states[i].items.pos[k].y = a->y;
        save_map_00201DC4->states[i].items.pos[k].z = a->z;
        save_map_00201DC4->states[i].items.pos[k].w = b->y;
    } else {
        save_map_00201DC4->states[i].items.pos[k].w = 0.0f;
        save_map_00201DC4->states[i].items.pos[k].z = 0.0f;
        save_map_00201DC4->states[i].items.pos[k].y = 0.0f;
        save_map_00201DC4->states[i].items.pos[k].x = 0.0f;
    }
}

s32 Save_TestItemBit(s16 i) {
    return (save_data_00201DC0->item_bits[i / 32] & (1 << (i % 32))) != 0;
}

void Save_SetItemBit(s32 id) {
    s16 i = id;

    save_data_00201DC0->item_bits[i / 32] |= 1 << (i % 32);
}

s32 MapState_TestBit(s32 k, s16 b) {
    s32 i = MapState_FindSlot(k);

    if (i == -1) {
        return 0;
    }
    return (save_map_00201DC4->states[i].bits[b / 32] & (1 << (b % 32))) != 0;
}

void MapState_SetBit(s32 id, s16 k) {
    u32 idx = MapState_FindSlot(id);

    if (idx != -1) {
        save_map_00201DC4->states[idx].bits[k / 32] |= 1 << (k % 32);
    }
}

s32 MapState_GetField(u32 id, u16 k) {
    u32 i = MapState_FindSlot(id);
    s32 sh;
    s32 n;

    if (i == -1) {
        return 0;
    }
    n = k * 2;
    sh = n % 32;
    return ((3 << sh) & save_map_00201DC4->states[i].fields[n / 32]) >> sh;
}

void MapState_SetField(s32 id, u16 k, u8 v) {
    u32 i = MapState_FindSlot(id);

    if (i != -1) {
        s32 b = k * 2;

        save_map_00201DC4->states[i].fields[b / 32] |= (v & 3) << (b % 32);
    }
}

s32 Bestiary_IsSeen(s16 i) {
    if (0 > i || i > 0x80) {
        return 0;
    }
    return save_bestiary_00201DC8[i].seen;
}

void Bestiary_SetSeen(s16 i) {
    if (0 > i || i > 0x80) {
        return;
    }
    save_bestiary_00201DC8[i].seen = 1;
}

s32 Bestiary_IsKilled(s16 i) {
    if (0 > i || i > 0x80) {
        return 0;
    }
    return save_bestiary_00201DC8[i].killed;
}

void Bestiary_SetKilled(s16 i) {
    if (0 > i || i > 0x80) {
        return;
    }
    save_bestiary_00201DC8[i].killed = 1;
}

u16 MapState_GetKillCount(s32 id) {
    u32 i = MapState_FindSlot(id);

    if (i == -1) {
        return 0;
    }
    return save_map_00201DC4->area_best_kills[id / 10 - 1];
}

u16 MapState_GetBestKillRate(s32 a) {
    if (MapState_FindSlot(a) == -1) {
        return 0;
    }
    return save_map_00201DC4->area_kills[a / 10 - 1];
}

void MapState_IncVisits(s32 id) {
    u32 i = MapState_FindSlot(id);

    if (i != -1) {
        s32 k = id / 10 - 1;

        save_map_00201DC4->area_kills[k]++;
        if (save_map_00201DC4->area_best_kills[k] < save_map_00201DC4->area_kills[k]) {
            save_map_00201DC4->area_best_kills[k] = save_map_00201DC4->area_kills[k];
        }
    }
}

u32 MapState_GetCounter(s32 arg0, s16 arg1) {
    s32 i = MapState_FindSlot(arg0);

    if (i == -1) {
        return 0;
    }
    return (save_map_00201DC4->states[i].kills[arg1 / 8] >> (arg1 % 8 * 4)) & 0xF;
}

static inline u32 get(s32 id, s16 k) {
    u32 i = MapState_FindSlot(id);

    if (i == -1) {
        return 0;
    }
    return (save_map_00201DC4->states[i].kills[k / 8] >> (k % 8 * 4)) & 0xF;
}

void MapState_IncCounter(s32 id, s16 k) {
    u32 idx = MapState_FindSlot(id);
    u32 v = get(id, k) + 1;

    if (idx != -1) {
        if (v > 16) {
            v = 16;
        }
        save_map_00201DC4->states[idx].kills[k / 8] &= ~(0xF << (k % 8 * 4));
        save_map_00201DC4->states[idx].kills[k / 8] |= v << (k % 8 * 4);
    }
}

s32 MapState_IsVisited(s32 k) {
    s32 i = MapState_FindSlot(k);

    if (i == -1) {
        return 0;
    }
    return save_map_00201DC4->states[i].visited.f.b0;
}

void MapState_SetVisited(s32 id) {
    u32 i = MapState_FindSlot(id);

    if (i != -1) {
        save_map_00201DC4->states[i].visited.f.b0 = 1;
    }
}

s32 MapState_GetWord(s32 arg0, s16 arg1) {
    s32 i = MapState_FindSlot(arg0);

    if (i == -1) {
        return 0;
    }
    return save_map_00201DC4->states[i].flags[arg1];
}

void MapState_SetWord(s32 id, s16 k, u32 v) {
    u32 i = MapState_FindSlot(id);

    if (i != -1) {
        save_map_00201DC4->states[i].flags[k] = v;
    }
}

s32 Inventory_FindItem(s16 arg0) {
    MapState *g;
    s32 j;
    s32 i;
    s32 n;

    n = 0;
    g = save_data_00201DC0->map.states;
    for (j = 0; j < 0x2A; j++) {
        for (i = 0; i < 0x10; i++) {
            if (arg0 == g[j].items.ids[i]) {
                n++;
            }
        }
    }
    return n;
}

s32 Inventory_GetSlotFlag(s16 i) {
    return save_data_00201DC0->stock[i].deposit;
}

s32 Inventory_GetSlotCount(s16 i) {
    if (save_data_00201DC0->stock[i].state) {
        return save_data_00201DC0->stock[i].stock;
    }
    return 0;
}

SaveData *save_data_00201DC0 = &save_image_004A4980;
