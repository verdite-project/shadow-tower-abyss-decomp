#include "m2c.h"
#include "game/data.h"
#include "game/sound.h"
#include "game/ui.h"
#include "game/gfx.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/math.h"

typedef struct {
    s32 x0;
    s32 x4;
    u8 pad[0x38];
} E_Hud_Draw;

typedef struct {
    u32 n;
    E_Hud_Draw *arr;
} L;

typedef struct {
    s32 x0;
    L *x4;
    L *x8;
    L *xC;
} R;

typedef struct {
    s32 pad;
    UiList *list;
} Res;

typedef struct {
    u8 b0 : 1;
    u8 r : 7;
} G;

typedef struct {
    s32 x0;
    s32 x4;
    s8 x8;
    u8 p9[3];
    s8 xC;
    u8 pD[7];
    G x14;
} O_Option_Update;

typedef struct {
    s32 *p;
    s32 n;
    f32 f;
    void *fn;
    void *a;
    s32 b;
    void *cb;
} Arg_Option_MainMenu;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 r : 2;
} F_Option_MainMenu;

typedef union {
    u128 q[2];
    s32 w[8];
    void *p[8];
} Q2_Option_ResetLayoutA;

typedef union {
    u128 q[2];
    s32 w[8];
    void *p[8];
    f32 f[8];
} Q2_Option_ResetLayoutB;

typedef struct {
    void *p;
    s32 n;
    f32 f;
    void *fn;
    void *cb;
    s32 a;
    s32 b;
} Arg_Option_ResetLayoutB;

typedef struct {
    u8 pad0[0x84];
    Rec30f *x84;
    u8 pad88[0xC];
    Rec30f *x94;
} P;

typedef struct {
    u8 pad0[0x84];
    Rec30f *x84;
    u8 pad88[0xC];
    Rec30f *x94;
} P191110;

typedef union {
    u32 w;
    f32 f;
    struct {
        u8 r, g, b, a;
    } c;
} Col_OptionProc_DrawMain;

typedef struct {
    f32 v0[4];
    f32 v10[4];
    u8 pad20[8];
    s32 x28;
    Col_OptionProc_DrawMain x2C;
    f32 x30, x34, x38, x3C;
} A_OptionProc_DrawMain;

extern s32 option_bss_004A10D4[];
extern s32 option_bss_004A10E4[];
extern s32 option_bss_004A10E8[];
extern Qword option_data_001F2D80[0x1];
extern Qword option_data_001F2D90[0x1];
extern u8 D_0020212F;
extern f32 option_bss_004A10D8[];
extern Rec1b option_bss_004A10DC[];
extern u8 D_004A1075[];
extern s32 option_bss_004A10C4[];
extern s32 option_bss_004A10C8[];
extern u8 D_004A1073[];
extern u8 D_004A1077[];
extern u8 option_bss_004A1070[0x10];
extern u8 D_004A1072[];
extern u8 option_bss_004A1078[];
extern u8 D_004A1071[];
extern u8 option_bss_004A1074[];
extern s32 option_data_001F2D10[0x8];
extern s32 option_data_001F2D00[0x4];
extern s32 option_bss_004A1080[0x4];
extern s32 option_bss_004A1084[];
extern s32 option_bss_004A1088[];
extern s32 option_bss_004A108C[];
extern s32 option_data_001F2CE0[0x8];
extern s32 option_data_001F2CD0[0x4];
extern s32 option_data_001F2D60[0x8];
extern s32 option_data_001F2D40[0x8];
extern s32 option_data_001F2D30[0x4];
extern s32 option_data_001F2B70[0x4];
extern s32 option_data_001F2B60[0x4];
extern u8 option_rodata_001FCE18[];
extern u8 option_rodata_001FCE30[];
extern u8 option_rodata_001FCE50[];

typedef union {
    f32 raw[0x8];
    Float6 v[1];
} U_gOptionData_001F2CB0;

extern U_gOptionData_001F2CB0 option_data_001F2CB0;
extern s32 option_data_001F2BB0[0x18];
extern s32 option_data_001F2B90[0x8];

typedef union {
    f32 raw[0x8];
    Rec18a v;
} U_gOptionData_001F2C90;

extern U_gOptionData_001F2C90 option_data_001F2C90;
extern s32 option_data_001F2B80[0x4];

typedef union {
    f32 raw[0x8];
    Rec18a v;
} U_gOptionData_001F2C70;

extern U_gOptionData_001F2C70 option_data_001F2C70;
extern s32 option_data_001F2B50[0x4];

typedef union {
    f32 raw[0x8];
    Rec18a v;
} U_gOptionData_001F2C50;

extern U_gOptionData_001F2C50 option_data_001F2C50;

typedef union {
    f32 raw[0x8];
    Rec18a v;
} U_gOptionData_001F2C30;

extern U_gOptionData_001F2C30 option_data_001F2C30;

typedef union {
    f32 raw[0x8];
    Rec18a v;
} U_gOptionData_001F2C10;

extern U_gOptionData_001F2C10 option_data_001F2C10;

void Option_QuitGame(Rec10h *o);
void Option_ScreenSetting(Rec10e *o);
void Option_ControllerSetting(Rec10e *o);
void Option_SoundSetting(Rec10e *o);
void Option_MainMenu(O_Option_MainMenu *a0);
void Option_Open(O_Option_Open *p);
void Option_ResetLayoutA(void);
void Option_ResetLayoutB(void);
s32 Option_MapKeyTypeA(s32 x);
s32 Option_MapKeyTypeB(s32 x);
s32 Option_MapKeyTypeC(s32 x);
s32 Option_MapKeyTypeD(s32 x);
s32 Option_MapKeyTypeE(s32 x);
s32 Option_MapKeyTypeF(s32 x);
void OptionProc_DrawKeyAssign(s8 *o, s32 unused, u32 id, s8 *p);
void Option_DrawSliderValue(A191110_Option_DrawSliderValue *o, u32 kind, s32 alpha);
E_MenuLayout_Get *MenuLayout_Get(s32);
void *MenuLayout_GetSub(s32);
void Ui_DrawElem(u8 *, UiElementList *);
void *Msg_GetText(int);
void Text_Draw(f32, s32, f32, f32, u32, u32);
void Menu_DrawFrame(s32, s32, s32, f32);
void Ui_DrawList(void *, void *, void *, s32);
void Ui_DrawSpriteRotated(s32, f32, Qword *, Qword *, void *, s32);
void CreditsProc_DrawText(void);
s32 MenuStack_Pop(void);
s32 UiAnim_SetTarget(s32 arg0, s32 arg1, f32 val);
void Snd_PlaySe(s32, u8);
void MenuProc_Set(f32, s32 *, s32, s32, void (*)(), s32);
void Option_LerpLayout(void);
void OptionProc_Back(void);
void Text_DrawScaledH(f32, f32, f32, s32, void *, s32, u32);

/* .data */
extern u8 option_rodata_001FCEF0[];
extern const u8 option_rodata_001FD090[];

f32 option_data_001F2A90[0xc] = { -2.0f, 5.605e-42f, -1.0f, 5.607e-42f, 0.0f, 5.608e-42f, 1.0f,
    5.61e-42f, 2.0f, 5.611e-42f, 0.0f, 0.0f };

f32 option_data_001F2AC0[0x10] = { -4.0f, 5.605e-42f, -3.0f, 5.607e-42f, -2.0f, 5.608e-42f, -1.0f,
    5.61e-42f, 0.0f, 5.611e-42f, 1.0f, 5.612e-42f, 1.5f, 5.614e-42f, 2.0f, 5.615e-42f };

f32 option_data_001F2B00[0x8] = { 0.0f, 5.745e-42f, 0.33f, 5.747e-42f, 0.67f, 5.748e-42f, 1.0f,
    5.75e-42f };

f32 option_data_001F2B20[0x8] = { 1.0f, 5.745e-42f, 1.33f, 5.747e-42f, 1.67f, 5.748e-42f, 2.0f,
    5.75e-42f };

s32 option_bss_004A10E0[0x4];
s32 option_bss_004A10D0[0x4];
s32 option_bss_004A10C0[0x4];
f32 option_lerp_bss_004A10B0[0x4];
/* .bss, from the top down (CodeWarrior writes it in reverse) */
f32 D_004A1090[0x8];
/* .bss */
s32 option_bss_004A1080[0x4];
u8 option_bss_004A1070[0x10];
f32 option_bss_004A1060[0x4];
u8 option_bss_004A1050[0x10];
s32 option_sbss_00202130;
s32 option_sbss_0020212C;
s32 option_sbss_00202128;

void Hud_Draw(void) {
    if (option_bss_004A10D4[0]) {
        option_sdata_00201D1C += 0.25f * (-1.0f - option_sdata_00201D1C);
    } else {
        option_sdata_00201D1C += 0.25f * -option_sdata_00201D1C;
    }
    if (!(option_sdata_00201D1C <= 0.0f)) {
        option_sdata_00201D1C = 0.0f;
    }
    Menu_SetFlags(4);
    if (option_bss_004A10D4[0] == 1 || option_bss_004A10D4[0] == 2 || option_bss_004A10D4[0] == 3) {
        Menu_SetFlags(8);
    }
    UiAnim_UpdateAll();
    switch (option_bss_004A10D4[0]) {
    case 0:
        Ui_DrawItemIcon(0, 1, 3, option_bss_004A10E0[0]);
        Ui_DrawItemIcon(0, 1, 3, option_bss_004A10E4[0]);
        Ui_DrawItemIcon(0, 1, 2, option_bss_004A10E8[0]);
        if (option_bss_004A10D4[0] != 5) {
            Color col;

            *(u32 *)&col = 0x80FFFFFF;
            Text_Draw(622.0f, (s32)(((s8 *)Msg_GetText(option_bss_004A10D0[0] + 0x28))), 17.0f,
                    1.0f, 2, *(u32 *)&col);
        }
        break;
    case 1: {
        u32 i;
        L *l;
        s8 *q;

        Ui_DrawItemIcon(1, 1, 3, option_bss_004A10E0[0]);
        l = ((R *)MenuLayout_Get(5))->x4;
        q = MenuLayout_GetSub(5);
        for (i = 0; i < l->n; i++) {
            if (l->arr) {
                E_Hud_Draw *e = &l->arr[i];

                if (e->x4 == 0x1005) {
                    Ui_DrawElem(e, q + e->x0 * 8);
                }
            }
        }
        if (option_bss_004A10D4[0] != 5) {
            Color col;

            *(u32 *)&col = 0x80FFFFFF;
            Text_Draw(622.0f, (s32)(((s8 *)Msg_GetText(option_bss_004A10E0[0] + 0x32))), 17.0f,
                    1.0f, 2, *(u32 *)&col);
        }
        break;
    }
    case 2: {
        u32 i;
        L *l;
        s8 *q;

        Ui_DrawItemIcon(1, 1, 3, option_bss_004A10E4[0]);
        l = ((R *)MenuLayout_Get(5))->xC;
        q = MenuLayout_GetSub(5);
        for (i = 0; i < l->n; i++) {
            if (l->arr) {
                E_Hud_Draw *e = &l->arr[i];

                if (e->x4 == 0x1068) {
                    Ui_DrawElem(e, q + e->x0 * 8);
                }
            }
        }
        if (option_bss_004A10D4[0] != 5) {
            Color col;

            *(u32 *)&col = 0x80FFFFFF;
            Text_Draw(622.0f, (s32)(((s8 *)Msg_GetText(option_bss_004A10E4[0] + 0x3C))), 17.0f,
                    1.0f, 2, *(u32 *)&col);
        }
        break;
    }
    case 3: {
        u32 i;
        L *l;
        s8 *q;

        Ui_DrawItemIcon(1, 1, 2, option_bss_004A10E8[0]);
        l = ((R *)MenuLayout_Get(5))->x8;
        q = MenuLayout_GetSub(5);
        for (i = 0; i < l->n; i++) {
            if (l->arr) {
                E_Hud_Draw *e = &l->arr[i];

                if (e->x4 == 0x1068) {
                    Ui_DrawElem(e, q + e->x0 * 8);
                }
            }
        }
        if (option_bss_004A10D4[0] != 5) {
            Color col;

            *(u32 *)&col = 0x80FFFFFF;
            Text_Draw(622.0f, (s32)(((s8 *)Msg_GetText(option_bss_004A10E8[0] + 0x46))), 17.0f,
                    1.0f, 2, *(u32 *)&col);
        }
        break;
    }
    case 5:
        Ui_DrawItemIcon(0, 1, 3, option_bss_004A10E0[0]);
        Ui_DrawItemIcon(0, 1, 3, option_bss_004A10E4[0]);
        Ui_DrawItemIcon(0, 1, 2, option_bss_004A10E8[0]);
        break;
    }
    Menu_DrawFrame(1, 4 - option_sbss_00202130, option_bss_004A10D0[0], option_sdata_00201D1C);
    Menu_DrawBackground(0);
}

void Option_DrawFrame(u8 *arg0) {
    Qword a;
    Qword b;
    u32 i;
    UiList *l;
    s32 base;

    a = option_data_001F2D80[0];
    b = option_data_001F2D90[0];
    if (option_sbss_00202130 != 0) {
        l = ((Res *)MenuLayout_Get(3))->list;
        base = (s32)MenuLayout_GetSub(3);
        for (i = 0; i < l->n; i++) {
            Ui_DrawList((void *)(&l->items[i]), (void *)(base + l->items[i].x0i * 8),
                    (void *)(CreditsProc_DrawText), (s32)(0));
        }
        Menu_DrawBackground(0);
        if (arg0[8] == 6) {
            if (D_0020212F < 0xC) {
                D_0020212F = 0;
            } else {
                D_0020212F -= 0xC;
            }
        } else {
            D_0020212F += 0xC;
            if (D_0020212F > 0x60) {
                D_0020212F = 0x60;
            }
        }
        Ui_DrawSpriteRotated(0, 0.0f, &a, &b, &option_sbss_0020212C, 0);
        Ui_BeginSprites();
    }
}

const u8 option_rodata_001FD000[0x10] __attribute__((aligned(8))) = "\225\220\212\355\225\317\215X";
const u8 option_rodata_001FD010[0x10] __attribute__((aligned(8))) = "\203C\203x\203\223\203g";
const u8 option_rodata_001FD020[0x10] __attribute__((aligned(8))) = "\203\201\203j\203\205\201[";
const u8 option_rodata_001FD030[0x10] __attribute__((aligned(8))) =
        "\203V\203\207\201[\203g\203J\203b\203g";
const u8 option_rodata_001FD040[0x8] = "\203|\201[\203Y";
const u8 option_rodata_001FD048[0x8] = "";
const u8 option_rodata_001FD050[0x8] = "\215U\214\202";
const u8 option_rodata_001FD058[0x10] __attribute__((aligned(8))) =
        "\215U\214\202\201E\012\217e\211\360\217\234";
const u8 option_rodata_001FD068[0x10] __attribute__((aligned(8))) =
        "\215U\214\202\201E\224\255\216\313";
const u8 option_rodata_001FD078[0x10] __attribute__((aligned(8))) =
        "\220\371\211\361\201E\216\213\223_";
const u8 option_rodata_001FD088[0x8] = "\215\266\220\371\211\361";
const u8 option_rodata_001FD090[0x70] __attribute__((aligned(8))) =
        "\211E\220\371\211\361\000\000ON\000\000\000\000\000\000OFF\000\000\000\000\000\000\000\000\000\000\000\000\000\004\006\005\007\010\011\012\013\001\001\015\014\017\024\006\025\007\010\011\012\013\000\000\015\014\017\020\022\021\022\010\011\012\013\001\001\015\014\002\020\022\021\022\010\011\012\013\001\001\015\014\002\020\022\021\022\010\011\012\013\000\000\015\014\023\020\022\021\022\010\011\012\013\000\000\015\014\023";

void Option_Update(O_Option_Update *arg0) {
    Option_Open(arg0);
    if (arg0->x0 == 0x16) {
        switch (option_bss_004A10D4[0]) {
        case 0:
            if (option_sbss_00202130 != 0) {
                arg0->xC = 4;
            } else {
                arg0->xC = 0;
            }
            Option_MainMenu(arg0);
            break;
        case 1:
            arg0->xC = 1;
            Option_SoundSetting(arg0);
            break;
        case 2:
            arg0->xC = 2;
            Option_ControllerSetting(arg0);
            break;
        case 3:
            arg0->xC = 3;
            Option_ScreenSetting(arg0);
            break;
        case 4:
            Option_QuitGame(arg0);
            break;
        case 5:
            if (!(option_bss_004A10D8[0] <= 12.0f)) {
                if (option_bss_004A10DC[0].b1) {
                    arg0->x14.b0 = 1;
                } else {
                    arg0->x8 = MenuStack_Pop();
                    arg0->x4 = 0;
                    arg0->x0 = 0x1A;
                }
                UiAnim_SetVisible(0xD, 0, 0);
            }
            break;
        }
    }
}

void Option_QuitGame(Rec10h *o) {
    s32 fl;
    s32 v;

    UiAnim_SetTarget(0xD, 0, option_bss_004A10D0[0]);
    if (option_bss_004A10D8[0] <= 10.0f) {
        return;
    }
    fl = o->x4;
    if (fl & 0x2000) {
        Snd_StopAll();
        Snd_PlaySe(0x69, o->xE);
        o->xA = 2;
        o->xB = 0;
        option_bss_004A10D4[0] = 5;
        option_bss_004A10D8[0] = 0;
        ((Flags8 *)option_bss_004A10DC)[0].f.b1 = 1;
        if (((Flags8 *)option_bss_004A10DC)[0].f.b4) {
            v = D_004A1075[0] * 2;
            if (v > 0x7F) {
                v = 0x7F;
            }
            Snd_SetSeVolume(v);
            Snd_SetFlagEC15();
        } else {
            Snd_SetSeVolume(0x7F);
        }
    } else if (fl & 0x4000) {
        Snd_PlaySe(0x68, o->xE);
        o->xA = 2;
        o->xB = 0;
        option_sbss_00202128 = 2;
        option_bss_004A10D4[0] = 0;
    }
    UiAnim_SetTarget(0xD, 0, option_bss_004A10D0[0]);
}

void Option_ScreenSetting(Rec10e *o) {
    s32 cur;
    u32 old;
    s32 b;

    cur = option_bss_004A10E8[0];
    old = cur;
    UiAnim_SetTarget(0xD, 0, option_bss_004A10D0[0]);
    if (option_bss_004A10D8[0] > 20.0f) {
        UiAnim_SetVisible(0xB, 1, 0);
        UiAnim_SetVisible(0xC, 1, 0);
    } else {
        return;
    }
    if (UiAnim_IsDone(0xB)) {
        b = o->x4;
        switch (option_bss_004A10E8[0]) {
        case 0:
            if (b & 0x20) {
                D_004A1073[0] = !D_004A1073[0];
                Snd_PlaySe(0x6A, o->xE);
            }
            if (o->x4 & 0x80) {
                D_004A1073[0] = !D_004A1073[0];
                Snd_PlaySe(0x6A, o->xE);
            }
            break;
        case 1:
            if (b & 0x20) {
                if (D_004A1077[0] < 5) {
                    D_004A1077[0]++;
                } else {
                    D_004A1077[0] = 0;
                }
                Snd_PlaySe(0x6A, o->xE);
            }
            if (o->x4 & 0x80) {
                if (D_004A1077[0] > 0) {
                    D_004A1077[0]--;
                } else {
                    D_004A1077[0] = 5;
                }
                Snd_PlaySe(0x6A, o->xE);
            }
            break;
        }
    }
    if (o->x4 & 0x4000) {
        if (UiAnim_SetTarget(0xB, 1, -4.0f) && UiAnim_SetTarget(0xC, 1, 0.0f)) {
            Snd_PlaySe(0x68, o->xE);
            option_bss_004A10D4[0] = 0;
            option_sbss_00202128 = 2;
            return;
        }
    }
    b = o->x4;
    if (b & 0x10) {
        option_bss_004A10C0[0] = 0;
        cur--;
        option_bss_004A10C8[0] = 0;
        option_bss_004A10C4[0] = 0;
        o->x4 &= ~0x10;
    } else if (b & 0x40) {
        option_bss_004A10C0[0] = 0;
        cur++;
        option_bss_004A10C8[0] = 0;
        option_bss_004A10C4[0] = 0;
        o->x4 &= ~0x40;
    }
    if (!UiAnim_SetTarget(0xB, 0, option_bss_004A10E8[0])) {
        option_bss_004A10E8[0] = old;
        return;
    }
    if (option_bss_004A10E8[0] != cur) {
        Snd_PlaySe(0x66, o->xE);
    }
    option_bss_004A10E8[0] = (cur + 2) % 2;
    UiAnim_SetTarget(0xC, 0, option_bss_004A10E8[0]);
}

void Option_ControllerSetting(Rec10e *o) {
    s32 cur;
    u32 old;
    s32 b;

    cur = option_bss_004A10E4[0];
    old = cur;
    UiAnim_SetTarget(0xD, 0, option_bss_004A10D0[0]);
    if (option_bss_004A10D8[0] > 20.0f) {
        UiAnim_SetVisible(0xB, 1, 0);
        UiAnim_SetVisible(0xC, 1, 0);
    } else {
        return;
    }
    if (UiAnim_IsDone(0xB)) {
        switch (option_bss_004A10E4[0]) {
        case 0:
            if (o->x4 & 0x20) {
                option_bss_004A1078[0] = !option_bss_004A1078[0];
                Snd_PlaySe(0x6A, o->xE);
            }
            if (o->x4 & 0x80) {
                option_bss_004A1078[0] = !option_bss_004A1078[0];
                Snd_PlaySe(0x6A, o->xE);
            }
            break;
        case 1:
            if (o->x4 & 0x20) {
                if (D_004A1072[0] < 2) {
                    D_004A1072[0]++;
                } else {
                    D_004A1072[0] = 0;
                }
                Snd_PlaySe(0x6A, o->xE);
            }
            if (o->x4 & 0x80) {
                if (D_004A1072[0] > 0) {
                    D_004A1072[0]--;
                } else {
                    D_004A1072[0] = 2;
                }
                Snd_PlaySe(0x6A, o->xE);
            }
            break;
        case 2:
            if ((o->x4 & 0x20) && option_bss_004A1070[0] < 0x40) {
                Snd_PlaySe(0x6A, o->xE);
                option_bss_004A1070[0]++;
            }
            if ((o->x4 & 0x80) && option_bss_004A1070[0] > 0) {
                Snd_PlaySe(0x6A, o->xE);
                option_bss_004A1070[0]--;
            }
            break;
        }
    }
    if (o->x4 & 0x4000) {
        if (UiAnim_SetTarget(0xB, 1, -4.0f) && UiAnim_SetTarget(0xC, 1, 1.0f)) {
            Snd_PlaySe(0x68, o->xE);
            option_bss_004A10D4[0] = 0;
            option_sbss_00202128 = 2;
            return;
        }
    }
    b = o->x4;
    if (b & 0x10) {
        option_bss_004A10C0[0] = 0;
        cur--;
        option_bss_004A10C8[0] = 0;
        option_bss_004A10C4[0] = 0;
        o->x4 &= ~0x10;
    } else if (b & 0x40) {
        option_bss_004A10C0[0] = 0;
        cur++;
        option_bss_004A10C8[0] = 0;
        option_bss_004A10C4[0] = 0;
        o->x4 &= ~0x40;
    }
    if (!UiAnim_SetTarget(0xB, 0, option_bss_004A10E4[0])) {
        option_bss_004A10E4[0] = old;
        return;
    }
    if (option_bss_004A10E4[0] != cur) {
        Snd_PlaySe(0x66, o->xE);
    }
    option_bss_004A10E4[0] = (cur + 3) % 3;
    UiAnim_SetTarget(0xC, 0, option_bss_004A10E4[0]);
}

void Option_SoundSetting(Rec10e *o) {
    s32 cur;
    u32 old;
    s32 b;
    s32 v;

    cur = option_bss_004A10E0[0];
    old = cur;
    UiAnim_SetTarget(0xD, 0, option_bss_004A10D0[0]);
    if (option_bss_004A10D8[0] <= 20.0f) {
        return;
    }
    if (((Flags8 *)option_bss_004A10DC)[0].f.b5) {
        if (Snd_CountActiveVoices()) {
            UiAnim_SetVisible(0xB, 1, 0);
            UiAnim_SetTarget(0xB, 0, option_bss_004A10E0[0]);
            return;
        }
        ((Flags8 *)option_bss_004A10DC)[0].f.b5 = 0;
    }
    if (UiAnim_IsDone(0xB)) {
        switch (option_bss_004A10E0[0]) {
        case 0:
            if (o->x4 & 0x20) {
                D_004A1071[0]++;
                Snd_PlaySe(0x6A, o->xE);
            }
            if (o->x4 & 0x80) {
                if (D_004A1071[0] > 0) {
                    D_004A1071[0]--;
                } else {
                    D_004A1071[0] = 2;
                }
                Snd_PlaySe(0x6A, o->xE);
            }
            D_004A1071[0] = D_004A1071[0] % 3u;
            switch (D_004A1071[0]) {
            case 0:
                Snd_SetOutputMode(0);
                break;
            case 1:
                Snd_SetOutputMode(1);
                break;
            case 2:
                Snd_SetOutputMode(2);
                break;
            }
            break;
        case 1:
            if ((o->x4 & 0x20) && option_bss_004A1074[0] < 0x40) {
                Snd_PlaySe(0x6A, o->xE);
                option_bss_004A1074[0]++;
            }
            if ((o->x4 & 0x80) && option_bss_004A1074[0] > 0) {
                Snd_PlaySe(0x6A, o->xE);
                option_bss_004A1074[0]--;
            }
            v = option_bss_004A1074[0] * 2;
            if (v > 0x7F) {
                v = 0x7F;
            }
            Snd_SetBgmVolume(v);
            break;
        case 2:
            if ((o->x4 & 0x20) && D_004A1075[0] < 0x40) {
                Snd_PlaySe(0x6A, o->xE);
                D_004A1075[0]++;
            }
            if ((o->x4 & 0x80) && D_004A1075[0] > 0) {
                Snd_PlaySe(0x6A, o->xE);
                D_004A1075[0]--;
            }
            v = D_004A1075[0] * 2;
            if (v > 0x7F) {
                v = 0x7F;
            }
            Snd_SetSeVolume(v);
            break;
        }
    }
    if (o->x4 & 0x4000) {
        if (UiAnim_SetTarget(0xB, 1, -4.0f)) {
            Snd_PlaySe(0x68, o->xE);
            option_bss_004A10D4[0] = 0;
            option_sbss_00202128 = 2;
            return;
        }
    }
    b = o->x4;
    if (b & 0x10) {
        option_bss_004A10C0[0] = 0;
        cur--;
        option_bss_004A10C8[0] = 0;
        option_bss_004A10C4[0] = 0;
        o->x4 &= ~0x10;
    } else if (b & 0x40) {
        option_bss_004A10C0[0] = 0;
        cur++;
        option_bss_004A10C8[0] = 0;
        option_bss_004A10C4[0] = 0;
        o->x4 &= ~0x40;
    }
    if (!UiAnim_SetTarget(0xB, 0, option_bss_004A10E0[0])) {
        option_bss_004A10E0[0] = old;
        return;
    }
    if (cur != option_bss_004A10E0[0]) {
        Snd_PlaySe(0x66, o->xE);
    }
    option_bss_004A10E0[0] = (cur + 3) % 3;
}

static inline s32 UiAnim_SetTargetTo(f32 v, s32 i, s32 k) {
    return UiAnim_SetTarget(i, k, v);
}

static inline void fill(void) {
    UiAnim *p;
    s32 i;
    s32 n;

    UiAnim_Get(13, &p);
    n = p->x10;
    for (i = 0; i < n; i++) {
        option_lerp_bss_004A10B0[i] = p->x28 - i;
    }
}

void Option_MainMenu(O_Option_MainMenu *a0) {
    s32 cur;
    s32 nxt;
    s32 flags;
    s32 v;
    Rec20a q;
    Arg_Option_MainMenu a;

    option_bss_004A1088[0] = 0;
    option_bss_004A1080[0] = 0x2B;
    option_bss_004A1084[0] = 3;
    D_004A1090[0] = 1.0f;
    option_bss_004A108C[0] = 0;
    cur = option_bss_004A10D0[0];
    nxt = cur;
    if (!((F_Option_MainMenu *)option_bss_004A10DC)[0].b3) {
        flags = a0->x4;
        if (flags & 0x2000) {
            Snd_PlaySe(0x67, a0->xE);
            switch (option_bss_004A10D0[0]) {
            case 0:
                option_bss_004A10D4[0] = 1;
                option_bss_004A10E0[0] = 0;
                q = (*(Rec20a *)option_data_001F2D10);
                a.p = option_data_001F2D00;
                a.n = 3;
                a.fn = Option_MapKeyTypeE;
                a.a = Option_MapKeyTypeB;
                a.b = 0;
                a.cb = 0;
                a.f = option_data_001F2AC0[0];
                UiAnim_SetColor(11, &q, &a);
                UiAnim_SetTargetTo(0.0f, 11, 0);
                UiAnim_SetVisible(11, 0, 0);
                ((F_Option_MainMenu *)option_bss_004A10DC)[0].b4 = 1;
                ((F_Option_MainMenu *)option_bss_004A10DC)[0].b5 = 1;
                v = D_004A1075[0] * 2;
                if (v > 0x7F) {
                    v = 0x7F;
                }
                Snd_SetAllPortVolume(0x7F);
                Snd_SetSeVolume(v);
                break;
            case 1:
                option_bss_004A10D4[0] = 2;
                option_bss_004A10E4[0] = 0;
                Option_ResetLayoutB();
                break;
            case 2:
                option_bss_004A10D4[0] = 3;
                option_bss_004A10E8[0] = 0;
                Option_ResetLayoutA();
                break;
            case 3:
                option_bss_004A10D4[0] = 4;
                MenuProc_Run(option_bss_004A1080);
                a0->xA = 1;
                break;
            }
            option_bss_004A10D8[0] = 0.0f;
            if (option_sbss_00202128 == 0) {
                fill();
            }
            option_sbss_00202128 = 1;
            return;
        } else if (flags & 0x4000) {
            Snd_PlaySe(0x69, a0->xE);
            option_bss_004A10D8[0] = 0.0f;
            option_bss_004A10D4[0] = 5;
            if (option_sbss_00202128 == 0) {
                fill();
            }
            option_sbss_00202128 = 3;
            UiAnim_SetVisible(13, 0, 1);
            Strm_SetFadeStep(-0x666);
            if (((F_Option_MainMenu *)option_bss_004A10DC)[0].b4) {
                v = D_004A1075[0] * 2;
                if (v > 0x7F) {
                    v = 0x7F;
                }
                Snd_SetSeVolume(v);
                Snd_SetFlagEC15();
            } else {
                Snd_SetSeVolume(0x7F);
            }
            return;
        } else if (flags & 0x10) {
            if (option_sbss_00202128 == 0) {
                nxt = cur - 1;
                a0->x4 = flags & ~0x10;
            }
        } else if (flags & 0x40) {
            if (option_sbss_00202128 == 0) {
                nxt = cur + 1;
                a0->x4 = flags & ~0x40;
            }
        }
    }
    if (!UiAnim_SetTargetTo(*(volatile s32 *)option_bss_004A10D0, 13, 0)) {
        option_bss_004A10D0[0] = cur;
        return;
    }
    if (nxt != option_bss_004A10D0[0]) {
        Snd_PlaySe(0x66, a0->xE);
    }
    v = 4 - option_sbss_00202130;
    option_bss_004A10D0[0] = (nxt + v) % v;
}

void Option_Open(O_Option_Open *p) {
    Rec20a q;
    Rec1ca a;

    switch (p->x0) {
    case 0x19:
        option_bss_004A10D8[0] = 0.0f;
        option_bss_004A10D4[0] = 0;
        option_bss_004A10D0[0] = 1;
        option_bss_004A10C0[0] = 0;
        ((f32 *)option_bss_004A10C8)[0] = 0.0f;
        ((f32 *)option_bss_004A10C4)[0] = 0.0f;
        ((F_Option_MainMenu *)option_bss_004A10DC)[0].b2 = 0;
        ((F_Option_MainMenu *)option_bss_004A10DC)[0].b1 = 0;
        ((F_Option_MainMenu *)option_bss_004A10DC)[0].b4 = 0;
        ((F_Option_MainMenu *)option_bss_004A10DC)[0].b5 = 1;
        option_sbss_00202128 = 0;
        q = (*(Rec20a *)option_data_001F2CE0);
        q.f[5] = option_data_001F2A90[0];
        a.p = option_data_001F2CD0;
        a.n = 4 - option_sbss_00202130;
        a.fn = Option_MapKeyTypeF;
        a.f = option_data_001F2A90[0];
        a.a = 0;
        a.b = 0;
        a.cb = Option_LerpLayout;
        UiAnim_SetColor(13, &q, &a);
        UiAnim_SetTargetTo(0.0f, 13, 0);
        UiAnim_SetVisible(13, 0, 1);
        if (option_sbss_00202130) {
            MenuProc_Set(1.0f, option_bss_004A1080, 0x2C, 2, OptionProc_Back, 0);
            MenuProc_Run(option_bss_004A1080);
            ((F_Option_MainMenu *)option_bss_004A10DC)[0].b3 = 1;
            p->xA = 1;
        }
        if (option_sbss_00202130) {
            p->xC = 4;
        } else {
            p->xC = 0;
        }
        break;
    case 0x1B:
        break;
    case 0:
        UiAnim_SetVisible(13, 1, 1);
        break;
    case 0x16:
        break;
    case 0x1A:
        break;
    case 0x1C:
        break;
    case 0x1E:
        Strm_Stop();
        break;
    }
    option_bss_004A10D8[0] += 1.0f;
    option_bss_004A10C0[0] += 5;
    option_bss_004A10C0[0] %= 180;
    ((f32 *)option_bss_004A10C4)[0] = 10.0f * sinf(PI * option_bss_004A10C0[0] / 180.0f);
    ((f32 *)option_bss_004A10C8)[0] = -10.0f * sinf(PI * option_bss_004A10C0[0] / 180.0f);
}

void Option_ResetLayoutA(void) {
    Q2_Option_ResetLayoutA q;
    Rec1ca a;

    q = (*(Q2_Option_ResetLayoutA *)option_data_001F2D60);
    a.p = &option_sdata_00201D10;
    a.n = 2;
    a.fn = Option_MapKeyTypeC;
    a.f = option_data_001F2AC0[0];
    a.a = 0;
    a.b = 0;
    a.cb = 0;
    UiAnim_SetColor(11, &q, &a);
    UiAnim_SetTargetTo(0.0f, 11, 0);
    UiAnim_SetVisible(11, 0, 0);
    q.w[5] = 0;
    q.p[7] = OptionProc_DrawKeyAssign;
    q.w[2] = 8;
    q.p[3] = option_data_001F2B00;
    q.w[4] = 4;
    a.p = &option_sdata_00201D18;
    a.n = 1;
    a.fn = 0;
    a.f = option_data_001F2B00[0];
    a.a = 0;
    UiAnim_SetColor(12, &q, &a);
    UiAnim_SetTargetTo(1.0f, 12, 0);
    UiAnim_SetVisible(12, 0, 0);
}

void Option_ResetLayoutB(void) {
    Q2_Option_ResetLayoutB q;
    Arg_Option_ResetLayoutB a;

    q = (*(Q2_Option_ResetLayoutB *)option_data_001F2D40);
    a.p = option_data_001F2D30;
    a.n = 3;
    a.fn = Option_MapKeyTypeD;
    a.f = option_data_001F2AC0[0];
    a.cb = Option_MapKeyTypeA;
    a.a = 0;
    a.b = 0;
    UiAnim_SetColor(11, &q, &a);
    UiAnim_SetTargetTo(0.0f, 11, 0);
    UiAnim_SetVisible(11, 0, 0);
    q.w[2] = 8;
    q.f[5] = 1.0f;
    q.p[3] = option_data_001F2B20;
    q.w[4] = 4;
    a.p = &option_sdata_00201D08;
    a.n = 1;
    a.fn = 0;
    a.f = option_data_001F2B20[0];
    a.cb = 0;
    UiAnim_SetColor(12, &q, &a);
    UiAnim_SetTargetTo(1.0f, 12, 0);
    UiAnim_SetVisible(12, 0, 0);
}

s32 Option_MapKeyTypeA(s32 x) {
    switch (x) {
    case 0:
    case 1:
        return 4;
    case 2:
        return 0;
    }
    return 0;
}

s32 Option_MapKeyTypeB(s32 x) {
    switch (x) {
    case 0:
        return 0;
    case 1:
    case 2:
        return 8;
    }
    return 0;
}

s32 Option_MapKeyTypeC(s32 x) {
    switch (x) {
    case 0:
    case 1:
        return option_sdata_00201CF8[x];
    }
    return 0;
}

s32 Option_MapKeyTypeD(s32 x) {
    switch (x) {
    case 0:
    case 1:
    case 2:
        return option_data_001F2B70[x];
    }
    return 0;
}

s32 Option_MapKeyTypeE(s32 x) {
    switch (x) {
    case 0:
    case 1:
    case 2:
        return option_data_001F2B60[x];
    }
    return 0;
}

s32 D_001F2B40[0x4] = { (s32)str_sound_setting_001FCE08, (s32)option_rodata_001FCE18,
    (s32)option_rodata_001FCE30, (s32)option_rodata_001FCE50 };

s32 Option_MapKeyTypeF(s32 x) {
    switch (x) {
    case 0:
    case 1:
    case 2:
    case 3:
        return D_001F2B40[x];
    }
    return 0;
}

void OptionProc_DrawKeyAssign(s8 *o, s32 unused, u32 id, s8 *p) {
    Float6 t;
    ColorWord col;
    s32 k;
    s32 dx;
    s32 *str;
    f32 sc;
    s32 on;

    on = *(s32 *)(p + 8);
    t = option_data_001F2CB0.v[0];
    if (on != 0) {
        if (id < 200) {
            t.x = *(f32 *)(o + 0x30);
            t.y = *(f32 *)(o + 0x34);
            Ui_DrawSprite(*(s32 *)(o + 0x28), o, o + 0x10, o + 0x2C, &t, 0);
        } else if (id == 301) {
            if (D_004A1077[0] == 0 || D_004A1077[0] == 1) {
                t.x = *(f32 *)(o + 0x30);
                t.y = *(f32 *)(o + 0x34);
                Ui_DrawSprite(*(s32 *)(o + 0x28), o, o + 0x10, o + 0x2C, &t, 0);
            }
        } else if (id == 300) {
            if ((u32)(D_004A1077[0] - 2) <= 2 || D_004A1077[0] == 5) {
                t.x = *(f32 *)(o + 0x30);
                t.y = *(f32 *)(o + 0x34);
                Ui_DrawSprite(*(s32 *)(o + 0x28), o, o + 0x10, o + 0x2C, &t, 0);
            }
        } else {
            k = option_rodata_001FCFE8[D_004A1077[0]][id];
            dx = -2;
            if (k == 16) {
                sc = 0.95f;
            } else {
                sc = 1.0f;
            }
            col.w = 0x80808080;
            col.b[3] = *(u8 *)(o + 0x2F) * 2;
            *(f32 *)(o + 0x3C) += 1.0f;
            str = &option_data_001F2BB0[k];
            if (strlen((void *)(*str)) > 8) {
                if (k == 1) {
                    dx = -3;
                }
                if (k == 4 || k == 5) {
                    dx = -7;
                }
                Text_DrawScaledH(
                        *(f32 *)(o + 0x38), *(f32 *)(o + 0x3C), sc, dx, (void *)(*str), 1, col.w);
            } else {
                Text_Draw(*(f32 *)(o + 0x38), (s32)((void *)(*str)), *(f32 *)(o + 0x3C), 1.0f, 1,
                        col.w);
            }
        }
    }
}

void OptionProc_DrawSound(A_OptionProc_DrawSound *o, s32 unused, u32 kind, OptionRow *b) {
    Word1b col;
    Rec18a s;
    s32 h;
    s32 r;
    Rec30f *e;

    h = b->x8;
    s = option_data_001F2C90.v;
    col.c.r = col.c.g = col.c.b = 0x80;
    col.c.a = 0x40;
    if (h != 0) {
        if (kind < 0xC8) {
            s.x = o->x30;
            s.y = o->x34;
            col = o->x2C;
            Ui_DrawSprite(o->x28, o->v0, o->v10, &col, &s, 0);
            return;
        }
        r = UiAnim_IsDone(0xB);
        switch (kind) {
        case 0xC8:
            if (b->x4 == 0xFA4) {
                e = ((P *)MenuLayout_GetSub(0))->x94;
                s.x = o->x38;
                s.y = o->x3C;
                Ui_DrawSprite(e->x4, e->v10, e->v20, &o->x2C, &s, 0);
            }
            break;
        case 0xC9:
            col.w = 0x80808080;
            col.c.a = o->x2C.c.a * 2;
            Text_Draw(o->x38, h, o->x3C, 0.83333331f, 0, col.w);
            break;
        case 0xCA:
            col.w = 0x80808080;
            col.c.a = o->x2C.c.a * 2;
            if (b->x0 == 0) {
                Text_Draw(o->x38, option_sdata_00201D00[!D_004A1073[0]], o->x3C, 0.83333331f, 1,
                        col.w);
            } else if (b->x0 == 1) {
                Text_Draw(
                        o->x38, option_data_001F2B90[D_004A1077[0]], o->x3C, 0.83333331f, 1, col.w);
            }
            break;
        case 0xCB:
            if (r != 0 && b->x4 == 0xFA4) {
                e = &((P *)MenuLayout_GetSub(0))->x84[1];
                s.x = o->x38 + ((f32 *)option_bss_004A10C8)[0];
                s.y = o->x3C;
                Ui_DrawSprite(e->x4, e->v10, e->v20, &col, &s, 1);
            }
            break;
        case 0xCC:
            if (r != 0 && b->x4 == 0xFA4) {
                e = ((P *)MenuLayout_GetSub(0))->x84;
                s.x = o->x38 + ((f32 *)option_bss_004A10C4)[0];
                s.y = o->x3C;
                Ui_DrawSprite(e->x4, e->v10, e->v20, &col, &s, 1);
            }
            break;
        case 0x190:
            s.x = o->x30;
            s.y = o->x34;
            Ui_DrawSprite(o->x28, o->v0, o->v10, &o->x2C, &s, 0);
            break;
        }
    }
}

void OptionProc_DrawScreen(A191110_OptionProc_DrawScreen *o, s32 unused, u32 kind, OptionRow *b) {
    Word1b col;
    Rec18a s;
    s32 h;
    s32 alpha;
    s32 r;
    Rec30f *e;

    h = b->x8;
    s = option_data_001F2C70.v;
    alpha = 0x40;
    col.c.r = col.c.g = col.c.b = 0x80;
    col.c.a = alpha;
    if (h != 0) {
        if (kind < 0xC8) {
            s.x = o->x30;
            s.y = o->x34;
            Ui_DrawSprite(o->x28, o->v0, o->v10, &o->x2C, &s, 0);
            return;
        }
        if (b->x0 == 2) {
            alpha = option_bss_004A1070[0];
        }
        r = UiAnim_IsDone(0xB);
        switch (kind) {
        case 0xC8:
            if (b->x4 == 0xFA4) {
                e = ((P191110 *)MenuLayout_GetSub(0))->x94;
                s.x = o->x38;
                s.y = o->x3C;
                Ui_DrawSprite(e->x4, e->v10, e->v20, &o->x2C, &s, 0);
            }
            break;
        case 0xC9:
            col.w = 0x80808080;
            col.c.a = o->x2C.c.a * 2;
            Text_Draw(o->x38, h, o->x3C, 0.83333331f, 0, col.w);
            break;
        case 0xCA:
            col.w = 0x80808080;
            col.c.a = o->x2C.c.a * 2;
            if (b->x0 == 0) {
                Text_Draw(o->x38, option_sdata_00201D00[!option_bss_004A1078[0]], o->x3C,
                        0.83333331f, 1, col.w);
            } else if (b->x0 == 1) {
                Text_Draw(
                        o->x38, option_data_001F2B80[D_004A1072[0]], o->x3C, 0.83333331f, 1, col.w);
            }
            break;
        case 0xCB:
            if (r != 0 && b->x4 == 0xFA4) {
                e = &((P191110 *)MenuLayout_GetSub(0))->x84[1];
                s.x = o->x38 + ((f32 *)option_bss_004A10C8)[0];
                s.y = o->x3C;
                Ui_DrawSprite(e->x4, e->v10, e->v20, &col, &s, 1);
            }
            break;
        case 0xCC:
            if (r != 0 && b->x4 == 0xFA4) {
                e = ((P191110 *)MenuLayout_GetSub(0))->x84;
                s.x = o->x38 + ((f32 *)option_bss_004A10C4)[0];
                s.y = o->x3C;
                Ui_DrawSprite(e->x4, e->v10, e->v20, &col, &s, 1);
            }
            break;
        }
        Option_DrawSliderValue(o, kind, alpha);
    }
}

void OptionProc_DrawController(
        A191110_OptionProc_DrawScreen *o, s32 unused, u32 kind, OptionRow *b) {
    Word1b col;
    Rec18a s;
    s32 h;
    s32 alpha;
    s32 r;
    Rec30f *e;

    h = b->x8;
    s = option_data_001F2C50.v;
    alpha = 0x40;
    col.c.r = col.c.g = col.c.b = 0x80;
    col.c.a = alpha;
    if (h != 0) {
        if (kind < 0xC8) {
            s.x = o->x30;
            s.y = o->x34;
            Ui_DrawSprite(o->x28, o->v0, o->v10, &o->x2C, &s, 0);
            return;
        }
        if (b->x0 == 1) {
            alpha = option_bss_004A1074[0];
        }
        if (b->x0 == 2) {
            alpha = D_004A1075[0];
        }
        r = UiAnim_IsDone(0xB);
        switch (kind) {
        case 0xC8:
            if (b->x4 == 0xFA4) {
                e = ((P191110 *)MenuLayout_GetSub(0))->x94;
                s.x = o->x38;
                s.y = o->x3C;
                Ui_DrawSprite(e->x4, e->v10, e->v20, &o->x2C, &s, 0);
            }
            break;
        case 0xC9:
            col.w = 0x80808080;
            col.c.a = o->x2C.c.a * 2;
            Text_Draw(o->x38, h, o->x3C, 0.83333331f, 0, col.w);
            break;
        case 0xCA:
            col.w = 0x80808080;
            col.c.a = o->x2C.c.a * 2;
            Text_Draw(o->x38, option_data_001F2B50[D_004A1071[0]], o->x3C, 0.83333331f, 1, col.w);
            break;
        case 0xCB:
            if (r != 0 && b->x4 == 0xFA4) {
                e = &((P191110 *)MenuLayout_GetSub(0))->x84[1];
                s.x = o->x38 + ((f32 *)option_bss_004A10C8)[0];
                s.y = o->x3C;
                Ui_DrawSprite(e->x4, e->v10, e->v20, &col, &s, 1);
            }
            break;
        case 0xCC:
            if (r != 0 && b->x4 == 0xFA4) {
                e = ((P191110 *)MenuLayout_GetSub(0))->x84;
                s.x = o->x38 + ((f32 *)option_bss_004A10C4)[0];
                s.y = o->x3C;
                Ui_DrawSprite(e->x4, e->v10, e->v20, &col, &s, 1);
            }
            break;
        }
        Option_DrawSliderValue(o, kind, alpha);
    }
}

void OptionProc_DrawMain(A_OptionProc_DrawMain *o, s32 unused, u32 kind, OptionRow *b) {
    Rec18a s;
    Col_OptionProc_DrawMain col;
    s32 h;

    h = b->x8;
    s = option_data_001F2C30.v;
    if (h == 0) {
        return;
    }
    if (kind < 200) {
        s.x = o->x30;
        s.y = o->x34;
        col = o->x2C;
        if (option_bss_004A10D4[0] != 0 && b->x4 == 0xFA2) {
            col.c.r = col.c.g = col.c.b = 0x40;
        }
        Ui_DrawSprite(o->x28, o->v0, o->v10, &col, &s, kind);
        return;
    }
    switch (kind) {
    case 200:
        col.w = 0x80808080;
        col.c.a = o->x2C.c.a * 2;
        o->x3C += 4.0f;
        if (strlen((void *)h) < 16) {
            o->x3C += 9.0f;
        }
        Text_Draw(o->x38, h, o->x3C, 0.83333331f, 0, col.w);
        break;
    }
}

void Option_DrawSliderValue(A191110_Option_DrawSliderValue *o, u32 kind, s32 alpha) {
    Word1b col;
    Rec18a s;
    Vec v10;
    Vec v0;
    s8 buf[0x400];
    f32 f;

    s = option_data_001F2C10.v;
    switch (kind) {
    case 0xCD:
        col.c.b = 0x40;
        col.c.r = 0x40;
        col.c.a = 0x40;
        f = 0.015625f * alpha;
        col.c.g = 0x60;
        Menu_DrawBackground(0);
        Ui_BeginSprites();
        GsPkt_BeginAD();
        GsPkt_SetReg(0x42, 0x48);
        GsPkt_Flush();
        s.x = o->x30;
        s.y = o->x34;
        v10 = o->v10;
        v0 = o->v0;
        o->v10.z = o->v10.z * f;
        o->v0.z = v0.x + f * (v0.z - v0.x);
        Ui_DrawSprite(o->x28, &o->v0, &o->v10, &col, &s, 0);
        o->v10 = v10;
        o->v0 = v0;
        Menu_DrawBackground(0);
        Ui_BeginSprites();
        GsPkt_BeginAD();
        GsPkt_SetReg(0x42, 0x44);
        GsPkt_Flush();
        break;
    case 0xCE:
        s.x = o->x30;
        s.y = o->x34;
        Ui_DrawSprite(o->x28, &o->v0, &o->v10, &o->x2C, &s, 0);
        break;
    case 0xCF:
        col.c.r = 0x80 - alpha;
        col.c.g = alpha + 0x80;
        col.c.b = alpha + 0x80;
        col.c.a = o->x2C.c.a * 2;
        if (alpha < 0x40) {
            sprintf(buf, option_rodata_001FD118);
        } else {
            sprintf(buf, option_rodata_001FD120);
        }
        Text_DrawScaledH(o->x38, o->x3C, 0.83333331f, -1, buf, 0, col.w);
        Menu_DrawBackground(0);
        break;
    }
}

/* .data */
s32 option_data_001F2B50[0x4] = { (s32)str_mono_001FCE60, (s32)str_stereo_001FCE68,
    (s32)option_rodata_001FCE70, 0 };

s32 option_data_001F2B60[0x4] = { (s32)str_sound_001FCE88, (s32)option_rodata_001FCE90,
    (s32)option_rodata_001FCEA0, 0 };

s32 option_data_001F2B70[0x4] = { (s32)option_rodata_001FCEB0, (s32)str_screen_ratio_001FCEC0,
    (s32)option_rodata_001FCED0, 0 };

s32 option_data_001F2B80[0x4] = { (s32)option_rodata_001FCEE0, (s32)str169_001FCEE8,
    (s32)option_rodata_001FCEF0, 0 };

s32 option_data_001F2B90[0x8] = { (s32)option_rodata_001FCF20, (s32)option_rodata_001FCF30,
    (s32)option_rodata_001FCF40, (s32)option_rodata_001FCF50, (s32)option_rodata_001FCF68,
    (s32)option_rodata_001FCF80, 0, 0 };

s32 option_data_001F2BB0[0x18] = { (s32)option_rodata_001FCF98, (s32)option_rodata_001FCFA0,
    (s32)option_rodata_001FCFB0, (s32)option_rodata_001FCFC0, (s32)option_rodata_001FCFC8,
    (s32)option_rodata_001FCFD8, (s32)option_rodata_001FCFE8, (s32)option_rodata_001FCFF0,
    (s32)option_rodata_001FCFF8, (s32)option_rodata_001FD000, (s32)option_rodata_001FD010,
    (s32)option_rodata_001FD020, (s32)option_rodata_001FD030, (s32)option_rodata_001FD040,
    (s32)option_rodata_001FD048, (s32)option_rodata_001FD050, (s32)option_rodata_001FD058,
    (s32)option_rodata_001FD068, (s32)option_rodata_001FD050, (s32)option_rodata_001FD078,
    (s32)option_rodata_001FD088, (s32)option_rodata_001FD090, 0, 0 };

U_gOptionData_001F2C10 option_data_001F2C10 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };
U_gOptionData_001F2C30 option_data_001F2C30 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };
U_gOptionData_001F2C50 option_data_001F2C50 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };
U_gOptionData_001F2C70 option_data_001F2C70 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };
U_gOptionData_001F2C90 option_data_001F2C90 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };
U_gOptionData_001F2CB0 option_data_001F2CB0 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };
s32 option_data_001F2CD0[0x4] = { 0, 1, 2, 3 };

s32 option_data_001F2CE0[0x8] = { 5, 0, 0, (s32)option_data_001F2A90, 5, 0, 0,
    (s32)OptionProc_DrawMain };

s32 option_data_001F2D00[0x4] = { 0, 1, 2, 0 };

s32 option_data_001F2D10[0x8] = { 5, 1, 0, (s32)option_data_001F2AC0, 8, 0, 0,
    (s32)OptionProc_DrawController };

s32 option_data_001F2D30[0x4] = { 0, 1, 2, 0 };

s32 option_data_001F2D40[0x8] = { 5, 3, 0, (s32)option_data_001F2AC0, 8, 0, 0,
    (s32)OptionProc_DrawScreen };

s32 option_data_001F2D60[0x8] = { 5, 2, 0, (s32)option_data_001F2AC0, 8, 0, 0,
    (s32)OptionProc_DrawSound };

Qword option_data_001F2D80[0x1] = { { .f = { 0.0f, 0.0f, 640.0f, 480.0f } } };
Qword option_data_001F2D90[0x1] = { { .f = { 0.0f, 0.0f, 128.0f, 128.0f } } };
const s8 option_rodata_001FD118[0x8] = "%d\000\000\000\000\000\000";
const s8 option_rodata_001FD120[0x8] = "MAX\000\000\000\000\000";

s32 option_sdata_00201CF8[0x2] = { (s32)((u8 *)option_rodata_001FCEF0 + 0x10),
    (s32)((u8 *)option_rodata_001FCEF0 + 0x20) };

s32 option_sdata_00201D00[0x2] = { (s32)((u8 *)option_rodata_001FD090 + 0x8),
    (s32)((u8 *)option_rodata_001FD090 + 0x10) };
