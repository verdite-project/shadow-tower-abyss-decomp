#include "m2c.h"
#include "common.h"
#include "game/data.h"
#include "game/save.h"
#include "game/ui.h"
#include "game/sound.h"
#include "sdk/string.h"

typedef struct {
    s32 x0;
    s32 x4;
    u8 x8;
    u8 pad9;
    u8 xA;
    u8 xB;
} Obj;

extern u8 D_004A0900[][0xF0];
extern f32 option_bss_004A105C[];

s8 *Save_GetSlotInfo(s32);
void MenuProc_Set(s32 *, s32, s32, void (*)(), s32, f32);

static inline s32 start_SaveMenu_Load(Obj *o, s32 r) {
    if (r == 1) {
        MenuProc_Set(save_menu_bss_004A1020, 0x79, 2, SaveMenu_Retry, 0, 1.0f);
        MenuProc_Run(save_menu_bss_004A1020);
        o->xA = 1;
        o->xB = 1;
        option_bss_004A1054[0] = 0;
        option_bss_004A1058[0] = 0;
        return 1;
    }
    return 0;
}

void SaveMenu_Load(s8 *o_in) {
    Obj *o = (Obj *)o_in;
    s32 s = 0;
    Rec30e buf = { 0 };
    s32 n;
    s32 r;

    n = SaveSys_GetPort();
    r = SaveSys_IsCardReady();
    SaveMenu_UpdateCardFlags(0, option_bss_004A1068);
    SaveMenu_UpdateCardFlags(1, option_bss_004A106C);
    if (start_SaveMenu_Load(o, r)) {
        return;
    }
    switch (option_bss_004A1058[0]) {
    case 0:
        if (SaveSys_StartRead(0, 0) == 0) {
            Save_BuildOptions(D_004A0900[n]);
            memset(Save_GetSlotInfo(0), 0, 8);
            option_bss_004A1058[0]++;
        }
        break;
    case 1:
        SaveSys_GetResult(&s);
        if (s == 0) {
            option_bss_004A1058[0]++;
        }
        start_SaveMenu_Load(o, s);
        break;
    case 2:
        SaveSys_GetSlotCount(&buf);
        if ((buf.arr[0] == 1) | (buf.arr[1] == 1) | (buf.arr[2] == 1) | (buf.arr[3] == 1) |
                (buf.arr[4] == 1) | (buf.arr[5] == 1) | (buf.arr[6] == 1)) {
            if (buf.xC == 1) {
                if (SaveSys_StartWrite(-1, D_004A0900[n], 0xF0) != -1) {
                    option_bss_004A1058[0]++;
                }
            } else {
                option_bss_004A1054[0] = 0;
                option_bss_004A1058[0] = 0;
                option_bss_004A105C[0] = 128.0f;
                MenuStack_Push(9);
                o->x8 = 0xB;
                o->x4 = 0;
                o->x0 = 0x1A;
                o->xA = 2;
            }
        } else {
            MenuProc_Set(save_menu_bss_004A1020, 0x78, 2, SaveMenu_CheckCard, 0, 1.0f);
            MenuProc_Run(save_menu_bss_004A1020);
            option_bss_004A1054[0] = 0;
            option_bss_004A1058[0] = 0;
        }
        break;
    case 3:
        do {
            SaveSys_Update();
            SaveSys_GetResult(&s);
        } while (s == 2);
        if (s == 0) {
            option_bss_004A1058[0]++;
        }
        start_SaveMenu_Load(o, s);
        break;
    case 4:
        SaveSys_GetSlotCount(&buf);
        if (buf.arr[7] == 1) {
            if (SaveSys_StartWrite(7, Save_GetSlotInfo(0), 0xF0) != -1) {
                option_bss_004A1058[0]++;
            } else {
                option_bss_004A1058[0] = 0;
            }
        } else {
            option_bss_004A1058[0]++;
            option_bss_004A1058[0]++;
        }
        break;
    case 5:
        do {
            SaveSys_Update();
            SaveSys_GetResult(&s);
        } while (s == 2);
        if (s == 0) {
            option_bss_004A1058[0]++;
        }
        start_SaveMenu_Load(o, s);
        break;
    case 6:
        option_bss_004A1058[0]++;
        option_bss_004A105C[0] = 128.0f;
        option_bss_004A1054[0] = 0;
        MenuStack_Push(9);
        o->x8 = 0xB;
        o->x4 = 0;
        o->x0 = 0x1A;
        o->xA = 2;
        break;
    case 7:
        if (o->x0 == 0x1E) {
            option_bss_004A1058[0] = 0;
        }
        break;
    }
}

static inline s32 start_SaveMenu_CheckCard(Obj *o, s32 r) {
    if (r == 1) {
        MenuProc_Set(save_menu_bss_004A1020, 0x79, 2, SaveMenu_Retry, 0, 1.0f);
        MenuProc_Run(save_menu_bss_004A1020);
        o->xA = 1;
        o->xB = 1;
        option_bss_004A1054[0] = 0;
        option_bss_004A1058[0] = 0;
        return 1;
    }
    return 0;
}

void SaveMenu_CheckCard(s8 *o_in) {
    Obj *o = (Obj *)o_in;
    s32 r;

    SaveMenu_UpdateCardFlags(0, option_bss_004A1068);
    SaveMenu_UpdateCardFlags(1, option_bss_004A106C);
    r = SaveSys_IsCardReady();
    SaveMenu_UpdateCardFlags(0, option_bss_004A1068);
    SaveMenu_UpdateCardFlags(1, option_bss_004A106C);
    if (!start_SaveMenu_CheckCard(o, r) && (o->x4 & 0x2000)) {
        o->xA = 2;
    }
}

void SaveMenu_Retry(s8 *arg0) {
    SaveMenu_UpdateCardFlags(0, option_bss_004A1068);
    SaveMenu_UpdateCardFlags(1, option_bss_004A106C);
    if (M2C_FIELD(arg0, s32 *, 4) & 0x2000) {
        M2C_FIELD(arg0, s8 *, 0xA) = 2;
        Snd_PlaySe(0x67, (s32)M2C_FIELD(arg0, u8 *, 0xE));
    }
}

void SaveMenu_UpdateCardFlags(s32 a0, Flags8 *f) {
    switch (SaveSys_GetCardKind(a0)) {
    case 0:
        f->f.b0 = 1;
        f->f.b1 = 1;
        f->f.b2 = 1;
        break;
    case 1:
        f->f.b0 = 0;
        f->f.b1 = 0;
        f->f.b2 = 0;
        break;
    case 2:
        f->f.b0 = 1;
        f->f.b1 = 0;
        f->f.b2 = 0;
        break;
    case 3:
        break;
    }
}
