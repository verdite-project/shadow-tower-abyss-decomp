#include "m2c.h"
#include "game/data.h"
#include "game/save.h"
#include "game/ui.h"
#include "game/math.h"
#include "sdk/stdio.h"

typedef union {
    u32 w;
    u8 c[4];
} Col_MenuProc_DrawItemList;

/* a view of UiElem, not merged */
typedef struct {
    s32 idx;
    u8 pad4[0x28];
    f32 f2C;
    f32 f30;
    u8 pad34[8];
    Col_MenuProc_DrawItemList c;
} Item_MenuProc_DrawItemList;

typedef struct {
    u8 pad[4];
    UiList *list;
} Res_MenuProc_DrawItemList;

typedef struct {
    s32 v[8];
} Tbl;

typedef struct {
    u8 pad0[0x50];
    Rec10d e[10];
} Slot;

typedef struct {
    s32 idx;
    u8 pad4[0x28];
    f32 f2C;
    f32 f30;
    u8 pad34[8];
    u8 c[4];
} Item_Menu_LerpLayout;

typedef struct {
    u32 n;
    Item_Menu_LerpLayout *items;
} List_Menu_LerpLayout;

typedef struct {
    u8 pad0[0x10];
    s32 arr[8];
} Buf18C590;

typedef struct {
    s32 pad[3];
    s32 xC;
    s32 arr[8];
} Buf_SaveMenu_HandleEvent;

typedef struct {
    s16 x0;
    s16 x2;
    s16 x4;
    s16 x6;
    u8 pad8[4];
    s16 xC;
    u8 xE;
    u8 xF;
} R;

typedef struct {
    u8 pad[0x20];
    R r;
} S1;

typedef struct {
    u8 pad[0x50];
    R r[1];
} S0;

extern f32 save_menu_slot_bss_004A1008[];
extern Slot D_004A0900[];
extern u8 D_004A095F[][0xF0];
extern s32 save_menu_slot_bss_004A0FFC[];
extern f32 save_menu_slot_bss_004A100C[];
extern s32 save_menu_slot_bss_004A0FF8[];
extern Tbl save_menu_slot_data_001F2A30;

typedef union {
    f32 raw[0x8];
    SpriteRect v[1];
} U_gSaveMenuSlotData_001F2A10;

extern U_gSaveMenuSlotData_001F2A10 save_menu_slot_data_001F2A10;

void SaveMenu_DrawSlotInfo(O_MenuProc_DrawItemList *o, s32 unused, u32 id, s32 n);
void Menu_LerpLayout(f32 *a0, f32 *a1, u8 *a2, f32 f);
void SaveMenu_SelectSlot(Rec10e *o);
void SaveMenu_ConfirmOverwrite(Rec10j *o);
void SaveMenu_Save(O_SaveMenu_HandleEvent *o);
Res_MenuProc_DrawItemList *MenuLayout_Get(s32);
void *MenuLayout_GetSub(s32);
void Ui_DrawList(UiElem *, s8 *, void (*)(), s32);
s8 *Save_GetSlotInfo(s32);
void Text_Draw(f32, f32, f32, char *, s32, u32);
void *Msg_GetText(int);
s32 MenuStack_Pop(void);
void MenuProc_Set(s32 *, s32, s32, void (*)(), s32, f32);
void Snd_PlaySe(s32, u8);

/* .bss */
Flags8 save_menu_slot_bss_004A1010[0x10 / sizeof(Flags8)];
s32 save_menu_slot_bss_004A1000[0x4];
s32 save_menu_slot_bss_004A0FF0[0x4];
s32 save_menu_slot_bss_004A0FC0[0xc];
s32 menu_proc_sbss_00202120[0x2];
f32 save_menu_slot_sbss_0020211C;

void MenuProc_DrawItemList(Recca *o) {
    f32 x;
    f32 y;
    Col_MenuProc_DrawItemList c;
    Tbl tbl;
    Item_MenuProc_DrawItemList it;
    UiList *l;
    s8 *base;
    s32 off;
    u32 j;
    s32 i;
    s32 v;
    s32 *p;
    s32 t;
    u32 k;

    tbl = save_menu_slot_data_001F2A30;
    l = MenuLayout_Get(4)->list;
    base = MenuLayout_GetSub(4);
    Menu_SetFlags(8);
    Ui_BeginSprites();
    if (o->x0 == 0x16) {
        save_menu_slot_bss_004A1008[0] += 8.0f;
    }
    Ui_SetAlphaClamped((s32)save_menu_slot_bss_004A1008[0]);
    switch (save_menu_slot_bss_004A0FFC[0]) {
    case 1:
        save_menu_slot_sbss_0020211C = Approachf(save_menu_slot_sbss_0020211C, 2.0f, 2.0f);
        if (save_menu_slot_bss_004A100C[0] < 0.0f) {
            save_menu_slot_bss_004A100C[0] = 10.0f;
            save_menu_slot_bss_004A0FFC[0] = 10;
            save_menu_slot_bss_004A0FF0[0] = 6;
            save_menu_slot_sbss_0020211C = 15.0f;
        } else {
            save_menu_slot_bss_004A100C[0] -= 1.0f;
        }
        break;
    case 3:
        save_menu_slot_sbss_0020211C = Approachf(save_menu_slot_sbss_0020211C, 13.0f, 2.0f);
        if (save_menu_slot_bss_004A100C[0] < 0.0f) {
            save_menu_slot_bss_004A100C[0] = 10.0f;
            save_menu_slot_sbss_0020211C = 0.0f;
            save_menu_slot_bss_004A0FFC[0] = 10;
            save_menu_slot_bss_004A0FF0[0] = 0;
        } else {
            save_menu_slot_bss_004A100C[0] -= 1.0f;
        }
        break;
    case 10:
        save_menu_slot_sbss_0020211C =
                Approachf(save_menu_slot_sbss_0020211C, save_menu_slot_bss_004A0FF0[0] + 4, 5.0f);
        if (save_menu_slot_bss_004A100C[0] < 0.0f) {
            save_menu_slot_bss_004A0FFC[0] = 0;
            save_menu_slot_bss_004A1010[0].f.b0 = 1;
        } else {
            save_menu_slot_bss_004A100C[0] -= 1.0f;
        }
        break;
    default:
        save_menu_slot_sbss_0020211C =
                save_menu_slot_sbss_0020211C -
                (save_menu_slot_sbss_0020211C - (f32)(save_menu_slot_bss_004A0FF0[0] + 4)) / 4.0f;
        break;
    }
    i = 0;
    v = (s32)save_menu_slot_sbss_0020211C;
    p = tbl.v;
    for (; i < 5; i++) {
        if (v - 5 >= 0 && v - 5 < 7) {
            *p = v - 5;
        } else {
            *p = -1;
        }
        v++;
        p++;
    }
    j = 0;
    if (j < l->n) {
        off = 0;
        do {
            it = *(Item_MenuProc_DrawItemList *)((s8 *)l->items + off);
            Menu_LerpLayout(&x, &y, &c, save_menu_slot_sbss_0020211C + (f32)(s32)j);
            it.f2C = x;
            it.f30 = y;
            it.c = c;
            t = tbl.v[((s32)save_menu_slot_sbss_0020211C + j) % l->n];
            if (t != -1) {
                Ui_DrawList(&it, base + it.idx * 8, SaveMenu_DrawSlotInfo, t);
            }
            off += 0x40;
            j++;
        } while (j < l->n);
    }
    Ui_DrawItemIconEx(o->x8 == 0xB, save_menu_slot_bss_004A1010[0].f.b1, 1, 7,
            save_menu_slot_bss_004A0FF0[0]);
    Ui_BeginSprites();
    Ui_SetAlphaClamped(0x80);
}

/* MATCH only with MWCC=mwcps2-3.0b38-030307 (b52 emits addiu at the switch range check) */

void SaveMenu_DrawSlotInfo(O_MenuProc_DrawItemList *o, s32 unused, u32 id, s32 n) {
    SpriteRect t = save_menu_slot_data_001F2A10.v[0];
    Rec10d *e = &D_004A0900[SaveSys_GetPort()].e[n];
    s32 s0 = Save_GetSlotInfo(0)[n];
    char buf[0x100] = { 0 };
    Word12B b = { 0 };
    Word1b col;
    u8 f;

    col.w = 0x80808080;
    col.c.a = o->x2F * 2;
    SaveSys_GetSlotCount(&b);
    if (id < 2000) {
        t.x10 = o->x30;
        t.x14 = o->x34;
        Ui_DrawSprite(o->x28, o, (u8 *)o + 0x10, (u8 *)o + 0x2C, &t, id);
        return;
    }
    if ((f = e->xF) != 0 && s0 == 0) {
        switch (id) {
        case 2001:
            break;
        case 2002:
            if (e->xE) {
                col.c.r = 0x20;
                col.c.g = 0x20;
            }
            sprintf(buf, str_savedata_d_001FCD00, n + 1);
            Text_Draw(o->x38, o->x3C, 1.0f, buf, 0, col.w);
            break;
        case 2003:
            sprintf(buf, str_hp4d4d_001FCD10, e->x4, e->x0);
            Text_Draw(o->x38, o->x3C, 0.9f, buf, 0, col.w);
            break;
        case 2004:
            sprintf(buf, str_mp4d4d_001FCD20, e->x6, e->x2);
            Text_Draw(o->x38, o->x3C, 0.9f, buf, 0, col.w);
            break;
        case 2005:
            Text_Draw(o->x38, o->x3C, 0.9f, save_menu_slot_rodata_001FCD30, 0, col.w);
            break;
        case 2006:
            sprintf(buf, str_time2d2d2d_001FCD40, e->x8, e->xA, e->xB);
            Text_Draw(o->x38, o->x3C, 0.9f, buf, 0, col.w);
            break;
        case 2007:
            Text_Draw(o->x38, o->x3C, 0.9f, DbMap_GetLocationName(f / 10), 0, col.w);
            break;
        }
    } else {
        switch (id) {
        case 2001:
            break;
        case 2002:
            if (b.arr[n] == 2 || b.a[3] == 2 || s0 != 0) {
                col.w = 0x80404080;
                col.c.a = o->x2F * 2;
                Text_Draw(o->x38, o->x3C, 1.0f, (char *)Msg_GetText(0x69), 0, col.w);
            } else {
                Text_Draw(o->x38, o->x3C, 1.0f, str_empty_001FCD58, 0, col.w);
            }
            break;
        case 2005:
            Text_Draw(o->x38, o->x3C, 0.9f, save_menu_slot_rodata_001FCD30, 0, col.w);
            break;
        case 2003:
        case 2004:
        case 2006:
        case 2007:
            Text_Draw(o->x38, o->x3C, 0.9f, save_menu_slot_rodata_001FCD60, 0, col.w);
            break;
        }
    }
}

void Menu_LerpLayout(f32 *a0, f32 *a1, u8 *a2, f32 f) {
    s32 i;
    List_Menu_LerpLayout *l;
    Item_Menu_LerpLayout A;
    Item_Menu_LerpLayout B;
    f32 t;
    f32 u;

    i = f;
    l = MenuLayout_Get(4)->list;
    A = l->items[i % l->n];
    B = l->items[(i + 1) % l->n];
    t = f - i;
    u = 1.0f - t;
    *a0 = A.f2C * t + B.f2C * u;
    *a1 = A.f30 * t + B.f30 * u;
    a2[0] = (s32)((f32)(u32)A.c[0] * t + (f32)(u32)B.c[0] * u);
    a2[1] = (s32)((f32)(u32)A.c[1] * t + (f32)(u32)B.c[1] * u);
    a2[2] = (s32)((f32)(u32)A.c[2] * t + (f32)(u32)B.c[2] * u);
    a2[3] = (s32)((f32)(u32)A.c[3] * t + (f32)(u32)B.c[3] * u);
    if (a2[0] == 0x7F) {
        a2[0] = 0x80;
    }
    if (a2[1] == 0x7F) {
        a2[1] = 0x80;
    }
    if (a2[2] == 0x7F) {
        a2[2] = 0x80;
    }
    if (a2[3] == 0x7F) {
        a2[3] = 0x80;
    }
}

void SaveMenu_HandleEvent(s32 *a) {
    switch (a[0]) {
    case 0x19:
        save_menu_slot_sbss_0020211C = 0.0f;
        save_menu_slot_bss_004A0FF0[0] = menu_proc_sbss_00202120[SaveSys_GetPort()];
        save_menu_slot_bss_004A1010[0].f.b0 = 1;
        save_menu_slot_bss_004A1008[0] = 0;
        save_menu_slot_sbss_0020211C = save_menu_slot_bss_004A0FF0[0] + 1;
        break;
    case 0x16:
        if (save_menu_slot_bss_004A1010[0].f.b0) {
            SaveMenu_SelectSlot(a);
            a[1] = 0;
        }
        break;
    }
}

void SaveMenu_SelectSlot(Rec10e *o) {
    Buf18C590 buf = { 0 };
    s32 i;
    s32 fl;

    if (SaveSys_IsCardReady() != 0) {
        MenuProc_Set(save_menu_slot_bss_004A0FC0, 0x79, 2, MenuProc_BackOnCancel, 0, 1.0f);
        MenuProc_Run(save_menu_slot_bss_004A0FC0);
        o->xA = 1;
        save_menu_slot_bss_004A0FF4[0] = 0;
        save_menu_slot_bss_004A1000[0] = 0;
        save_menu_slot_bss_004A1010[0].f.b0 = 0;
    }
    save_menu_slot_bss_004A1010[0].f.b1 = 1;
    fl = o->x4;
    if (fl & 0x10) {
        save_menu_slot_bss_004A0FF0[0]--;
        Snd_PlaySe(0x66, o->xE);
        if (save_menu_slot_bss_004A0FF0[0] < 0) {
            save_menu_slot_bss_004A100C[0] = 10.0f;
            save_menu_slot_bss_004A0FFC[0] = 1;
            save_menu_slot_bss_004A1010[0].f.b0 = 0;
        }
    } else if (fl & 0x40) {
        save_menu_slot_bss_004A0FF0[0]++;
        Snd_PlaySe(0x66, o->xE);
        if (save_menu_slot_bss_004A0FF0[0] > 6) {
            save_menu_slot_bss_004A100C[0] = 10.0f;
            save_menu_slot_bss_004A0FFC[0] = 3;
            save_menu_slot_bss_004A1010[0].f.b0 = 0;
        }
    } else if (fl & 0x2000) {
        SaveSys_GetSlotCount(&buf);
        i = save_menu_slot_bss_004A0FF0[0];
        if (buf.arr[i] != 1 || D_004A095F[SaveSys_GetPort()][i * 0x10] == 0 ||
                Save_GetSlotInfo(0)[save_menu_slot_bss_004A0FF0[0]] != 0) {
            Snd_PlaySe(0x6B, o->xE);
        } else {
            Snd_PlaySe(0x67, o->xE);
            MenuProc_Set(save_menu_slot_bss_004A0FC0, 0x71, 3, SaveMenu_ConfirmOverwrite, 0, 1.0f);
            MenuProc_Run(save_menu_slot_bss_004A0FC0);
            o->xA = 1;
            save_menu_slot_bss_004A1010[0].f.b0 = 0;
        }
    } else if (fl & 0x4000) {
        o->x8 = MenuStack_Pop();
        o->x4 = 0;
        o->x0 = 0x1A;
        Snd_PlaySe(0x69, o->xE);
    }
}

void SaveMenu_ConfirmOverwrite(Rec10j *o) {
    if (SaveSys_IsCardReady() != 0) {
        MenuProc_Set(save_menu_slot_bss_004A0FC0, 0x79, 2, MenuProc_BackOnCancel, 0, 1.0f);
        MenuProc_Run(save_menu_slot_bss_004A0FC0);
        o->xA = 1;
        save_menu_slot_bss_004A0FF4[0] = 0;
        save_menu_slot_bss_004A1000[0] = 0;
        save_menu_slot_bss_004A1010[0].f.b0 = 0;
    }
    if (o->x4 & 0x2000) {
        MenuProc_Set(save_menu_slot_bss_004A0FC0, 0x6B, 0, SaveMenu_Save, 0, 1.0f);
        MenuProc_Run(save_menu_slot_bss_004A0FC0);
        o->xA = 1;
        save_menu_slot_bss_004A0FF4[0] = 0;
        save_menu_slot_bss_004A0FF8[0] = 0;
        save_menu_slot_bss_004A1000[0] = 0;
        save_menu_slot_bss_004A1010[0].f.b0 = 0;
        Snd_PlaySe(0x67, o->xE);
    }
    if (o->x4 & 0x4000) {
        save_menu_slot_bss_004A1010[0].f.b0 = 1;
        o->xA = 2;
        Snd_PlaySe(0x68, o->xE);
    }
}

static inline s32 diff(R *a, R *b) {
    if (a->x4 != b->x4 || a->x6 != b->x6 || a->x0 != b->x0 || a->x2 != b->x2 || a->xE != b->xE ||
            a->xC != b->xC || a->xF != b->xF) {
        return 1;
    }
    return 0;
}

void SaveMenu_Save(O_SaveMenu_HandleEvent *o) {
    Buf_SaveMenu_HandleEvent buf = { 0 };
    S1 *s1;
    S0 *s0;
    s32 st;

    SaveSys_GetPort();
    s1 = (S1 *)Menu_GetStateBuf(0);
    s0 = (S0 *)(S1 *)Menu_GetStateBuf(1);
    if (SaveSys_IsCardReady() != 0) {
        MenuProc_Set(save_menu_slot_bss_004A0FC0, 0x79, 2, MenuProc_BackOnCancel, 0, 1.0f);
        MenuProc_Run(save_menu_slot_bss_004A0FC0);
        o->xA = 1;
        save_menu_slot_bss_004A0FF4[0] = 0;
        save_menu_slot_bss_004A1000[0] = 0;
        save_menu_slot_bss_004A1010[0].f.b0 = 0;
    }
    save_menu_slot_bss_004A1010[0].f.b1 = 0;
    switch (save_menu_slot_bss_004A0FF8[0]) {
    case 0:
        if (!SaveSys_StartRead(0, 0)) {
            save_menu_slot_bss_004A0FF8[0]++;
        }
        break;
    case 1:
        SaveSys_GetResult(&st);
        if (st == 0) {
            save_menu_slot_bss_004A0FF8[0]++;
        }
        if (st == 1) {
            MenuProc_Set(save_menu_slot_bss_004A0FC0, 0x79, 2, MenuProc_BackOnCancel, 0, 1.0f);
            MenuProc_Run(save_menu_slot_bss_004A0FC0);
            o->xA = 1;
            save_menu_slot_bss_004A0FF4[0] = 0;
            save_menu_slot_bss_004A1000[0] = 0;
            save_menu_slot_bss_004A1010[0].f.b0 = 0;
        }
        break;
    case 2:
        SaveSys_GetSlotCount(&buf);
        switch (buf.arr[save_menu_slot_bss_004A0FF0[0]]) {
        case 2:
            MenuProc_Set(save_menu_slot_bss_004A0FC0, 0x6C, 2, SaveMenu_ConfirmLoad, 0, 1.0f);
            MenuProc_Run(save_menu_slot_bss_004A0FC0);
            o->xA = 1;
            save_menu_slot_bss_004A1010[0].f.b0 = 0;
            return;
        case 0:
            break;
        case 1:
            break;
        }
        if (buf.xC == 1) {
            if (!SaveSys_StartWrite(-1, s0, 0xF0)) {
                save_menu_slot_bss_004A0FF8[0]++;
            }
        } else {
            save_menu_slot_bss_004A0FF8[0]++;
            save_menu_slot_bss_004A0FF8[0]++;
        }
        break;
    case 3:
        do {
            SaveSys_Update();
            SaveSys_GetResult(&st);
        } while (st == 2);
        if (st == 0) {
            save_menu_slot_bss_004A0FF8[0]++;
        }
        if (st == 1) {
            MenuProc_Set(save_menu_slot_bss_004A0FC0, 0x79, 2, MenuProc_BackOnCancel, 0, 1.0f);
            MenuProc_Run(save_menu_slot_bss_004A0FC0);
            o->xA = 1;
            save_menu_slot_bss_004A0FF4[0] = 0;
            save_menu_slot_bss_004A1000[0] = 0;
            save_menu_slot_bss_004A1010[0].f.b0 = 0;
        }
        break;
    case 4:
        if (!SaveSys_StartWrite(save_menu_slot_bss_004A0FF0[0], s1, 0x7C20)) {
            save_menu_slot_bss_004A0FF8[0]++;
        }
        break;
    case 5:
        do {
            SaveSys_Update();
            SaveSys_GetResult(&st);
        } while (st == 2);
        if (st == 0) {
            if (diff(&s0->r[save_menu_slot_bss_004A0FF0[0]], &s1->r)) {
                MenuProc_Set(save_menu_slot_bss_004A0FC0, 0x6C, 2, SaveMenu_ConfirmLoad, 0, 1.0f);
                MenuProc_Run(save_menu_slot_bss_004A0FC0);
                o->xA = 1;
                save_menu_slot_bss_004A1010[0].f.b0 = 0;
            } else {
                MenuProc_Set(save_menu_slot_bss_004A0FC0, 0x6D, 2, SaveMenu_Exit, 0, 1.0f);
                MenuProc_Run(save_menu_slot_bss_004A0FC0);
                o->xA = 1;
            }
        }
        if (st == 1) {
            MenuProc_Set(save_menu_slot_bss_004A0FC0, 0x79, 2, MenuProc_BackOnCancel, 0, 1.0f);
            MenuProc_Run(save_menu_slot_bss_004A0FC0);
            o->xA = 1;
            save_menu_slot_bss_004A0FF4[0] = 0;
            save_menu_slot_bss_004A1000[0] = 0;
            save_menu_slot_bss_004A1010[0].f.b0 = 0;
        }
        break;
    }
}

void MenuProc_BackOnCancel(Rec10f *o) {
    if (o->flags & 0x2000) {
        o->bA = 2;
        o->b8 = MenuStack_Pop();
        o->flags = 0;
        o->x0 = 0x1A;
        Snd_PlaySe(0x67, o->bE);
    }
}

/* .data */
U_gSaveMenuSlotData_001F2A10 save_menu_slot_data_001F2A10 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
    0.0f, 0.0f };

Tbl save_menu_slot_data_001F2A30 = { -1, 0, 0, 0, 0, 0, 0, 0 };
