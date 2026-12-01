#include "m2c.h"
#include "game/data.h"
#include "game/save.h"
#include "game/core.h"
#include "sdk/string.h"
#include "game/player.h"

typedef struct {
    u8 x0[0x20];
    u8 x20[0x30];
    u8 x50[0x10];
} Big_Save_ParseOptions;

typedef struct {
    SaveChunk r0;
    u8 x20[0x10];
    SaveChunk r1;
    u8 pad[0x80];
    SaveChunk r2;
} Big_Save_WriteOptions;

extern Big_Save_ParseOptions *save_parse_sdata_00201E00;

void Save_ParseOptions(s32 p_in) {
    SaveChunk *p = (SaveChunk *)p_in;
    s32 *d;
    u8 *s;
    const s8 *c1 = &save_parse_rodata_001FD988[1];
    const s8 *c2 = &save_parse_rodata_001FD988[2];
    const s8 *c3 = &save_parse_rodata_001FD988[3];

    while (1) {
        d = (s32 *)&p->copy_size;
        s = (u8 *)(d + 4);
        s += (p->unk_1C + 15) & ~15;
        if (p->tag == (save_parse_rodata_001FD988[0] | (*c1 << 8) | (*c2 << 16) | (*c3 << 24))) {
            return;
        }
        switch (p->tag) {
        case 0x6154504F:
            memcpy(save_parse_sdata_00201E00->x20, s, *d);
            break;
        case 0x61535953:
            memcpy(save_parse_sdata_00201E00->x50, s, *d);
            break;
        }
        p = (SaveChunk *)((u8 *)p + p->size);
    }
}

#define FCC(s) ((s)[0] | ((s)[1] << 8) | ((s)[2] << 16) | ((s)[3] << 24))

static inline void init_Save_WriteOptions(SaveChunk *p, const s8 *s, u32 x4, u32 x10, u32 x14) {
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

void Save_WriteOptions(void) {
    Big_Save_WriteOptions *b = save_parse_sdata_00201E00;

    init_Save_WriteOptions(&b->r0, save_parse_rodata_001FD990, 0x30, 0x20, 0x10);
    b = save_parse_sdata_00201E00;
    init_Save_WriteOptions(&b->r1, save_parse_rodata_001FD998, 0xA0, 0x90, 0x80);
    b = save_parse_sdata_00201E00;
    init_Save_WriteOptions(&b->r2, save_parse_rodata_001FD988, 0x20, 0x10, 0);
}

void Save_ApplyLoaded(void) {
    Vec a;
    Vec b;

    a.x = save_data_00201DC0->player.pos[0];
    a.y = save_data_00201DC0->player.pos[1];
    a.z = save_data_00201DC0->player.pos[2];
    a.w = 0.0f;
    b.x = 0.00024414062f * save_data_00201DC0->player.rot[0];
    b.y = 0.00024414062f * save_data_00201DC0->player.rot[1];
    b.w = 0.0f;
    b.z = 0.0f;
    if (save_data_00201DC0->player.unk_E != 1) {
        Player_SetStartPos(&a, &b);
    }
    PlayerData_Load(&save_data_00201DC0->player);
    PlayTime_Load(&save_data_00201DC0->player.unk_98);
    PlayTime_Tick();
}

#define FCC(s) ((s)[0] | ((s)[1] << 8) | ((s)[2] << 16) | ((s)[3] << 24))

void Save_ParseOptionsB(s32 p_in) {
    SaveChunk *p = (SaveChunk *)p_in;
    s32 *d;
    u8 *s;
    const s8 *c1 = &save_parse_rodata_001FD988[1];
    const s8 *c2 = &save_parse_rodata_001FD988[2];
    const s8 *c3 = &save_parse_rodata_001FD988[3];

    while (1) {
        d = (s32 *)&p->copy_size;
        s = (u8 *)(d + 4);
        s += (p->unk_1C + 15) & ~15;
        if (p->tag == (save_parse_rodata_001FD988[0] | (*c1 << 8) | (*c2 << 16) | (*c3 << 24))) {
            return;
        }
        switch (p->tag) {
        case 0x61534350:
            memcpy(&save_data_00201DC0->player, s, *d);
            break;
        case 0x6150414D:
            memcpy(&save_data_00201DC0->map, s, *d);
            break;
        case 0x61454E45:
            memcpy(save_data_00201DC0->bestiary, s, *d);
            break;
        case 0x614D5449:
            memcpy(save_data_00201DC0->item_bits, s, *d);
            break;
        case 0x61484353:
            memcpy(save_data_00201DC0->stock, s, *d);
            break;
        }
        p = (SaveChunk *)((u8 *)p + p->size);
    }
}

#define FCC(s) ((s)[0] | ((s)[1] << 8) | ((s)[2] << 16) | ((s)[3] << 24))

static inline void init_Save_ParseGame(SaveChunk *p, const s8 *s, u32 x4, u32 x10, u32 x14) {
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

void Save_ParseGame(void) {
    PlayerData *s;
    SaveData *b;

    s = PlayerData_Get();
    PlayTime_CopyClock(&s->unk_98);
    s->unk_8 = s->unk_9B;
    s->unk_A = s->unk_9A;
    s->unk_B = s->unk_99;
    memcpy(&save_data_00201DC0->player, s, sizeof(PlayerData));
    b = save_data_00201DC0;
    init_Save_ParseGame(&b->player_chunk, save_parse_rodata_001FD9A0, 0x10C0, 0x10B0, 0x10A0);
    b = save_data_00201DC0;
    init_Save_ParseGame(&b->map_chunk, save_parse_rodata_001FD9A8, 0x49E0, 0x49D0, 0x49C0);
    b = save_data_00201DC0;
    init_Save_ParseGame(&b->enemy_chunk, save_parse_rodata_001FD9B0, 0xA0, 0x90, 0x80);
    b = save_data_00201DC0;
    init_Save_ParseGame(&b->item_chunk, save_parse_rodata_001FD9B8, 0xA0, 0x90, 0x80);
    b = save_data_00201DC0;
    init_Save_ParseGame(&b->stock_chunk, save_parse_rodata_001FD9C0, 0x2020, 0x2010, 0x2000);
    b = save_data_00201DC0;
    init_Save_ParseGame(&b->end_chunk, save_parse_rodata_001FD988, 0x20, 0x10, 0);
}

SaveData *Save_GetData(void) {
    return save_data_00201DC0;
}

/* .rodata */
const s8 save_parse_rodata_001FD988[8] = "END_";
const s8 save_parse_rodata_001FD990[8] = "OPTa";
const s8 save_parse_rodata_001FD998[0x8] = "SYSa";
