#include "m2c.h"
#include "game/save.h"
#include "game/ui.h"
#include "sdk/string.h"

typedef struct {
    u8 b[0xF0];
} Ent;

typedef struct {
    s32 x0;
    s32 x4;
    s8 x8;
    s8 x9;
    s8 xA;
    s8 xB;
    s8 xC;
    s8 xD;
    u8 xE;
} A;

extern f32 D_004A1168[];
extern Ent D_004A0900[];

void LoadMenu_CheckCardB(Reccb *o);
void MenuProc_Set(f32, s32 *, s32, s32, void (*)(s8 *), s32);
s8 *Save_GetSlotInfo(s32);
void Snd_PlaySe(s32 a, u8 b);
s8 MenuStack_Pop(s32);

void LoadMenu_LoadB(s8 *arg0) {
    s32 r = 0;
    Word12 buf = { 0 };
    s32 idx;
    s32 st;
    s32 done;

    idx = SaveSys_GetPort();
    st = SaveSys_IsCardReady();
    LoadMenu_UpdateCardFlags(0, load_menu_bss_004A1198);
    LoadMenu_UpdateCardFlags(1, load_menu_bss_004A119C);
    if (st == 1) {
        MenuProc_Set(1.0f, load_menu_bss_004A1150, 0x79, 2, LoadMenu_RetryB, 0);
        MenuProc_Run(load_menu_bss_004A1150);
        arg0[0xA] = 1;
        arg0[0xB] = 1;
        load_menu_bss_004A1184[0] = 0;
        load_menu_bss_004A1188[0] = 0;
        done = 1;
    } else {
        done = 0;
    }
    if (done) {
        return;
    }
    switch (load_menu_bss_004A1188[0]) {
    case 0:
        if (SaveSys_StartRead(0, 0) == 0) {
            Save_BuildOptions(&D_004A0900[idx]);
            memset(Save_GetSlotInfo(0), 0, 8);
            load_menu_bss_004A1188[0]++;
        }
        break;
    case 1:
        SaveSys_GetResult(&r);
        if (r == 0) {
            load_menu_bss_004A1188[0]++;
        }
        if (r == 1) {
            MenuProc_Set(1.0f, load_menu_bss_004A1150, 0x79, 2, LoadMenu_RetryB, 0);
            MenuProc_Run(load_menu_bss_004A1150);
            arg0[0xA] = 1;
            arg0[0xB] = 1;
            load_menu_bss_004A1184[0] = 0;
            load_menu_bss_004A1188[0] = 0;
        }
        break;
    case 2:
        SaveSys_GetSlotCount(&buf);
        if (!((buf.v[0] != 0) | (buf.v[1] != 0) | (buf.v[2] != 0) | (buf.v[3] != 0) |
                    (buf.v[4] != 0) | (buf.v[5] != 0) | (buf.v[6] != 0) | (buf.v[7] != 0) |
                    (buf.v[8] != 0) | (buf.v[9] != 0) | (buf.v[10] != 0)) &&
                SaveSys_GetCurSlotState() < 0x6F) {
            MenuProc_Set(0.9f, load_menu_bss_004A1150, idx + 0x85, 2, LoadMenu_CheckCardB, 0);
            D_004A1168[0] = -20.0f;
            MenuProc_Run(load_menu_bss_004A1150);
            load_menu_bss_004A1184[0] = 0;
            load_menu_bss_004A1188[0] = 0;
        } else if (buf.v[3] == 1) {
            if (SaveSys_StartWrite(-1, &D_004A0900[idx], 0xF0) != -1) {
                load_menu_bss_004A1188[0]++;
            } else {
                load_menu_bss_004A1188[0] = 0;
            }
        } else {
            load_menu_bss_004A1184[0] = 0;
            load_menu_bss_004A1188[0] = 0;
            load_menu_bss_004A118C[0] = 128.0f;
            MenuStack_Push(10);
            arg0[8] = 12;
            *(s32 *)(arg0 + 4) = 0;
            *(s32 *)arg0 = 0x1A;
            arg0[0xA] = 2;
        }
        break;
    case 3:
        do {
            SaveSys_Update();
            SaveSys_GetResult(&r);
        } while (r == 2);
        if (r == 0) {
            load_menu_bss_004A1188[0]++;
        }
        if (r == 1) {
            MenuProc_Set(1.0f, load_menu_bss_004A1150, 0x79, 2, LoadMenu_RetryB, 0);
            MenuProc_Run(load_menu_bss_004A1150);
            arg0[0xA] = 1;
            arg0[0xB] = 1;
            load_menu_bss_004A1184[0] = 0;
            load_menu_bss_004A1188[0] = 0;
        }
        break;
    case 4:
        SaveSys_GetSlotCount(&buf);
        if (buf.v[11] == 1) {
            if (SaveSys_StartWrite(7, Save_GetSlotInfo(0), 8) != -1) {
                load_menu_bss_004A1188[0]++;
            } else {
                load_menu_bss_004A1188[0] = 0;
            }
        } else {
            load_menu_bss_004A1188[0]++;
            load_menu_bss_004A1188[0]++;
        }
        break;
    case 5:
        do {
            SaveSys_Update();
            SaveSys_GetResult(&r);
        } while (r == 2);
        if (r == 0) {
            load_menu_bss_004A1188[0]++;
        }
        if (r == 1) {
            MenuProc_Set(1.0f, load_menu_bss_004A1150, 0x79, 2, LoadMenu_RetryB, 0);
            MenuProc_Run(load_menu_bss_004A1150);
            arg0[0xA] = 1;
            arg0[0xB] = 1;
            load_menu_bss_004A1184[0] = 0;
            load_menu_bss_004A1188[0] = 0;
        }
        break;
    case 6:
        load_menu_bss_004A1188[0]++;
        load_menu_bss_004A118C[0] = 128.0f;
        load_menu_bss_004A1184[0] = 0;
        MenuStack_Push(10);
        arg0[8] = 12;
        *(s32 *)(arg0 + 4) = 0;
        *(s32 *)arg0 = 0x1A;
        arg0[0xA] = 2;
        break;
    case 7:
        if (*(s32 *)arg0 == 0x1E) {
            load_menu_bss_004A1188[0] = 0;
        }
        break;
    }
}

void LoadMenu_BackB(A *a) {
    s32 f = a->x4;

    if (f & 0x2000) {
        a->x8 = MenuStack_Pop(f);
        a->x4 = 0;
        a->x0 = 0x1A;
        load_menu_bss_004A118C[0] = 128.0f;
        a->xA = 2;
        Snd_PlaySe(0x69, a->xE);
    } else if (f & 0x4000) {
        a->xA = 2;
        Snd_PlaySe(0x68, a->xE);
    }
}

void LoadMenu_CheckCardB(Reccb *o) {
    s32 st;
    s32 r;

    LoadMenu_UpdateCardFlags(0, load_menu_bss_004A1198);
    LoadMenu_UpdateCardFlags(1, load_menu_bss_004A119C);
    st = SaveSys_IsCardReady();
    LoadMenu_UpdateCardFlags(0, load_menu_bss_004A1198);
    LoadMenu_UpdateCardFlags(1, load_menu_bss_004A119C);
    if (st == 1) {
        MenuProc_Set(1.0f, load_menu_bss_004A1150, 0x79, 2, LoadMenu_RetryB, 0);
        MenuProc_Run(load_menu_bss_004A1150);
        r = 1;
        o->xA = 1;
        o->xB = 1;
        load_menu_bss_004A1184[0] = 0;
        load_menu_bss_004A1188[0] = 0;
    } else {
        r = 0;
    }
    if (r == 0 && (o->x4 & 0x2000)) {
        o->xA = 2;
    }
}

void LoadMenu_RetryB(s8 *arg0) {
    LoadMenu_UpdateCardFlags(0, load_menu_bss_004A1198);
    LoadMenu_UpdateCardFlags(1, load_menu_bss_004A119C);
    if (M2C_FIELD(arg0, s32 *, 4) & 0x2000) {
        M2C_FIELD(arg0, s8 *, 0xA) = 2;
        Snd_PlaySe(0x67, (s32)M2C_FIELD(arg0, u8 *, 0xE));
    }
}

void LoadMenu_UpdateCardFlags(s32 a, s32 *f_in) {
    Rec1e *f = (Rec1e *)f_in;

    switch (SaveSys_GetCardKind(a)) {
    case 0:
        f->b0 = 1;
        f->b1 = 1;
        f->b2 = 1;
        break;
    case 1:
        f->b0 = 0;
        f->b1 = 0;
        f->b2 = 0;
        break;
    case 2:
        f->b0 = 1;
        f->b1 = 0;
        f->b2 = 0;
        break;
    case 3:
        break;
    }
}
