#include "game/data.h"
#include "game/player.h"
#include "game/save.h"
#include "sdk/string.h"

typedef struct {
    SaveChunk r0;
    u8 x20[0x10];
    SaveChunk r1;
    u8 pad[0x80];
    SaveChunk r2;
} Big_Save_BuildOptions;

s32 Save_GetByte2E(void) {
    return save_data_00201DC0->player.unk_E;
}

u8 Save_GetByte2F(void) {
    return save_data_00201DC0->player.unk_F;
}

static inline StockEntry *slot(s16 id) {
    StockEntry *s;

    if (0 > id || id >= 0x400) {
        s = NULL;
    } else {
        s = &save_data_00201DC0->stock[id];
    }
    return s;
}

void Save_InitNewGame(void) {
    PlayerData *sv;
    s32 i;

    sv = PlayerData_Get();
    for (i = 0; i < 0x2A; i++) {
        memset(save_map_00201DC4->states[i].flags, 0, sizeof(save_map_00201DC4->states[i].flags));
        memset(save_map_00201DC4->states[i].kills, 0, sizeof(save_map_00201DC4->states[i].kills));
        memset(save_map_00201DC4->states[i].bits, 0, sizeof(save_map_00201DC4->states[i].bits));
        memset(&save_map_00201DC4->states[i].items, 0, sizeof(save_map_00201DC4->states[i].items));
        memset(save_map_00201DC4->states[i].fields, 0, sizeof(save_map_00201DC4->states[i].fields));
    }
    memset(save_map_00201DC4->area_kills, 0, sizeof(save_map_00201DC4->area_kills));
    save_data_00201DC0->player.unk_E = 1;
    save_data_00201DC0->player.unk_F = 10;
    for (i = 0x1F; i <= 0x31; i++) {
        memset(&sv->inventory[i], 0, 4);
        memset(slot(i), 0, sizeof(StockEntry));
    }
    for (i = 3; i <= 0xB; i++) {
        if ((u32)(i - 4) > 1) {
            Inventory_AddItem(i, 10);
        }
    }
    Inventory_AddItem(0x14, 5);
    Inventory_AddItem(0x15, 0x14);
    Inventory_AddItem(0x16, 5);
    Inventory_AddItem(0x17, 0x1E);
    for (i = 0x3D; i <= 0x45; i++) {
        if (i == 0x42 || i == 0x43) {
            Inventory_AddItem(i, 0x28);
        } else {
            Inventory_AddItem(i, 5);
        }
    }
    Inventory_AddItem(0x6A, 1);
    Inventory_AddItem(0x7B, 1);
    Inventory_AddItem(0xE0, 1);
    Inventory_AddItem(0xED, 1);
    Inventory_AddItem(0xF5, 1);
    Inventory_AddItem(0x133, 1);
    Inventory_AddItem(0x148, 1);
    Inventory_AddItem(0x151, 1);
    Inventory_AddItem(0x1A1, 1);
    Inventory_AddItem(0x1FA, 1);
    Inventory_AddItem(0x25B, 1);
    Inventory_AddItem(0x25D, 1);
    Inventory_AddItem(0x2D6, 1);
    Inventory_AddItem(0x2DF, 1);
    Inventory_AddItem(0x2FF, 1);
    Inventory_AddItem(0x300, 1);
    Inventory_AddItem(0x323, 1);
    Inventory_AddItem(0x32F, 1);
    Inventory_AddItem(0x331, 1);
    Inventory_AddItem(0x33F, 1);
    Inventory_AddItem(0x347, 1);
    Inventory_AddItem(0x355, 1);
    Inventory_AddItem(0x369, 1);
    Inventory_AddItem(0x392, 1);
    Inventory_AddItem(0x397, 1);
    Inventory_AddItem(0x39C, 1);
    Inventory_AddItem(0x3A9, 1);
    Inventory_AddItem(0x3C6, 1);
    Inventory_AddItem(0x3CC, 1);
    sv->unk_E = 1;
    sv->unk_F = 10;
}

#define FCC(s) ((s)[0] | ((s)[1] << 8) | ((s)[2] << 16) | ((s)[3] << 24))

static inline void init_Save_BuildGame(SaveChunk *p, const s8 *s, u32 x4, u32 x10, u32 x14) {
    p->tag = FCC(s);
    p->size = x4;
    p->unk_8 = 0x43;
    p->unk_8_8 = 0;
    p->unk_C = 1;
    p->unk_E = 0;
    p->copy_size = x10;
    p->data_size = x14;
    p->unk_18 = 0;
    p->unk_1C = 0;
}

void Save_BuildGame(SaveData *b) {
    s32 i;
    s32 j;

    memset(b, 0, sizeof(SaveData));
    for (i = 0; i < 0x2A; i++) {
        for (j = 0; j < 16; j++) {
            b->map.states[i].items.ids[j] = -1;
        }
    }
    b->player.unk_F = 0xFF;
    Inventory_AddItem(0x3, 1);
    Inventory_AddItem(0x4, 7);
    Inventory_AddItem(0x5, 5);
    Inventory_AddItem(0x6, 5);
    Inventory_AddItem(0x14, 2);
    Inventory_AddItem(0x3F, 2);
    Inventory_AddItem(0x40, 3);
    Inventory_AddItem(0x41, 3);
    Inventory_AddItem(0x65, 1);
    Inventory_AddItem(0x6B, 1);
    Inventory_AddItem(0x6E, 1);
    Inventory_AddItem(0x71, 1);
    Inventory_AddItem(0x82, 1);
    Inventory_AddItem(0x90, 1);
    Inventory_AddItem(0xC8, 1);
    Inventory_AddItem(0xD2, 1);
    Inventory_AddItem(0xEB, 1);
    Inventory_AddItem(0xEE, 1);
    Inventory_AddItem(0xF0, 1);
    Inventory_AddItem(0x107, 1);
    Inventory_AddItem(0x12C, 1);
    Inventory_AddItem(0x130, 1);
    Inventory_AddItem(0x136, 1);
    Inventory_AddItem(0x13F, 1);
    Inventory_AddItem(0x155, 1);
    Inventory_AddItem(0x158, 1);
    Inventory_AddItem(0x190, 1);
    Inventory_AddItem(0x1A2, 1);
    Inventory_AddItem(0x1B9, 1);
    Inventory_AddItem(0x320, 1);
    Inventory_AddItem(0x324, 1);
    Inventory_AddItem(0x325, 1);
    Inventory_AddItem(0x328, 1);
    Inventory_AddItem(0x33A, 1);
    Inventory_AddItem(0x35F, 1);
    Inventory_AddItem(0x3DA, 1);
    Inventory_AddItem(0x3E0, 1);
    Inventory_AddItem(0x3E2, 1);
    Inventory_AddItem(0x3E5, 1);
    Inventory_AddItem(0x38E, 1);
    Inventory_AddItem(0x36C, 1);
    Inventory_AddItem(0x36F, 1);
    Inventory_AddItem(0x375, 1);
    Inventory_AddItem(0x380, 1);
    Inventory_AddItem(0x3B7, 1);
    Inventory_AddItem(0x3C7, 1);
    Inventory_AddItem(0x3C9, 1);
    init_Save_BuildGame(&b->player_chunk, save_parse_rodata_001FD9A0, 0x10C0, 0x10B0, 0x10A0);
    init_Save_BuildGame(&b->map_chunk, save_parse_rodata_001FD9A8, 0x49E0, 0x49D0, 0x49C0);
    init_Save_BuildGame(&b->enemy_chunk, save_parse_rodata_001FD9B0, 0xA0, 0x90, 0x80);
    init_Save_BuildGame(&b->item_chunk, save_parse_rodata_001FD9B8, 0xA0, 0x90, 0x80);
    init_Save_BuildGame(&b->stock_chunk, save_parse_rodata_001FD9C0, 0x2020, 0x2010, 0x2000);
    init_Save_BuildGame(&b->end_chunk, save_parse_rodata_001FD988, 0x20, 0x10, 0);
}

#define FCC(s) ((s)[0] | ((s)[1] << 8) | ((s)[2] << 16) | ((s)[3] << 24))

static inline void init_Save_BuildOptions(SaveChunk *p, const s8 *s, u32 x4, u32 x10, u32 x14) {
    p->tag = FCC(s);
    p->size = x4;
    p->unk_8 = 0x43;
    p->unk_8_8 = 0;
    p->unk_C = 1;
    p->unk_E = 0;
    p->copy_size = x10;
    p->data_size = x14;
    p->unk_18 = 0;
    p->unk_1C = 0;
}

void Save_BuildOptions(s8 *b_in) {
    Big_Save_BuildOptions *b = (Big_Save_BuildOptions *)b_in;

    memset(b, 0, 0xF0);
    b->x20[0] = 0x20;
    b->x20[1] = 1;
    b->x20[2] = 0;
    b->x20[3] = 1;
    b->x20[4] = 0x40;
    b->x20[5] = 0x40;
    b->x20[6] = 0x40;
    b->x20[7] = 0;
    b->x20[8] = 1;
    b->x20[9] = 1;
    init_Save_BuildOptions(&b->r0, save_parse_rodata_001FD990, 0x30, 0x20, 0x10);
    init_Save_BuildOptions(&b->r1, save_parse_rodata_001FD998, 0xA0, 0x90, 0x80);
    init_Save_BuildOptions(&b->r2, save_parse_rodata_001FD988, 0x20, 0x10, 0);
}

const s8 save_parse_rodata_001FD9A0[0x8] = "PCSa";
const s8 save_parse_rodata_001FD9A8[0x8] = "MAPa";
const s8 save_parse_rodata_001FD9B0[0x8] = "ENEa";
const s8 save_parse_rodata_001FD9B8[0x8] = "ITMa";
const s8 save_parse_rodata_001FD9C0[0x10] = "SCHa";
