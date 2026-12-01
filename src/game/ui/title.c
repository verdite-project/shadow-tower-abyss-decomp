#include "common.h"
#include "m2c.h"
#include "game/core.h"
#include "game/save.h"
#include "game/ui.h"
#include "game/ui_types.h"
#include "game/data.h"

typedef struct {
    char pad[0x14];
    unsigned char : 3;
    unsigned char f : 1;
} BF_14_3_1;

typedef struct {
    s32 idx;
    u8 pad4[0x38];
    u8 c0, c1, c2, c3;
} Item;

typedef struct {
    u32 n;
    Item *items;
} List;

typedef struct {
    u8 pad[0x8];
    List *list;
} Res;

typedef struct {
    s32 st;
    s32 fl;
    s8 x8;
} S;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 r : 5;
} F;

typedef UiArg Arg;

typedef struct {
    u8 p : 3;
    u8 v : 1;
} BF3;

typedef struct {
    u8 p : 5;
    u8 v : 1;
} BF5;

typedef struct {
    s32 pad[4];
    s32 f10[7];
    s32 pad2[1];
} St;

extern f32 D_004A4378[];
extern u8 title_bss_004A43AC[];
extern u8 D_004A43A2[];
extern char str_new_game_001F3380[0x10];
extern char str_load_game_001F3390[0x10];
extern Qword2 title_data_001F3360;
extern s16 title_bss_004A43A0[0x8];
extern s32 title_rodata_001FD8D0[];
extern Vec title_data_001F3310;
extern s32 title_bss_004A4360[0x4];
extern s32 title_bss_004A4364[];
extern void *title_bss_004A4368[];
extern s32 title_bss_004A436C[];
extern f32 title_bss_004A4370[0x8];
extern s32 title_bss_004A4390[0x4];
extern s32 title_bss_004A4394[];
extern f32 title_bss_004A4398[];

void TitleProc_Back(Rec10g *o);
void Title_HandleEvent(S *s);
void Title_Reset(void);
void TitleMenu_Select(P_TitleMenu_Update *p);
void TitleMenu_Open(s32 *arg0);

const s8 title_rodata_001FD890[0x20] = { 0x5c, 0x54, 0x41, 0x52, 0x47, 0x45, 0x54, 0x5c, 0x53, 0x54,
    0x41, 0x5f, 0x54, 0x49, 0x2e, 0x41, 0x44, 0x58, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0 };

s32 Title_CheckSaveData(void);
void Menu_SaveOptions(void);
void Snd_PlaySe(s32 a, u8 b);
Res *MenuLayout_Get(s32);
void *MenuLayout_GetSub(s32);
void Ui_DrawSpriteRotated(s32, f32, Vec *, Vec *, UiColor *, s32);
void Ui_DrawElem(u8 *, UiElementList *);
s32 UiAnim_SetTarget(f32, s32, s32);
s32 Strm_PlayFile(s32, s32, s32);
s8 *Save_GetSlotInfo(s32);
s64 Strm_GetParam(s32);

/* Title_LoadGame__ */

/* .bss, from the top down (CodeWarrior writes it in reverse) */
/* .bss */
s16 title_bss_004A43A0[0x8];
s32 title_bss_004A4390[0x4];
/* .bss */
f32 title_bss_004A4370[0x8];
s32 title_bss_004A4360[0x4];
s32 title_sbss_00202270;
s32 title_sbss_0020226C;
s32 title_sbss_00202268;
f32 title_sbss_00202264;
s32 title_sbss_00202260;
s32 title_sbss_0020225C;
s32 title_sbss_00202258;
s32 title_sbss_00202254;
s32 title_sbss_00202250;
s32 title_sbss_0020224C;
s32 title_sbss_00202248;
s32 title_sbss_00202244;
s32 title_sbss_00202240;
s32 title_sbss_0020223C;

extern s32 D_004A4374[];

static inline void go(void) {
    title_sbss_0020223C = 0x1E;
    if (title_sbss_0020224C) {
        SaveSys_SetPort(1);
        return;
    }
    if (title_sbss_00202248) {
        SaveSys_SetPort(0);
        return;
    }
    title_sbss_0020223C = 0x63;
}

void Title_LoadGame(Reccb *p) {
    s32 r;
    s32 v;

    if (p->x0 == 0x19) {
        title_sbss_00202250 = 0;
        title_sbss_00202258 = 5;
        title_sbss_00202254 = 0;
        title_sdata_00201D9C = 30.0f;
        title_sbss_0020223C = 0;
        title_sbss_00202260 = 0;
        title_sbss_0020225C = 0;
    }
    switch (title_sbss_0020223C) {
    case 0:
        title_sbss_0020223C = 1;
        title_sbss_0020224C = 0;
        title_sdata_00201D9C = 30.0f;
        title_sbss_00202248 = 0;
        title_sbss_00202244 = 0;
        title_sbss_00202240 = 0;
        break;
    case 1:
        v = Movie_Stop();
        if (title_sdata_00201D9C < 0.0f) {
            if (v == 0) {
                title_sbss_0020223C = 10;
            } else {
                title_sbss_0020223C = 2;
            }
        } else {
            title_sdata_00201D9C -= 1.0f;
        }
        break;
    case 2:
        if ((Movie_Stop() & 0xF) == 3) {
            title_sbss_0020223C = 3;
        } else {
            title_sbss_0020223C = 4;
        }
        break;
    case 3:
        v = Movie_Update(0);
        if (v > 0) {
            title_sbss_0020223C = 4;
            title_sbss_00202240 = (v & 2) != 0;
            title_sbss_00202248 = (v & 4) != 0;
        }
        break;
    case 4:
        if ((Movie_Stop() & 0xF0) == 0x30) {
            title_sbss_0020223C = 5;
        } else {
            title_sbss_0020223C = 6;
        }
        break;
    case 5:
        v = Movie_Update(1);
        if (v > 0) {
            title_sbss_0020223C = 6;
            title_sbss_00202244 = (v & 2) != 0;
            title_sbss_0020224C = (v & 4) != 0;
        }
        break;
    case 6:
        v = Movie_Stop();
        if ((v & 0xF) == 1 || (v & 0xF0) == 0x10) {
            go();
        } else if (title_sbss_00202240 || title_sbss_00202244) {
            go();
        } else if ((!SaveSys_GetCardKind(0) && SaveSys_GetSlotState(0) > 0x6E) ||
                   (!SaveSys_GetCardKind(1) && SaveSys_GetSlotState(1) > 0x6E)) {
            go();
        } else {
            title_sdata_00201D94 = 0x7D;
            title_sdata_00201D98 = -20.0f;
            if (!SaveSys_GetCardKind(1) && SaveSys_GetSlotState(1) < 0x6F) {
                title_sdata_00201D94 = 0x84;
            }
            if (!SaveSys_GetCardKind(0) && SaveSys_GetSlotState(0) < 0x6F) {
                if (title_sdata_00201D94 == 0x84) {
                    title_sdata_00201D94 = 0x87;
                    title_sdata_00201D98 = -35.0f;
                } else {
                    title_sdata_00201D94 = 0x83;
                }
            }
            title_sbss_0020223C = 0x14;
        }
        break;
    case 10:
        title_bss_004A436C[0] = 0;
        D_004A4374[0] = 0;
        title_bss_004A4360[0] = 0x7D;
        title_bss_004A4364[0] = 4;
        title_bss_004A4368[0] = TitleProc_Back;
        title_bss_004A4370[0] = 0.7916667f;
        D_004A4378[0] = -20.0f;
        MenuProc_Run(title_bss_004A4360);
        p->xB = 1;
        p->xA = 1;
        title_sbss_00202258 = 5;
        break;
    case 0x14:
        title_bss_004A436C[0] = 0;
        D_004A4374[0] = 0;
        title_bss_004A4364[0] = 4;
        title_bss_004A4360[0] = title_sdata_00201D94;
        title_bss_004A4368[0] = TitleProc_Back;
        title_bss_004A4370[0] = 0.8f;
        D_004A4378[0] = title_sdata_00201D98;
        MenuProc_Run(title_bss_004A4360);
        p->xB = 1;
        p->xA = 1;
        title_sbss_00202258 = 5;
        break;
    case 0x1E:
        title_sbss_0020223C = 0x63;
        break;
    case 0x1F:
        SaveSys_GetResult(&r);
        if (r == 0) {
            Save_ParseOptions((s32)Menu_GetStateBuf(1));
            title_sbss_0020223C = 0x63;
        }
        Menu_SaveOptions();
        if (r == 1) {
            title_sbss_0020223C = 0x63;
        }
        break;
    default:
    case 0x63:
        p->x8 = 3;
        p->x4 = 0;
        p->x0 = 0x1F;
        break;
    }
}

void TitleProc_Back(Rec10g *o) {
    if (o->flags & 0x2000) {
        title_sbss_00202250 = 0;
        title_sbss_0020225C = 1;
        title_sbss_00202258 = -5;
        title_sbss_0020223C = 99;
        o->bA = 2;
        Snd_PlaySe(0x69, o->bE);
    } else if (o->flags & 0x4000) {
        Snd_PlaySe(0x68, o->bE);
        title_sbss_00202250 = 0;
        title_sbss_00202260 = 1;
        title_sbss_00202258 = -5;
        o->bA = 2;
        title_sbss_0020223C = 0;
    }
    o->flags = 0;
}

void Title_PlayOpening(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0) == 0) {
        GsPkt_EndLayer();
        Movie_Play((s32)str_cdrom0_target_opening_pss1_001FD870);
        GsPkt_SetLayer(5, 0);
        ((BF_14_3_1 *)arg0)->f = 1;
    }
}

void Title_ResetOnEvent(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0) == 0x16) {
        Title_Reset();
        M2C_FIELD(arg0, s8 *, 8) = 5;
        M2C_FIELD(arg0, s32 *, 4) = 0;
        M2C_FIELD(arg0, s32 *, 0) = 0x1F;
    }
}

void Title_DrawLogo(void) {
    u32 i;
    List *l;
    s32 base;
    f32 t;

    l = MenuLayout_Get(3)->list;
    base = (s32)MenuLayout_GetSub((s32)(3));
    {
        Vec a = title_data_001F3310;
        Vec b = { 0 };
        UiColor col;

        col.x0b_ = col.x1 = col.x2 = 2;
        col.x3 = 0xFF;
        Ui_DrawSpriteRotated(0, 0.0f, &a, &b, &col, 0);
    }
    for (i = 0; i < l->n; i++) {
        l->items[i].c2 = 0xFF;
        l->items[i].c1 = 0xFF;
        l->items[i].c0 = 0xFF;
        t = 30.0f;
        if (title_sbss_00202264 < t) {
            l->items[i].c3 = (s32)(127.0f - 127.0f * (t - title_sbss_00202264) / t);
        } else if (!(title_sbss_00202264 <= 150.0f)) {
            l->items[i].c3 = 0;
        } else if (!(title_sbss_00202264 < 120.0f)) {
            l->items[i].c3 = (s32)(127.0f - 127.0f * (title_sbss_00202264 - 120.0f) / t);
        }
        Ui_DrawElem((u8 *)(&l->items[i]), (UiElementList *)(base + l->items[i].idx * 8));
    }
}

void Title_UpdateWrap(s32 arg0) {
    Title_HandleEvent((void *)arg0);
}

void Title_HandleEvent(S *s) {
    switch (s->st) {
    case 25:
        title_sbss_00202264 = 0.0f;
        break;
    case 27:
    case 0:
        break;
    case 22:
        if (!(title_sbss_00202264 < 150.0f)) {
            s->x8 = 4;
            s->fl = 0;
            s->st = 26;
        }
        title_sbss_00202264 += 1.0f;
        break;
    case 26:
    case 28:
    case 30:
        break;
    }
    if (s->fl & 8) {
        s->x8 = 4;
        s->fl = 0;
        s->st = 26;
    }
}

void Title_Reset(void) {
    title_bss_004A4390[0] = 0;
    ((Rec10 *)title_bss_004A43AC)->f = 1;
}

void Title_Draw(void) {
    if ((*title_bss_004A4394) == 2) {
        if ((*D_004A43A2) == 0xD) {
            goto block_3;
        }
    } else {
block_3:
        Menu_SetFlags(4);
    }
    UiAnim_UpdateAll();
    Menu_DrawBackground(0);
}

void TitleMenu_Update(s32 *arg0) {
    TitleMenu_Open(arg0);
    if (*arg0 == 0x16) {
        TitleMenu_Select(arg0);
    }
}

s32 *TitleMenu_GetLabel(s32 arg0) {
    switch (arg0) { /* irregular */
    case 0:
        return ((s32 *)str_new_game_001F3380);
    case 1:
        return ((s32 *)str_load_game_001F3390);
    default:
        return NULL;
    }
}

void TitleMenu_Select(P_TitleMenu_Update *p) {
    s32 cur;
    s32 old;
    s32 r;
    u8 c;

    if (title_bss_004A4394[0] == 0) {
        if (((F *)title_bss_004A43AC)[0].b2) {
            r = Title_CheckSaveData();
            if (r == 0) {
                return;
            }
            if (r >= 0 && (r & 2)) {
                title_bss_004A4390[0] = 1;
                ((F *)title_bss_004A43AC)[0].b0 = 1;
            } else {
                ((F *)title_bss_004A43AC)[0].b0 = 0;
            }
            title_bss_004A4394[0] = 1;
            if (((F *)title_bss_004A43AC)[0].b0) {
                title_bss_004A4390[0] = 1;
            }
            SaveSys_SetPort(0);
            UiAnim_SetTarget(0.0f, 0, 1);
        } else {
            title_bss_004A4394[0] = 1;
            UiAnim_SetTarget(0.0f, 0, 1);
        }
    }
    if (title_bss_004A4394[0] == 1) {
        old = cur = title_bss_004A4390[0];
        if (!(title_bss_004A4398[0] <= 30.0f) && (p->x4 & 0x2008)) {
            switch (cur) {
            case 0:
                if (UiAnim_SetTarget(-3.0f, 0, 1)) {
                    ((F *)title_bss_004A43AC)[0].b1 = 1;
                    Snd_PlaySe(0x69, p->xE);
                    D_004A43A2[0] = 7;
                    title_bss_004A4394[0] = 2;
                }
                break;
            case 1:
                if (UiAnim_SetTarget(-3.0f, 0, 1)) {
                    Snd_PlaySe(0x69, p->xE);
                    D_004A43A2[0] = 9;
                    title_bss_004A4394[0] = 2;
                    Loading_SetVisible(1);
                }
                break;
            }
            title_bss_004A4398[0] = 0.0f;
            return;
        }
        if (p->x4 & 0x10) {
            cur--;
            p->x4 &= ~0x10;
        } else if (p->x4 & 0x40) {
            cur++;
            p->x4 &= ~0x40;
        }
        if (!UiAnim_SetTarget(*(volatile s32 *)title_bss_004A4390, 0, 0)) {
            title_bss_004A4390[0] = old;
        } else {
            if (cur != title_bss_004A4390[0]) {
                Snd_PlaySe(0x66, p->xE);
            }
            title_bss_004A4390[0] = (cur + 2) % 2;
        }
    }
    title_bss_004A4398[0] += 1.0f;
    if (title_bss_004A4394[0] == 2) {
        c = D_004A43A2[0];
        if (title_bss_004A4398[0] < 5.0f) {
            return;
        }
        p->x8 = c;
        if (*(volatile u8 *)D_004A43A2 == 7) {
            Loading_SetVisible(1);
            MenuStack_Push(7);
            p->x8 = 0xD;
        } else {
            MenuStack_Push(6);
        }
        p->x4 = 0;
        p->x0 = 0x1A;
    }
}

void TitleMenu_Open(s32 *arg0) {
    Qword2 q;
    Arg a;

    switch (*arg0) {
    case 25:
        title_bss_004A4398[0] = 0;
        title_bss_004A4394[0] = 0;
        if (((BF5 *)((s8 *)arg0 + 0x14))->v) {
            title_bss_004A43A0[0] = 0;
        } else {
            title_bss_004A43A0[0] = 0x7F;
        }
        ((BF3 *)title_bss_004A43AC)[0].v = 0;
        q = title_data_001F3360;
        a.p = (s32)&title_sdata_00201DA0;
        a.n = 2;
        a.fn = TitleMenu_GetLabel;
        a.f = -3.0f;
        a.a = 0;
        a.b = 0;
        a.cb = 0;
        UiAnim_SetColor(0, &q, &a);
        UiAnim_SetVisible(0, 1, 1);
        Strm_PlayFile((s32)title_rodata_001FD890, 0, 1);
        break;
    case 27:
    case 0:
    case 22:
    case 26:
    case 28:
    case 30:
        break;
    }
}

s32 Title_CheckSaveData(void) {
    s32 r = 0;
    St st = { 0 };
    s32 s;
    s32 any, i, t;

    switch (title_sbss_0020226C) {
    case 0:
        title_sbss_0020226C++;
        title_sbss_00202268 = 0;
        break;
    case 1:
        if (SaveSys_SetPort(title_sbss_00202268) != 0) {
            title_sbss_0020226C++;
        } else {
            title_sbss_0020226C = 0;
            r = 1;
        }
        break;
    case 2:
        if (SaveSys_StartRead(0, 0) == 0) {
            title_sbss_0020226C++;
        } else {
            title_sbss_0020226C = 0;
            r = 1;
        }
        break;
    case 3:
        SaveSys_GetResult(&s);
        if (s == 2) {
            r = 0;
        } else if (s == 0) {
            SaveSys_GetSlotCount(&st);
            if ((st.f10[0] == 1) | (st.f10[1] == 1) | (st.f10[2] == 1) | (st.f10[3] == 1) |
                    (st.f10[4] == 1) | (st.f10[5] == 1) | (st.f10[6] == 1)) {
                title_sbss_0020226C = 0;
                r = 2;
            } else {
                if (SaveSys_GetPort() == 1) {
                    title_sbss_0020226C = 0;
                    r = 1;
                } else {
                    title_sbss_0020226C = 1;
                    title_sbss_00202268 = 1;
                    r = 0;
                }
            }
        } else {
            if (SaveSys_GetPort() == 1) {
                title_sbss_0020226C = 0;
                r = 1;
            } else {
                title_sbss_0020226C = 1;
                title_sbss_00202268 = 1;
                r = 0;
            }
        }
        break;
    case 4:
        if (SaveSys_StartWrite(7, Save_GetSlotInfo(0), 8) != -1) {
            title_sbss_0020226C++;
        } else {
            r = 1;
        }
        break;
    case 5:
        SaveSys_GetResult(&s);
        if (s == 0) {
            any = 0;
            for (i = 0; i < 7; i++) {
                t = 0;
                if (st.f10[i] == 1 && !(Save_GetSlotInfo(0)[i] != 0) != 0) {
                    t = 1;
                }
                any |= t;
            }
            if (any) {
                title_sbss_0020226C = 0;
                r = 2;
            } else {
                if (SaveSys_GetPort() == 1) {
                    title_sbss_0020226C = 0;
                    r = 1;
                } else {
                    title_sbss_0020226C = 1;
                    title_sbss_00202268 = 1;
                    r = 0;
                }
            }
        }
        if (s == 1) {
            r = 1;
            title_sbss_0020226C = 0;
        }
        break;
    }
    return r;
}

void Title_PlayPrologue(void *arg0) {
    s32 temp_4;

    temp_4 = M2C_FIELD(arg0, s32 *, 0);
    if ((temp_4 == 0x16) && (title_sbss_00202270 != 0) &&
            (((s64)(Strm_GetParam(temp_4) << 0x30) >> 0x30) <= 0) &&
            (Snd_CountActiveVoices() == 0)) {
        GsPkt_EndLayer();
        Movie_Play((s32)title_rodata_001FD8D0);
        GsPkt_SetLayer(5, 0);
        ((BF_14_3_1 *)arg0)->f = 1;
        title_sbss_00202270 = 0;
    }
}

void Title_StartNewGame(Obj_Title_CheckSaveData *o) {
    o->bC = 0;
    if (o->x0 == 25) {
        title_sbss_00202270 = 1;
    }
    if (o->x0 == 22 && !title_sbss_00202270) {
        o->b8 = 18;
        o->x4 = 0;
        o->x0 = 31;
        Game_RequestMode12B();
    }
}

/* .data */
Vec title_data_001F3310 = { 0.0f, 0.0f, 639.0f, 447.0f };

u8 title_data_001F3320[0x40] = { 0, 0, 0x40, 0xc0, 0xa6, 0xf, 0, 0, 0, 0, 0, 0xc0, 0xa5, 0xf, 0, 0,
    0, 0, 0x80, 0xbf, 0xa4, 0xf, 0, 0, 0, 0, 0, 0, 0xa3, 0xf, 0, 0, 0, 0, 0x80, 0x3f, 0xa2, 0xf, 0,
    0, 0, 0, 0, 0x40, 0xa1, 0xf, 0, 0, 0, 0, 0x40, 0x40, 0xa0, 0xf, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

Qword2 title_data_001F3360 = { .w = { 0, 5, 0, (u32)title_data_001F3320, 7, 0xc0400000, 0, 0 } };
char str_new_game_001F3380[0x10] = "NEW GAME";
char str_load_game_001F3390[0x10] = "LOAD GAME";
const s32 enemy_list_rodata_001FD8C8[0x2] = { 0, 0 };
s32 title_sdata_00201D94 = -1;
f32 title_sdata_00201D98 = -20.0f;
f32 title_sdata_00201D9C = 30.0f;
