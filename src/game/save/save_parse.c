#include "m2c.h"
#include "game/data.h"
#include "game/save.h"
#include "game/core.h"
#include "sdk/string.h"
#include "game/player.h"

typedef struct {
    u32 tag;
    u32 x4;
    u32 x8;
    u32 xC;
    u32 x10;
    u32 x14;
    u32 x18;
    u32 x1C;
} Word8;

typedef struct {
    u8 x0[0x20];
    u8 x20[0x30];
    u8 x50[0x10];
} Big_Save_ParseOptions;

typedef SaveRec Rec_Save_WriteOptions;

typedef struct {
    Rec_Save_WriteOptions r0;
    u8 x20[0x10];
    Rec_Save_WriteOptions r1;
    u8 pad[0x80];
    Rec_Save_WriteOptions r2;
} Big_Save_WriteOptions;

typedef struct {
    u8 x0[0x20];
    u8 x20[0x10E0 - 0x20];
    u8 x10E0[0x5AC0 - 0x10E0];
    u8 x5AC0[0x5B60 - 0x5AC0];
    u8 x5B60[0x5C00 - 0x5B60];
    u8 x5C00[0x10];
} Big_Save_ParseOptionsB;

typedef SaveRec Rec_Save_ParseGame;

typedef struct {
    Rec_Save_ParseGame r0;
    u8 x20[0x10C0 - 0x20];
    Rec_Save_ParseGame r1;
    u8 pad1[0x5AA0 - 0x10E0];
    Rec_Save_ParseGame r2;
    u8 pad2[0x5B40 - 0x5AC0];
    Rec_Save_ParseGame r3;
    u8 pad3[0x5BE0 - 0x5B60];
    Rec_Save_ParseGame r4;
    u8 pad4[0x7C00 - 0x5C00];
    Rec_Save_ParseGame r5;
} Big_Save_ParseGame;

typedef struct {
    u8 pad0[8];
    u16 x8;
    u8 xA;
    u8 xB;
    u8 pad[0x98 - 0xC];
    u8 x98;
    u8 x99;
    u8 x9A;
    u8 x9B;
} Src;

extern Big_Save_ParseOptions *save_parse_sdata_00201E00;
extern PlayerData *player_data_00201DC0;

void *PlayerData_Get(void);

void Save_ParseOptions(s32 p_in) {
    Word8 *p = (Word8 *)p_in;
    s32 *d;
    u8 *s;
    const s8 *c1 = &save_parse_rodata_001FD988[1];
    const s8 *c2 = &save_parse_rodata_001FD988[2];
    const s8 *c3 = &save_parse_rodata_001FD988[3];

    while (1) {
        d = (s32 *)((u8 *)p + 0x10);
        s = (u8 *)d + 0x10;
        s += (p->x1C + 15) & ~15;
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
        p = (Word8 *)((u8 *)p + p->x4);
    }
}

#define FCC(s) ((s)[0] | ((s)[1] << 8) | ((s)[2] << 16) | ((s)[3] << 24))

static inline void init_Save_WriteOptions(
        Rec_Save_WriteOptions *p, const s8 *s, u32 x4, u32 x10, u32 x14) {
    p->tag = FCC(s);
    p->x4 = x4;
    p->a = 0x43;
    p->b = 0;
    p->xC = 1;
    p->xE = 0;
    p->x10 = x10;
    p->x14 = x14;
    p->x18 = 0;
    p->x1C = 0;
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

    a.x = player_data_00201DC0->x30;
    a.y = player_data_00201DC0->x32;
    a.z = player_data_00201DC0->x34;
    a.w = 0.0f;
    b.x = 0.00024414062f * player_data_00201DC0->x36;
    b.y = 0.00024414062f * player_data_00201DC0->x38;
    b.w = 0.0f;
    b.z = 0.0f;
    if (player_data_00201DC0->x2E != 1) {
        Player_SetStartPos(&a, &b);
    }
    PlayerData_Load(player_data_00201DC0->x20);
    PlayTime_Load((u8 *)player_data_00201DC0 + 0xB8);
    PlayTime_Tick();
}

#define FCC(s) ((s)[0] | ((s)[1] << 8) | ((s)[2] << 16) | ((s)[3] << 24))

void Save_ParseOptionsB(s32 p_in) {
    Word8 *p = (Word8 *)p_in;
    s32 *d;
    u8 *s;
    const s8 *c1 = &save_parse_rodata_001FD988[1];
    const s8 *c2 = &save_parse_rodata_001FD988[2];
    const s8 *c3 = &save_parse_rodata_001FD988[3];

    while (1) {
        d = (s32 *)((u8 *)p + 0x10);
        s = (u8 *)d + 0x10;
        s += (p->x1C + 15) & ~15;
        if (p->tag == (save_parse_rodata_001FD988[0] | (*c1 << 8) | (*c2 << 16) | (*c3 << 24))) {
            return;
        }
        switch (p->tag) {
        case 0x61534350:
            memcpy(((Big_Save_ParseOptionsB *)player_data_00201DC0)->x20, s, *d);
            break;
        case 0x6150414D:
            memcpy(((Big_Save_ParseOptionsB *)player_data_00201DC0)->x10E0, s, *d);
            break;
        case 0x61454E45:
            memcpy(((Big_Save_ParseOptionsB *)player_data_00201DC0)->x5AC0, s, *d);
            break;
        case 0x614D5449:
            memcpy(((Big_Save_ParseOptionsB *)player_data_00201DC0)->x5B60, s, *d);
            break;
        case 0x61484353:
            memcpy(((Big_Save_ParseOptionsB *)player_data_00201DC0)->x5C00, s, *d);
            break;
        }
        p = (Word8 *)((u8 *)p + p->x4);
    }
}

#define FCC(s) ((s)[0] | ((s)[1] << 8) | ((s)[2] << 16) | ((s)[3] << 24))

static inline void init_Save_ParseGame(
        Rec_Save_ParseGame *p, const s8 *s, u32 x4, u32 x10, u32 x14) {
    p->tag = FCC(s);
    p->x4 = x4;
    p->a = 0x43;
    p->b = 0;
    p->xC = 1;
    p->xE = 0;
    p->x10 = x10;
    p->x14 = x14;
    p->x18 = 0;
    p->x1C = 0;
}

void Save_ParseGame(void) {
    Src *s;
    Big_Save_ParseGame *b;

    s = PlayerData_Get();
    PlayTime_CopyClock(&s->x98);
    s->x8 = s->x9B;
    s->xA = s->x9A;
    s->xB = s->x99;
    memcpy(player_data_00201DC0->x20, s, 0x10A0);
    b = player_data_00201DC0;
    init_Save_ParseGame(&b->r0, save_parse_rodata_001FD9A0, 0x10C0, 0x10B0, 0x10A0);
    b = player_data_00201DC0;
    init_Save_ParseGame(&b->r1, save_parse_rodata_001FD9A8, 0x49E0, 0x49D0, 0x49C0);
    b = player_data_00201DC0;
    init_Save_ParseGame(&b->r2, save_parse_rodata_001FD9B0, 0xA0, 0x90, 0x80);
    b = player_data_00201DC0;
    init_Save_ParseGame(&b->r3, save_parse_rodata_001FD9B8, 0xA0, 0x90, 0x80);
    b = player_data_00201DC0;
    init_Save_ParseGame(&b->r4, save_parse_rodata_001FD9C0, 0x2020, 0x2010, 0x2000);
    b = player_data_00201DC0;
    init_Save_ParseGame(&b->r5, save_parse_rodata_001FD988, 0x20, 0x10, 0);
}

s32 Save_GetData(void) {
    return (*(s32 *)&player_data_00201DC0);
}

/* .rodata */
const s8 save_parse_rodata_001FD988[8] = "END_";
const s8 save_parse_rodata_001FD990[8] = "OPTa";
const s8 save_parse_rodata_001FD998[0x1] = { 0x53 };
const u8 save_parse_rodata_001FD999[0x1] __attribute__((aligned(1))) = { 0x59 };
const u8 save_parse_rodata_001FD99A[0x1] __attribute__((aligned(2))) = { 0x53 };
