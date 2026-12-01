#include "m2c.h"
#include "game/data.h"
#include "game/item.h"
#include "game/player.h"
#include "game/sound.h"
#include "game/ui.h"
#include "game/math.h"
#include "sdk/stdio.h"

typedef struct {
    char p[8];
    s32 v;
    char q[4];
} E_Hud_ClearTimers;

typedef struct {
    s32 x0;
    s32 x4;
    u8 pad8[0x24];
    f32 x2C;
    f32 x30;
    f32 x34;
    f32 x38;
    UiColor x3C;
} E_Hud_DrawStatus;

typedef struct {
    u32 n;
    E_Hud_DrawStatus *e;
} L;

typedef struct {
    u8 pad[0x28];
    f32 x28;
} P_Hud_DrawStatus;

typedef struct {
    s32 x0;
    P_Hud_DrawStatus *p;
} T_Hud_DrawStatus;

typedef struct {
    u8 pad[8];
    f32 x8;
    u8 padC[4];
} F;

typedef Bits8 B8;

typedef struct {
    f32 a;
    f32 t;
    u8 pad8[4];
    B8 f;
    u8 padD[3];
} T_Hud_UpdateGauges;

typedef struct {
    u8 pad[4];
    s16 x4;
    s16 x6;
} G;

typedef struct {
    u32 w[15];
    UiColor col;
} Buf;

typedef struct {
    u8 pad[0x94];
    u8 x94;
} P_Hud_DrawShortcuts;

typedef struct {
    s32 k0;
    s32 k4;
    u8 t8;
    u8 pad[7];
} K;

typedef struct {
    u8 pad[0x20];
    u16 x20;
    u8 pad22[0x6E];
} E_Hud_UpdateShortcuts;

typedef struct {
    u8 pad0[0xA];
    u16 type;
    u8 pad1[0x30];
    u8 max;
    u8 pad2[0x53];
} Rec;

typedef struct {
    u8 pad[8];
    s8 st;
    u8 pad2[7];
} Out;

extern s32 hud_draw_data_001F306C[], hud_draw_data_001F307C[];
extern E_Hud_ClearTimers hud_draw_bss_004A28E0[64];
extern E_Hud_ClearTimers hud_draw_bss_004A2CE0[64];
extern T_Hud_UpdateGauges hud_draw_data_001F3060;
extern T_Hud_UpdateGauges hud_draw_data_001F3070;
extern K item_menu_proc_draw_info_bss_004A30E0[];

void Hud_DrawStatus(L *l, T_Hud_DrawStatus *t);
void Hud_HandleInput(P_Hud_HandleInput *p);
void Hud_UpdateGauges(void);
void Hud_DrawShortcuts(Buf *src, s32 a1, s32 key);
void Hud_UpdateShortcuts(void);
void Hud_UpdateWeaponSlots(void);
E_MenuLayout_Get *MenuLayout_Get(s32);
void *MenuLayout_GetSub(s32 i);
void *PlayerData_Get(void);
void Ui_DrawElem(u8 *, UiElementList *);
void Text_Draw(f32, s8 *, f32, f32, s32, u32);
void Text_DrawCentered(f32, s8 *, f32, f32, s32, s32, u32);
void Snd_PlaySe(s32, u8);
s16 Equip_GetSlotItem(s32);
ItemDefinition *Item_GetTable(void);
void Color_Pulse(f32, UiColor *);
void Color_Double(f32, UiColor *);

s32 Hud_IsHidden(void) {
    s32 r = hud_draw_sbss_002021C0;

    if (r) {
        hud_draw_sbss_002021CC = 0;
    }
    if (hud_draw_sbss_002021CC) {
        return Menu_GetMode() == 0x12;
    }
    return r;
}

void Hud_Reset(s32 *unused0) {
    hud_draw_sbss_002021D8 = -1;
    hud_draw_sbss_002021DC = -1;
    hud_draw_sbss_002021CC = 1;
    hud_draw_sbss_002021C4 = 0;
    hud_draw_sbss_002021C8 = 0;
    ((Rec10B *)hud_draw_data_001F306C)->f = 1;
    ((Rec10B *)hud_draw_data_001F307C)->f = 1;
}

void Hud_ClearTimers(void) {
    s32 i;

    for (i = 63; i >= 0; i--) {
        hud_draw_bss_004A2CE0[i].v = 0;
        hud_draw_bss_004A28E0[i].v = 0;
    }
}

void Hud_DrawMain(void) {
    s32 a = *(s32 *)MenuLayout_Get((s32)(1));
    void *b = MenuLayout_GetSub(1);

    Msg_Draw();
    Ui_BeginSprites();
    Hud_DrawStatus((void *)a, b);
    Menu_DrawBackground(0);
    Ui_BeginSprites();
}

#define O o

void Hud_DrawStatus(L *l, T_Hud_DrawStatus *t) {
    f32 o = 0.0f;
    s16 *fp;
    ActorCtl *s;
    u32 i;
    s32 id;
    u8 j;
    E_Hud_DrawStatus *e;
    UiColor col;
    s8 buf1[0x100];
    s8 buf2[0x100];

    fp = PlayerData_Get();
    Hud_UpdateGauges();
    if (Player_Exists()) {
        s = &player_sbss_002022E4->body->ctl;
    } else {
        return;
    }
    for (i = 0; i < l->n; i++) {
        id = l->e[i].x4;
        if (id == 5000) {
            for (j = 0; j < s->unk_394; j++) {
                l->e[i].x34 = 1.2f;
                l->e[i].x38 = 1.2f;
                l->e[i].x2C = 28 + j * 13;
                l->e[i].x30 = 16 + (j % 2) * 2;
                l->e[i].x3C.x0 = 0x80FFFFFF;
                Ui_DrawElem(&l->e[i], (&t[j % 3 + 8]));
            }
            for (j = 0; j < s->unk_396; j++) {
                l->e[i].x34 = 1.2f;
                l->e[i].x38 = 1.2f;
                l->e[i].x2C = 28 + j * 13;
                l->e[i].x30 = 16 + (j % 2) * 2;
                l->e[i].x3C.x0 = 0x80FFFFFF;
                ((F *)hud_draw_bss_004A2CE0)[j].x8 += 16.0f;
                if (((F *)hud_draw_bss_004A2CE0)[j].x8 > 128.0f) {
                    ((F *)hud_draw_bss_004A2CE0)[j].x8 = 128.0f;
                }
                l->e[i].x3C.x3 = (s32)((F *)hud_draw_bss_004A2CE0)[j].x8;
                Ui_DrawElem(&l->e[i], (&t[j % 3 + 5]));
            }
            for (; j < s->unk_394; j++) {
                l->e[i].x34 = 1.2f;
                l->e[i].x38 = 1.2f;
                l->e[i].x2C = 28 + j * 13;
                l->e[i].x30 = 16 + (j % 2) * 2;
                l->e[i].x3C.x0 = 0x80FFFFFF;
                ((F *)hud_draw_bss_004A2CE0)[j].x8 -= 16.0f;
                if (((F *)hud_draw_bss_004A2CE0)[j].x8 < 0.0f) {
                    ((F *)hud_draw_bss_004A2CE0)[j].x8 = 0.0f;
                }
                l->e[i].x3C.x3 = (s32)((F *)hud_draw_bss_004A2CE0)[j].x8;
                Ui_DrawElem(&l->e[i], (&t[j % 3 + 5]));
            }
        }
        if (id == 6000) {
            for (j = 0; j < s->unk_395; j++) {
                l->e[i].x34 = 1.2f;
                l->e[i].x38 = 1.2f;
                l->e[i].x2C = 28 + j * 13;
                l->e[i].x30 = 69 - (j % 2) * 2;
                l->e[i].x3C.x0 = 0x80FFFFFF;
                Ui_DrawElem(&l->e[i], (&t[j % 3 + 14]));
            }
            for (j = 0; j < s->unk_397; j++) {
                l->e[i].x34 = 1.2f;
                l->e[i].x38 = 1.2f;
                l->e[i].x2C = 28 + j * 13;
                l->e[i].x30 = 69 - (j % 2) * 2;
                l->e[i].x3C.x0 = 0x80FFFFFF;
                ((F *)hud_draw_bss_004A28E0)[j].x8 += 16.0f;
                if (((F *)hud_draw_bss_004A28E0)[j].x8 > 128.0f) {
                    ((F *)hud_draw_bss_004A28E0)[j].x8 = 128.0f;
                }
                l->e[i].x3C.x3 = (s32)((F *)hud_draw_bss_004A28E0)[j].x8;
                Ui_DrawElem(&l->e[i], (&t[j % 3 + 11]));
            }
            for (; j < s->unk_395; j++) {
                l->e[i].x34 = 1.2f;
                l->e[i].x38 = 1.2f;
                l->e[i].x2C = 28 + j * 13;
                l->e[i].x30 = 69 - (j % 2) * 2;
                l->e[i].x3C.x0 = 0x80FFFFFF;
                ((F *)hud_draw_bss_004A28E0)[j].x8 -= 16.0f;
                if (((F *)hud_draw_bss_004A28E0)[j].x8 < 0.0f) {
                    ((F *)hud_draw_bss_004A28E0)[j].x8 = 0.0f;
                }
                l->e[i].x3C.x3 = (s32)((F *)hud_draw_bss_004A28E0)[j].x8;
                Ui_DrawElem(&l->e[i], (&t[j % 3 + 11]));
            }
        }
        if (id == 3000) {
            l->e[i].x2C = 33.0f;
            col = l->e[i].x3C;
            col.x3 = (s32)((f32 *)&hud_draw_data_001F3060)[0];
            Text_Draw(O + l->e[i].x2C, hud_draw_rodata_001FD408, O + l->e[i].x30, 1.0f, 0, col.x0);
        }
        if (id == 3010) {
            sprintf(buf1, hud_draw_rodata_001FD410, hud_draw_sbss_002021D8);
            col = l->e[i].x3C;
            col.x3 = (s32)((f32 *)&hud_draw_data_001F3060)[0];
            Text_DrawCentered(
                    O + (l->e[i].x2C - 120.0f), buf1, O + l->e[i].x30, 1.0f, 0, 16, col.x0);
            sprintf(buf1, hud_draw_rodata_001FD418, fp[0]);
            Text_DrawCentered(
                    O + (l->e[i].x2C - 36.0f), buf1, O + l->e[i].x30, 1.0f, 0, 16, col.x0);
        }
        if (id == 4000) {
            l->e[i].x2C = 28.0f;
            col = l->e[i].x3C;
            col.x3 = (s32)((f32 *)&hud_draw_data_001F3070)[0];
            Text_Draw(l->e[i].x2C, hud_draw_rodata_001FD420, l->e[i].x30, 1.0f, 0, col.x0);
        }
        if (id == 4010) {
            sprintf(buf2, hud_draw_rodata_001FD410, hud_draw_sbss_002021DC);
            col = l->e[i].x3C;
            col.x3 = (s32)((f32 *)&hud_draw_data_001F3070)[0];
            Text_DrawCentered(l->e[i].x2C - 120.0f, buf2, l->e[i].x30, 1.0f, 0, 16, col.x0);
            sprintf(buf2, hud_draw_rodata_001FD418, fp[1]);
            Text_DrawCentered(l->e[i].x2C - 36.0f, buf2, l->e[i].x30, 1.0f, 0, 16, col.x0);
        }
        if (id == 1010) {
            (*(f32 *)&hud_draw_sbss_002021C4) =
                    Approachf((*(f32 *)&hud_draw_sbss_002021C4), (f32)fp[2] / (f32)fp[0], 4.0f);
            l->e[i].x3C.x0 = 0x80A0A0A0;
            l->e[i].x34 = (*(f32 *)&hud_draw_sbss_002021C4);
            t[l->e[i].x0].p->x28 = 170.0f * (*(f32 *)&hud_draw_sbss_002021C4);
            Ui_DrawElem(&l->e[i], (&t[l->e[i].x0]));
        }
        if (id == 2010) {
            (*(f32 *)&hud_draw_sbss_002021C8) =
                    Approachf((*(f32 *)&hud_draw_sbss_002021C8), (f32)fp[3] / (f32)fp[1], 4.0f);
            l->e[i].x3C.x0 = 0x80A0A0A0;
            l->e[i].x34 = (*(f32 *)&hud_draw_sbss_002021C8);
            t[l->e[i].x0].p->x28 = 170.0f * (*(f32 *)&hud_draw_sbss_002021C8);
            Ui_DrawElem(&l->e[i], (&t[l->e[i].x0]));
        }
        if (id == 1000) {
            l->e[i].x3C.x0 = 0x80A0A0A0;
            Ui_DrawElem(&l->e[i], (&t[l->e[i].x0]));
        }
        if (id == 2000) {
            l->e[i].x3C.x0 = 0x80A0A0A0;
            Ui_DrawElem(&l->e[i], (&t[l->e[i].x0]));
        }
        if (id == 0) {
            Ui_DrawElem(&l->e[i], (&t[l->e[i].x0]));
        }
        Hud_DrawShortcuts(&l->e[i], (s32)(&t[l->e[i].x0]), id);
    }
}

#undef O

void Hud_Update(void *p) {
    Hud_HandleInput(p);
    Hud_UpdateWeaponSlots();
    Hud_UpdateShortcuts();
}

void Hud_HandleInput(P_Hud_HandleInput *p) {
    s8 *b;

    b = PlayerData_Get();
    if (p->state == 0x19) {
        SndEmit_SetEnabled(1);
        SndCh_ResumePaused();
    }
    if (p->state == 0) {
        Ui_SetScrollSpeed(90.0f);
        hud_draw_sbss_002021D8 = *(s16 *)(b + 4);
        hud_draw_sbss_002021DC = *(s16 *)(b + 6);
    }
    hud_draw_sbss_002021C0 = 0;
    if (p->state == 0x16) {
        hud_draw_sbss_002021C0 = 1;
        if (p->xF) {
            SndEmit_StopAllA();
            SndEmit_SetEnabled(0);
            SndCh_PauseAll();
            SndCh_StopAllUnlooped();
        }
        switch (p->xF) {
        case 0x1F:
            p->x8 = p->xF;
            p->xF = 0;
            hud_draw_sbss_002021C0 = 0;
            p->x4 = 0;
            p->state = 0x1F;
            Snd_PlaySe(0x2BD, p->xE);
            break;
        case 0x28:
            p->x8 = p->xF;
            p->xF = 0;
            hud_draw_sbss_002021C0 = 0;
            p->x4 = 0;
            p->state = 0x1F;
            break;
        case 0xA:
            p->x8 = p->xF;
            p->xF = 0;
            hud_draw_sbss_002021C0 = 0;
            LoadMenu_SetFromTitle(0);
            MenuStack_Push(0x12);
            p->x4 = 0;
            p->state = 0x1F;
            Snd_PlaySe(0x2BC, p->xE);
            break;
        case 0x14:
            p->x8 = p->xF;
            p->xF = 0;
            hud_draw_sbss_002021C0 = 0;
            p->x4 = 0;
            p->state = 0x1F;
            Snd_PlaySe(0x64, p->xE);
            break;
        case 0x80:
            p->xF = 0;
            hud_draw_sbss_002021C0 = 0;
            p->x9 = 0;
            shop_draw_bss_004A3320[0] = 5;
            p->x8 = 0x22;
            MenuStack_Push(0x12);
            p->x4 = 0;
            p->state = 0x1F;
            Snd_PlaySe(0x2BD, p->xE);
            break;
        case 0x81:
            p->xF = 0;
            hud_draw_sbss_002021C0 = 0;
            p->x9 = 0;
            shop_draw_bss_004A3320[0] = 6;
            p->x8 = 0x22;
            MenuStack_Push(0x12);
            p->x4 = 0;
            p->state = 0x1F;
            Snd_PlaySe(0x2BD, p->xE);
            break;
        case 0x29:
            p->xF = 0;
            hud_draw_sbss_002021C0 = 0;
            p->x9 = 0;
            p->x8 = 0x29;
            MenuStack_Push(1);
            p->x4 = 0;
            p->state = 0x1A;
            break;
        case 0x13:
            p->xF = 0;
            hud_draw_sbss_002021C0 = 0;
            p->x9 = 0;
            p->x8 = 0x13;
            p->x4 = 0;
            p->state = 0x1F;
            break;
        case 0x11:
            p->xF = 0;
            hud_draw_sbss_002021C0 = 0;
            p->x9 = 0;
            p->x8 = 0x11;
            p->x4 = 0;
            p->state = 0x1F;
            break;
        case 0x25:
            p->xF = 0;
            hud_draw_sbss_002021C0 = 0;
            p->x9 = 0;
            p->x8 = 0x25;
            p->x4 = 0;
            p->state = 0x1F;
            break;
        case 0x24:
            p->xF = 0;
            hud_draw_sbss_002021C0 = 0;
            p->x9 = 0;
            p->x8 = 0x24;
            p->x4 = 0;
            p->state = 0x1F;
            break;
        }
    }
}

static inline void upd(T_Hud_UpdateGauges *t, s32 *last, s16 *src) {
    if (t->f.b0) {
        if (*last != *src) {
            t->t = 0.0f;
            *last = *src;
            t->f.b0 = 0;
            t->a = 0.0f;
        }
        return;
    }
    if (*last != *src) {
        *last = *src;
        t->t = 0.0f;
    }
    if (t->t < 20.0f) {
        t->a += 8.0f;
        if (t->a > 128.0f) {
            t->a = 128.0f;
        }
    }
    if (t->t > 120.0f) {
        t->a -= 8.0f;
        if (t->a < 0.0f) {
            t->a = 0.0f;
        }
    }
    if (t->t > 160.0f) {
        t->f.b0 = 1;
    }
    t->t += 1.0f;
}

void Hud_UpdateGauges(void) {
    G *g = PlayerData_Get();

    upd(&hud_draw_data_001F3060, &hud_draw_sbss_002021D8, &g->x4);
    upd(&hud_draw_data_001F3070, &hud_draw_sbss_002021DC, &g->x6);
}

static inline s32 kind(s32 idx, ItemDefinition *e) {
    if (idx < 0) {
        return -1;
    }
    Item_GetCategory(idx);
    switch (e->x20) {
    case 1:
    case 3:
    case 5:
    case 7:
    case 8:
    case 10:
    case 14:
        return 1;
    case 2:
    case 4:
    case 6:
    case 9:
    case 11:
    case 12:
    case 13:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        return 2;
    }
    return -1;
}

void Hud_DrawShortcuts(Buf *src, s32 a1, s32 key) {
    u32 i;
    P_Hud_DrawShortcuts *p;
    s32 idx;
    K *k;
    ItemDefinition *e;
    Buf buf;

    p = PlayerData_Get();
    if (hud_draw_sdata_00201D64 != (p->x94 & 1) ||
            hud_draw_sdata_00201D60 != (s16)Equip_GetSlotItem(0)) {
        hud_draw_sdata_00201D64 = p->x94 & 1;
        hud_draw_sdata_00201D60 = (s16)Equip_GetSlotItem(0);
        hud_draw_sbss_002021D0 = 150.0f;
    }
    i = 0;
    k = item_menu_proc_draw_info_bss_004A30E0;
    do {
        if (key == k->k0 || key == k->k4) {
            buf = *src;
            if (k->t8 == 2) {
                buf.col.x3 = buf.col.x3 * 48 / 128;
            } else if (k->t8 == 1) {
                buf.col.x0 = 0x80101080;
                Color_Pulse(hud_draw_sbss_002020D4, &buf.col);
            }
            idx = (s16)Equip_GetSlotItem(0);
            e = &Item_GetTable()[idx];
            switch (kind(idx, e)) {
            case 0:
                break;
            case 1:
                if (i == 6 && !(p->x94 & 1)) {
                    Color_Double(hud_draw_sbss_002020D4, &buf.col);
                    if (!(hud_draw_sbss_002021D0 <= 0.0f)) {
                        hud_draw_sbss_002021D0 -= 1.0f;
                    }
                }
                if (i == 5 && (p->x94 & 1) == 1) {
                    if (!(hud_draw_sbss_002021D0 <= 0.0f)) {
                        hud_draw_sbss_002021D0 -= 1.0f;
                    }
                }
                break;
            case 2:
                if (i == 6 || i == 5) {
                    Color_Double(hud_draw_sbss_002020D4, &buf.col);
                    if (!(hud_draw_sbss_002021D0 <= 0.0f)) {
                        hud_draw_sbss_002021D0 -= 1.0f;
                    }
                }
                break;
            }
            idx = (s16)Equip_GetSlotItem(1);
            e = &Item_GetTable()[idx];
            switch (kind(idx, e)) {
            case 1:
                if (i == 5 && (p->x94 & 1) == 1) {
                    Color_Double(hud_draw_sbss_002020D4, &buf.col);
                    if (!(hud_draw_sbss_002021D0 <= 0.0f)) {
                        hud_draw_sbss_002021D0 -= 1.0f;
                    }
                }
                break;
            }
            Ui_DrawElem(&buf, (void *)a1);
        }
        i++;
        k++;
    } while (i < 7);
}

/* MATCH only with MWCC=mwcps2-3.0b38-030307 (b52 emits addiu at the switch range check) */
static inline void sub5(E_Hud_UpdateShortcuts *e1) {
    switch (e1->x20) {
    case 5:
        item_menu_proc_draw_info_bss_004A30E0[4].k4 = 0x2717;
        break;
    case 6:
        item_menu_proc_draw_info_bss_004A30E0[4].k4 = 0x2727;
        break;
    case 7:
    case 8:
    case 10:
    case 14:
        break;
    case 9:
        item_menu_proc_draw_info_bss_004A30E0[4].k4 = 0x2713;
        break;
    case 11:
    case 12:
    case 13:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        item_menu_proc_draw_info_bss_004A30E0[4].k4 = -1;
        break;
    }
}

void Hud_UpdateShortcuts(void) {
    s32 i1;
    u8 *c1;
    u8 *c0;
    E_Hud_UpdateShortcuts *e0;
    s32 i0;
    E_Hud_UpdateShortcuts *e1;

    item_menu_proc_draw_info_bss_004A30E0[0].k0 = 0x2715;
    item_menu_proc_draw_info_bss_004A30E0[1].k0 = 0x2716;
    item_menu_proc_draw_info_bss_004A30E0[2].k0 = 0x272D;
    i0 = (s16)Equip_GetSlotItem(hud_draw_rodata_001FD3F8[5]);
    c0 = Equip_GetSlotEntry(hud_draw_rodata_001FD3F8[5]);
    if (i0 != -1) {
        e0 = &Item_GetTable()[i0];
    } else {
        e0 = 0;
    }
    i1 = (s16)Equip_GetSlotItem(hud_draw_rodata_001FD3F8[6]);
    c1 = Equip_GetSlotEntry(hud_draw_rodata_001FD3F8[6]);
    if (i1 != -1) {
        e1 = &Item_GetTable()[i1];
    } else {
        e1 = 0;
    }
    if (c0 == 0 && c1 == 0) {
        item_menu_proc_draw_info_bss_004A30E0[6].k0 = -1;
        item_menu_proc_draw_info_bss_004A30E0[5].k0 = -1;
        item_menu_proc_draw_info_bss_004A30E0[6].k4 = -1;
        item_menu_proc_draw_info_bss_004A30E0[5].k4 = -1;
        item_menu_proc_draw_info_bss_004A30E0[4].k0 = 0x271B;
        item_menu_proc_draw_info_bss_004A30E0[4].k4 = 0x271F;
        item_menu_proc_draw_info_bss_004A30E0[3].k0 = 0x2711;
        return;
    }
    item_menu_proc_draw_info_bss_004A30E0[3].k0 = 0x2714;
    if (e1 != 0 && e1->x20 == 10) {
        item_menu_proc_draw_info_bss_004A30E0[3].k0 = 0x2711;
    }
    item_menu_proc_draw_info_bss_004A30E0[4].k0 = 0x271B;
    if (e1 != 0) {
        switch (e1->x20) {
        case 7:
        case 8:
        case 9:
        case 10:
        case 14:
            item_menu_proc_draw_info_bss_004A30E0[4].k0 = 0x2721;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            item_menu_proc_draw_info_bss_004A30E0[4].k0 = 0x272F;
            break;
        case 11:
        case 12:
        case 13:
        case 16:
        case 17:
        case 18:
        case 19:
            item_menu_proc_draw_info_bss_004A30E0[4].k0 = 0x2725;
            break;
        case 15:
            item_menu_proc_draw_info_bss_004A30E0[4].k0 = 0x2730;
            break;
        default:
            item_menu_proc_draw_info_bss_004A30E0[4].k0 = 0x271B;
            break;
        }
    }
    item_menu_proc_draw_info_bss_004A30E0[4].k4 = 0x271F;
    if (e0 != 0) {
        switch (e0->x20) {
        case 1:
            if (e1 != 0) {
                if (e1->x20 == 1) {
                    item_menu_proc_draw_info_bss_004A30E0[4].k4 = 0x2726;
                } else {
                    item_menu_proc_draw_info_bss_004A30E0[4].k4 = 0x2717;
                }
            } else {
                item_menu_proc_draw_info_bss_004A30E0[4].k4 = 0x2717;
            }
            break;
        case 14:
        case 7:
        case 8:
        case 10:
            item_menu_proc_draw_info_bss_004A30E0[4].k4 = 0x2726;
            break;
        case 3:
        case 5:
            item_menu_proc_draw_info_bss_004A30E0[4].k4 = 0x2717;
            break;
        case 2:
        case 4:
            item_menu_proc_draw_info_bss_004A30E0[4].k4 = 0x272B;
            break;
        default:
            item_menu_proc_draw_info_bss_004A30E0[4].k4 = 0x271F;
            if (e1 != 0) {
                sub5(e1);
            }
            break;
        }
    }
    item_menu_proc_draw_info_bss_004A30E0[6].k0 = -1;
    item_menu_proc_draw_info_bss_004A30E0[6].k4 = -1;
    if (e1 != 0) {
        switch (e1->x20) {
        case 0:
            break;
        case 7:
        case 8:
        case 10:
        case 14:
            item_menu_proc_draw_info_bss_004A30E0[6].k0 = 0x2723;
            break;
        case 9:
            item_menu_proc_draw_info_bss_004A30E0[6].k0 = 0x2710;
            break;
        case 1:
            item_menu_proc_draw_info_bss_004A30E0[6].k0 = 0x271A;
            break;
        case 2:
            item_menu_proc_draw_info_bss_004A30E0[6].k0 = 0x271D;
            break;
        case 3:
            item_menu_proc_draw_info_bss_004A30E0[6].k0 = 0x2724;
            break;
        case 4:
            item_menu_proc_draw_info_bss_004A30E0[6].k0 = 0x271E;
            break;
        case 5:
            item_menu_proc_draw_info_bss_004A30E0[6].k0 = 0x2718;
            break;
        case 6:
            item_menu_proc_draw_info_bss_004A30E0[6].k0 = 0x2722;
            break;
        case 19:
            item_menu_proc_draw_info_bss_004A30E0[6].k0 = 0x2712;
            break;
        case 11:
        case 12:
        case 13:
        case 16:
        case 17:
            item_menu_proc_draw_info_bss_004A30E0[6].k0 = 0x271C;
            break;
        case 15:
            item_menu_proc_draw_info_bss_004A30E0[6].k0 = 0x2734;
            item_menu_proc_draw_info_bss_004A30E0[6].k4 = 0x2735;
            break;
        case 18:
            item_menu_proc_draw_info_bss_004A30E0[6].k0 = 0x2731;
            item_menu_proc_draw_info_bss_004A30E0[6].k4 = 0x2732;
            break;
        }
    }
    item_menu_proc_draw_info_bss_004A30E0[5].k0 = -1;
    item_menu_proc_draw_info_bss_004A30E0[5].k4 = -1;
    if (e0 != 0) {
        switch (e0->x20) {
        case 14:
        case 7:
        case 8:
        case 10:
            item_menu_proc_draw_info_bss_004A30E0[5].k0 = 0x272C;
            break;
        case 1:
            item_menu_proc_draw_info_bss_004A30E0[5].k0 = 0x2729;
            if (item_menu_proc_draw_info_bss_004A30E0[6].k0 == 0x271A) {
                item_menu_proc_draw_info_bss_004A30E0[5].k0 = 0x272E;
            }
            break;
        case 3:
            item_menu_proc_draw_info_bss_004A30E0[5].k0 = 0x2728;
            break;
        case 5:
            item_menu_proc_draw_info_bss_004A30E0[5].k0 = 0x2719;
            break;
        case 18:
            item_menu_proc_draw_info_bss_004A30E0[5].k0 = 0x2733;
            break;
        }
    }
}

void Hud_UpdateWeaponSlots(void) {
    s32 i;
    s32 idx;
    s32 max;
    u8 *cur;
    s16 *id;
    Out *o;
    Rec *r;
    u8 v;

    i = 0;
    max = 0;
    id = hud_draw_rodata_001FD3F8;
    o = item_menu_proc_draw_info_bss_004A30E0;
    do {
        idx = (s16)Equip_GetSlotItem(*id);
        cur = Equip_GetSlotEntry(*id);
        r = &Item_GetTable()[idx];
        switch (r->type) {
        case 1:
            max = r->max;
            break;
        case 2:
            max = r->max;
            break;
        }
        if (cur != NULL) {
            v = *cur;
            if ((s32)(100.0f * ((f32)v / (f32)max)) < 20 || (v & 0xFF) < 5) {
                o->st = 1;
            } else {
                o->st = 0;
            }
        } else {
            o->st = 2;
        }
        i++;
        id++;
        o++;
    } while (i < 7);
}

/* .data */
T_Hud_UpdateGauges hud_draw_data_001F3060 = { 0.0f, 10.0f, 0.0f, 0.0f };
T_Hud_UpdateGauges hud_draw_data_001F3070 = { 0.0f, 10.0f, 0.0f, 0.0f };
