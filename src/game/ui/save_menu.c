#include "m2c.h"
#include "game/data.h"
#include "game/save.h"
#include "game/ui.h"
#include "sdk/stdio.h"
#include "sdk/math.h"
#include "game/sound.h"

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 r : 6;
    u8 pad[3];
} E;

typedef struct {
    s32 sel;
    s32 x4;
    s32 x8;
    f32 xC;
    f32 x10;
    s32 x14;
    E e[2];
} M_SaveMenu_DrawSlot;

typedef struct {
    u8 p0[0xAC];
    s8 *xAC;
} G;

extern M_SaveMenu_DrawSlot option_bss_004A1050;
extern s32 option_bss_004A105C[];

typedef union {
    f32 raw[0x8];
    SpriteRect v[1];
} U_gSaveMenuData_001F2A50;

extern U_gSaveMenuData_001F2A50 save_menu_data_001F2A50;

void SaveMenu_DrawSlot(s8 *o, s32 sel, u32 id);
void SaveMenu_SelectDevice(s8 *arg0);
void MenuProc_Set(s32 *, s32, s32, void (*)(), s32, f32);
void Snd_PlaySe(s32, s32);
UiList **MenuLayout_Get(s32);
void *MenuLayout_GetSub(s32);
void Ui_DrawList(UiElem *, s32, void (*)(), s32);
void Text_Draw(s8 *, s32, u32, f32, f32, f32);
s32 MenuStack_Pop(void);

void SaveMenu_ConfirmLoad(Rec10j *o) {
    if (SaveSys_IsCardReady() != 0) {
        MenuProc_Set(save_menu_slot_bss_004A0FC0, 0x79, 2, MenuProc_BackOnCancel, 0, 1.0f);
        MenuProc_Run(save_menu_slot_bss_004A0FC0);
        o->xA = 1;
        save_menu_slot_bss_004A0FF4[0] = 0;
        save_menu_slot_bss_004A1000[0] = 0;
        save_menu_slot_bss_004A1010[0].f.b0 = 0;
    }
    if (o->x4 & 0x2000) {
        o->xA = 2;
        save_menu_slot_bss_004A1010[0].f.b0 = 1;
        Snd_PlaySe(0x67, o->xE);
    }
}

void SaveMenu_Exit(O_SaveMenu_Exit *o) {
    if (o->x4 & 0x2000) {
        o->xA = 2;
        o->x14.f.b2 = 1;
        save_menu_slot_bss_004A1010[0].f.b0 = 0;
        Strm_SetFadeStep(-0x666);
        menu_proc_sbss_00202120[SaveSys_GetPort()] = save_menu_slot_bss_004A0FF0[0];
        Snd_PlaySe(0x67, o->xE);
    }
}

void SaveMenu_DrawFrame(u8 *a0) {
    u32 i;
    UiList *l;
    s32 base;

    l = MenuLayout_Get(4)[0];
    base = (s32)MenuLayout_GetSub((s32)(4));
    if (*(s32 *)a0 == 0x19) {
        option_bss_004A1050.e[0].b0 = 0;
        option_bss_004A1050.e[1].b0 = 0;
    }
    if (a0[8] == 9) {
        option_bss_004A1050.xC += 16.0f;
    } else {
        option_bss_004A1050.xC -= 16.0f;
    }
    Ui_SetAlphaClamped(option_bss_004A1050.xC);
    for (i = 0; i < l->n; i++) {
        Ui_DrawList(&l->items[i], base + l->items[i].x0i * 8, SaveMenu_DrawSlot,
                option_bss_004A1050.sel);
    }
    Menu_DrawBackground(0);
    Ui_BeginSprites();
    Ui_SetAlphaClamped(0x80);
}

void SaveMenu_Open(Word2 *a) {
    SaveMenu_UpdateCardFlags(0, option_bss_004A1068);
    SaveMenu_UpdateCardFlags(1, option_bss_004A106C);
    switch (a->x0) {
    case 25:
        option_bss_004A1060[0] = 0.0f;
        option_bss_004A105C[0] = 0;
        option_bss_004A1054[0] = 0;
        ((s32 *)&option_bss_004A1050)[0] = SaveSys_GetPort();
        break;
    case 22:
        SaveMenu_SelectDevice(a);
        option_bss_004A1060[0] += 0.1f;
        a->x4 = 0;
        break;
    }
}

void SaveMenu_DrawSlot(s8 *o, s32 sel, u32 id) {
    SpriteRect t;
    ColorWord col;
    s8 *p;

    t = save_menu_data_001F2A50.v[0];
    if (id < 500) {
        t.x10 = *(f32 *)(o + 0x30);
        t.x14 = *(f32 *)(o + 0x34);
        Ui_DrawSprite(*(s32 *)(o + 0x28), o, o + 0x10, o + 0x2C, &t, id);
        return;
    }
    switch (id) {
    case 500:
        if (sel == option_bss_004A1050.sel) {
            o[0x2C] = (s32)(64.0f + fabsf(64.0f * sinf(option_bss_004A1050.x10)));
            o[0x2D] = (s32)(64.0f + fabsf(64.0f * sinf(option_bss_004A1050.x10)));
            o[0x2E] = (s32)(64.0f + fabsf(64.0f * sinf(option_bss_004A1050.x10)));
        } else {
            o[0x2C] = 0x40;
            o[0x2D] = 0x40;
            o[0x2E] = 0x40;
            o[0x2F] = 0x40;
        }
        if (option_bss_004A1050.e[sel].b0) {
            t.x10 = *(f32 *)(o + 0x30);
            t.x14 = *(f32 *)(o + 0x34);
            Ui_DrawSprite(*(s32 *)(o + 0x28), o, o + 0x10, o + 0x2C, &t, id);
        }
        break;
    case 0x226:
        p = ((G *)(s32)MenuLayout_GetSub((s32)(0)))->xAC;
        col.w = 0x30808080;
        t.x0[0] = 1.0f;
        t.x0[3] = 1.0f;
        t.x10 = *(f32 *)(o + 0x38);
        t.x14 = *(f32 *)(o + 0x3C);
        col.w = (sel == option_bss_004A1050.sel) ? 0x40808000 : 0x30808080;
        Ui_DrawSprite(*(s32 *)(p + 4), p + 0x10, p + 0x20, &col, &t, id);
        {
            s8 buf[16] = { 0 };

            col.w = 0x80808080;
            if (option_bss_004A1050.xC < 0.0f) {
                col.b[3] = 0;
            } else if (option_bss_004A1050.xC <= 128.0f) {
                col.b[3] = col.b[3] * (s32)option_bss_004A1050.xC / 128.0f;
            }
            sprintf(buf, "SLOT %d", sel + 1);
            Text_Draw(buf, 0, col.w, 8.0f + t.x10, 4.0f + t.x14, 1.0f);
        }
        break;
    }
}

void SaveMenu_SelectDevice(s8 *arg0) {
    s32 b;

    b = *(s32 *)(arg0 + 4);
    if (b & 0x80) {
        option_bss_004A1050.sel--;
        if (option_bss_004A1050.sel < 0) {
            option_bss_004A1050.sel = 1;
        }
        option_bss_004A1050.x10 = 0;
        Snd_PlaySe(0x66, *(u8 *)(arg0 + 0xE));
    } else if (b & 0x20) {
        option_bss_004A1050.sel++;
        if (option_bss_004A1050.sel > 1) {
            option_bss_004A1050.sel = 0;
        }
        option_bss_004A1050.x10 = 0;
        Snd_PlaySe(0x66, *(u8 *)(arg0 + 0xE));
    } else if (b & 0x2000) {
        if (option_bss_004A1050.e[option_bss_004A1050.sel].b0) {
            SaveSys_SetPort(option_bss_004A1050.sel);
            if (option_bss_004A1050.e[option_bss_004A1050.sel].b1) {
                MenuProc_Set(save_menu_bss_004A1020, 0x7A, 0, SaveMenu_Load, 0, 1.0f);
                MenuProc_Run(save_menu_bss_004A1020);
                option_bss_004A1050.x8 = 0;
                arg0[0xA] = 1;
                arg0[0xB] = 1;
            } else {
                MenuProc_Set(save_menu_bss_004A1020, 0x78, 2, SaveMenu_CheckCard, 0, 1.0f);
                MenuProc_Run(save_menu_bss_004A1020);
                option_bss_004A1050.x8 = 0;
                arg0[0xA] = 1;
                arg0[0xB] = 1;
            }
        } else {
            MenuProc_Set(save_menu_bss_004A1020, option_bss_004A1050.sel + 0x81, 2, SaveMenu_Retry,
                    0, 1.0f);
            MenuProc_Run(save_menu_bss_004A1020);
            arg0[0xA] = 1;
            arg0[0xB] = 1;
        }
        Snd_PlaySe(0x67, *(u8 *)(arg0 + 0xE));
    } else if (b & 0x4000) {
        option_bss_004A1050.xC = 128.0f;
        arg0[8] = MenuStack_Pop();
        *(s32 *)(arg0 + 4) = 0;
        *(s32 *)(arg0 + 0) = 0x1A;
        Snd_PlaySe(0x69, *(u8 *)(arg0 + 0xE));
    }
    *(s32 *)(arg0 + 4) = 0;
}

/* .rodata */

/* .bss */
s32 save_menu_bss_004A1020[0xc];

/* .data */
U_gSaveMenuData_001F2A50 save_menu_data_001F2A50 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
    0.0f };
