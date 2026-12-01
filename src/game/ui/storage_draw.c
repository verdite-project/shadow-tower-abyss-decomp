#include "m2c.h"
#include "game/data.h"
#include "game/player.h"
#include "game/ui.h"
#include "game/math.h"
#include "common.h"

typedef struct {
    s32 state;
    s32 input;
    s8 b8;
    s8 b9;
    u8 pad[4];
    u8 bE;
} S;

/* .bss, from the top down (CodeWarrior writes it in reverse) */
s32 D_004A4350[0x4];

extern Rec20a storage_draw_data_001F32F0;

void Storage_DrawStatus(u8 *unused, f32 f);
void Storage_Update(S *arg0);
void StorageProc_Pos(s32 arg0, void *arg1, void *arg2);
void Text_Draw(s32, s32, u32, f32, f32, f32);
void *Msg_GetText(int);
void *PlayerData_Get(void);
void Menu_DrawStatRing(f32, s8 *, s8 *, s8 *, s8 *);
void Menu_DrawRingD(f32, s8 *);
void Menu_DrawRingE(f32, s8 *);
void Menu_DrawFrame(f32, s32, s32, s32);
s32 UiAnim_SetTarget(f32, s32, s32);
void Snd_PlaySe(s32, s32);

void Storage_Draw(u8 *arg0) {
    ColorWord c;

    Menu_SetFlags(0xC);
    if (!(storage_draw_sdata_00201D90 <= -2.49f)) {
        Storage_DrawStatus(arg0, storage_draw_sdata_00201D90);
    }
    if (arg0[8] == 0x1F) {
        storage_draw_sdata_00201D90 = Approachf(storage_draw_sdata_00201D90, -0.02f, 3.5f);
        c.w = 0x80FFFFFF;
        if (D_004A4350[0] >= 0) {
            Text_Draw((s32)Msg_GetText(D_004A4350[0] + 0x8C), 2, *(u32 *)&c, 622.0f, 17.0f, 1.0f);
        }
    } else {
        storage_draw_sdata_00201D90 = Approachf(storage_draw_sdata_00201D90, -2.99f, 3.5f);
    }
}

void Storage_DrawStatus(u8 *unused, f32 f) {
    s8 *p;
    s8 *q;
    s8 *a;
    s8 *b;

    PlayerData_Get();
    a = (s8 *)Player_GetBodyState();
    b = PlayerData_Get();
    if (Player_Exists()) {
        p = a + 0x460;
        q = a + 0x470;
    } else {
        return;
    }
    Menu_DrawStatRing(f, p, q, 0, 0);
    Menu_DrawRingD(f, b);
    Menu_SetOffset(0, 0);
    Menu_DrawRingE(f, a);
    UiAnim_UpdateAll();
    Menu_DrawFrame(f, 1, 4, D_004A4350[0]);
}

void Storage_Open(Word1 *p) {
    Rec20a q;
    Rec1ca a;

    switch (p->x0) {
    case 0x19:
        D_004A4350[0] = 0;
        q = storage_draw_data_001F32F0;
        a.p = storage_draw_data_001F32A0;
        a.n = 4;
        a.fn = Storage_GetEntry;
        a.f = -3.0f;
        a.cb = StorageProc_Pos;
        a.a = 0;
        a.b = 0;
        UiAnim_SetColor(0, &q, &a);
        UiAnim_SetVisible(0, 1, 1);
        UiAnim_SetTarget(D_004A4350[0], 0, 1);
        break;
    case 0x16:
        Storage_Update(p);
        break;
    }
}

static inline s32 UiAnim_SetTargetTo(s32 i, s32 k, f32 v) {
    return UiAnim_SetTarget(v, i, k);
}

void Storage_Update(S *arg0) {
    s32 temp_v1;
    s32 var_s0;

    temp_v1 = arg0->input;
    var_s0 = D_004A4350[0];
    if (temp_v1 & 0x10) {
        var_s0 -= 1;
        if (var_s0 < 0) {
            var_s0 = 3;
        }
    } else if (temp_v1 & 0x40) {
        var_s0 += 1;
        if (var_s0 > 3) {
            var_s0 = 0;
        }
    } else if (temp_v1 & 0x2000) {
        shop_draw_bss_004A3320[0] = var_s0 + 1;
        arg0->b9 = shop_draw_bss_004A3320[0];
        arg0->b8 = 0x22;
        MenuStack_Push(0x1F);
        UiAnim_SetVisible(0, 0, 0);
        arg0->input = 0;
        arg0->state = 0x1A;
        Snd_PlaySe(0x69, arg0->bE);
    } else if (temp_v1 & 0x4000) {
        D_004A4350[0] = 0;
        UiAnim_SetVisible(0, 0, 0);
        arg0->b8 = 0x12;
        arg0->input = 0;
        arg0->state = 0x1A;
        Shop_ResetPrices();
        Shop_RecalcPrices();
        Snd_PlaySe(0x65, arg0->bE);
    }
    if (UiAnim_SetTargetTo(0, 0, D_004A4350[0]) != 0) {
        if (D_004A4350[0] != var_s0) {
            Snd_PlaySe(0x66, arg0->bE);
        }
        D_004A4350[0] = var_s0;
    }
    arg0->input = 0;
}

void StorageProc_Pos(s32 arg0, void *arg1, void *arg2) {
    void *sp4C;

    UiAnim_Get(0, &sp4C);
    M2C_FIELD(arg1, f32 *, 0x14) = (f32)(M2C_FIELD(arg2, f32 *, 8) - (f32)arg0);
}

const u8 D_001FD830[0x10] = "BUY ITEM\000\000\000\000\000\000\000\000";
const u8 D_001FD840[0x10] = "SELL ITEM\000\000\000\000\000\000\000";
const u8 D_001FD850[0x10] = "PUT ITEM\000\000\000\000\000\000\000\000";
const u8 D_001FD860[0xa] = "DRAW ITEM\000";
s32 D_001F3280[0x8] = { (s32)D_001FD830, (s32)D_001FD840, (s32)D_001FD850, (s32)D_001FD860 };

s32 Storage_GetEntry(s32 i) {
    if (i < 0 || i > 4) {
        return 0;
    }
    return D_001F3280[i];
}

s32 storage_draw_data_001F32A0[0x4] = { 0, 1, 2, 3 };

s32 storage_draw_data_001F32B0[0x10] = { -0x3fc00000, 0xfa6, -0x40000000, 0xfa5, -0x40800000, 0xfa4,
    0, 0xfa3, 0x3f800000, 0xfa2, 0x40000000, 0xfa1, 0x40400000, 0xfa0, 0, 0 };

f32 storage_draw_sdata_00201D90 = -2.99f;
