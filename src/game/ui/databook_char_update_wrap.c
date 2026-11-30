#include "include_asm.h"
#include "common.h"
#include "m2c.h"
#include "game/ui.h"
#include "game/data.h"
#include "game/save.h"
typedef union { u128 q[2]; u32 w[8]; } Q2;
typedef UiArg Arg;
typedef struct { s32 id; s32 o1; s32 o2; } Ent;
typedef struct { s32 x0; u32 n; s32 x8; s32 xC; Ent e[1]; } Tbl;
typedef struct { s32 x0; s32 x4; u8 x8; u8 pad9[5]; u8 xE; } Ev;
extern Q2 gDatabookCharUpdateWrapData_001F2EC0;
extern u32 gDatabookCharUpdateWrapSbss_00202184;
void DbChar_UpdateWrap_0_00196930(s32 arg0);
void DbChar_Update_0_00196940(Ev *arg0);
void UiAnim_SetColor_0_0017F890(s32, Q2 *, Arg *);
s32 UiAnim_SetTarget_1_0017F470(f32, s32, s32);
void Snd_PlaySe_3_00131600(s32, u8);
Tbl* DbChar_GetCount_0_001958C0(void);
void DbChar_GetListName_1_00196C50(void);
void DbCharProc_Pos_0_00196CB0(void);

/* DbCharProc_DrawInfo_0_00196330 */
typedef struct { f32 m[4]; f32 x; f32 y; } S_DbCharProc_DrawInfo_0_00196330;
typedef union { u32 w; struct { u8 r, g, b, a; } c; } Col_DbCharProc_DrawInfo_0_00196330;
typedef struct {
    u8 pad0[0x10];
    u8 x10[0x18];
    s32 x28;
    u8 x2C;
    u8 x2D;
    u8 x2E;
    u8 x2F;
    f32 x30;
    f32 x34;
    f32 x38;
    f32 x3C;
} O_DbCharProc_DrawInfo_0_00196330;
typedef struct { u8 pad0[4]; s32 x4; u8 pad8[8]; u8 x10[0x10]; u8 x20[0x10]; } Sprite_DbCharProc_DrawInfo_0_00196330;
typedef struct { u8 pad0[0x54]; Sprite_DbCharProc_DrawInfo_0_00196330 *x54; u8 pad58[4]; Sprite_DbCharProc_DrawInfo_0_00196330 *x5C; } Sub_DbCharProc_DrawInfo_0_00196330;
typedef struct { u8 x0; } Entry_DbCharProc_DrawInfo_0_00196330;
typedef struct { u8 pad0[4]; u16 weight; u8 pad6[0x1A]; u16 x20; u8 pad22[0x6E]; } E_DbCharProc_DrawInfo_0_00196330;
typedef struct { u8 pad0[0x14]; f32 x14; f32 x18; u8 pad1C[0x10]; f32 x2C; f32 x30; u8 pad34[8]; u32 x3C; } Win_DbCharProc_DrawInfo_0_00196330;
void Ui_DrawSprite_2_00181680(s32, void *, void *, void *, S_DbCharProc_DrawInfo_0_00196330 *, u32);
void Text_Draw_2_001875C0(f32, f32, f32, s8 *, s32, u32);
Sub_DbCharProc_DrawInfo_0_00196330 *MenuLayout_GetSub_1_00189020(s32);
void sprintf(s8 *, s8 *, ...);
void strcpy(s8 *, s8 *);
Entry_DbCharProc_DrawInfo_0_00196330 *Inventory_GetEntry_1_001CC3F0(s16);
s32 Item_GetCategory_0_001AFBD0(s32);
E_DbCharProc_DrawInfo_0_00196330 *Item_GetTable_1_001AFC90(void);
void Ui_DrawWindow_0_00183650(Win_DbCharProc_DrawInfo_0_00196330 *);
extern Win_DbCharProc_DrawInfo_0_00196330 gDbCharProcDrawInfoBss_004A13A0;
extern s32 gDbCharProcDrawInfoSbss_00202188;
#ifndef NONMATCHING
extern S_DbCharProc_DrawInfo_0_00196330 gDbCharProcDrawInfoData_001F2EE0 __attribute__((aligned(16)));
extern s8 gDbCharProcDrawInfoRodata_001FD328[];
extern s8 gStrHpD_001FD330[];
extern s8 gStrHp_001FD338[];
extern s8 gStr3d_001FD340[];
extern s8 gDbCharProcDrawInfoRodata_001FD348[];
extern s8 gStr31f_001FD350[];
#else
/* data twins (src/game/data/databook_item_reset_data.c): gDbCharProcDrawInfoData_001F2EE0 */
static S_DbCharProc_DrawInfo_0_00196330 gDbCharProcDrawInfoData_001F2EE0 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f };
/* data twins (src/game/data/databook_item_reset_rodata.c): gDbCharProcDrawInfoRodata_001FD328 */
static s8 gDbCharProcDrawInfoRodata_001FD328[0x8] = { 0x25, 0x64, 0x20, -0x7f, -0x6d, 0, 0, 0 };
/* data twins (src/game/data/databook_item_reset_rodata.c): gStrHpD_001FD330 */
static s8 gStrHpD_001FD330[0x6] = "HP %d\000";
/* data twins (src/game/data/databook_item_reset_rodata.c): gStrHp_001FD338 */
static s8 gStrHp_001FD338[0x8] = "HP ----\000";
/* data twins (src/game/data/databook_item_reset_rodata.c): gStr3d_001FD340 */
static s8 gStr3d_001FD340[0x8] = "%3d\000\000\000\000\000";
/* data twins (src/game/data/databook_item_reset_rodata.c): gDbCharProcDrawInfoRodata_001FD348 */
static s8 gDbCharProcDrawInfoRodata_001FD348[0x8] = { 0x2d, 0x2d, 0x2d, 0, 0, 0, 0, 0 };
/* data twins (src/game/data/databook_item_reset_rodata.c): gStr31f_001FD350 */
static s8 gStr31f_001FD350[0x6] = "%3.1f\000";
#endif
void DbCharProc_DrawInfo_0_00196330(O_DbCharProc_DrawInfo_0_00196330 *o, s32 a1, u32 mode, s32 a3) {
    S_DbCharProc_DrawInfo_0_00196330 t __attribute__((aligned(16))) = gDbCharProcDrawInfoData_001F2EE0;
    s8 buf[0x100] = {0};
    Col_DbCharProc_DrawInfo_0_00196330 col;
    Sprite_DbCharProc_DrawInfo_0_00196330 *r;
    E_DbCharProc_DrawInfo_0_00196330 *e;

    if (mode < 300) {
        t.x = o->x30;
        t.y = o->x34;
        if (mode == 0) {
            o->x2E = o->x2D = o->x2C = 0x40;
        }
        Ui_DrawSprite_2_00181680(o->x28, o, o->x10, &o->x2C, &t, mode);
        return;
    }
    if (mode == 500) {
        r = &MenuLayout_GetSub_1_00189020(0)->x54[19];
        col.w = 0x30808080;
        t.x = o->x38;
        t.y = o->x3C;
        Ui_DrawSprite_2_00181680(r->x4, r->x10, r->x20, &col, &t, mode);
    }
    if (mode == 501) {
        col.w = 0x80808080;
        sprintf(buf, gDbCharProcDrawInfoRodata_001FD328, gDatabookCharUpdateWrapSbss_00202184);
        Text_Draw_2_001875C0(o->x38, o->x3C, 0.9f, buf, 2, col.w);
    }
    if (mode == 1000) {
        col.w = 0x80808080;
        if (gDbCharProcDrawInfoSbss_00202188 != 0) {
            sprintf(buf, gStrHpD_001FD330, gDbCharProcDrawInfoSbss_00202188);
        } else {
            sprintf(buf, gStrHp_001FD338, gDbCharProcDrawInfoSbss_00202188);
        }
        Text_Draw_2_001875C0(o->x38, o->x3C, 0.9f, buf, 0, col.w);
    }
    switch (mode) {
    case 300:
        r = &MenuLayout_GetSub_1_00189020(0)->x54[a1 + 15];
        col.w = 0x30808080;
        t.x = o->x38;
        t.y = o->x3C;
        Ui_DrawSprite_2_00181680(r->x4, r->x10, r->x20, &col, &t, mode);
        break;
    case 301:
        r = &MenuLayout_GetSub_1_00189020(0)->x5C[a1 + 15];
        col.w = 0x30808080;
        t.m[0] = 1.1f;
        t.m[3] = 1.0f;
        t.x = o->x38 - 5.0f;
        t.y = o->x3C - 4.0f;
        Ui_DrawSprite_2_00181680(r->x4, r->x10, r->x20, &col, &t, mode);
        break;
    }
    switch (a1) {
    case 0:
        switch (mode) {
        case 10001:
            gDbCharProcDrawInfoBss_004A13A0.x2C = o->x38;
            gDbCharProcDrawInfoBss_004A13A0.x30 = o->x3C;
            gDbCharProcDrawInfoBss_004A13A0.x14 = 1.25f;
            gDbCharProcDrawInfoBss_004A13A0.x3C = 0x80FFFFFF;
            gDbCharProcDrawInfoBss_004A13A0.x18 = 1.25f;
            Ui_DrawWindow_0_00183650(&gDbCharProcDrawInfoBss_004A13A0);
            break;
        }
        break;
    case 1:
        switch (mode) {
        case 303:
            col.w = 0x80808080;
            if (a3 > 0) {
                sprintf(buf, gStr3d_001FD340, Inventory_GetEntry_1_001CC3F0(a3)->x0);
                if (Item_GetCategory_0_001AFBD0(a3) == 0) {
                    strcpy(buf, gDbCharProcDrawInfoRodata_001FD348);
                } else if (Item_GetCategory_0_001AFBD0(a3) == 1) {
                    u16 k = Item_GetTable_1_001AFC90()[a3].x20;
                    switch (k) {
                    case 5:
                    case 6:
                        strcpy(buf, gDbCharProcDrawInfoRodata_001FD348);
                        break;
                    }
                }
            } else {
                strcpy(buf, gDbCharProcDrawInfoRodata_001FD348);
            }
            Text_Draw_2_001875C0(o->x38, o->x3C, 0.9f, buf, 2, col.w);
            break;
        }
        break;
    case 2:
        switch (mode) {
        case 302:
            if (a3 > 0) {
                e = Item_GetTable_1_001AFC90() + a3;
                col.w = 0x80808080;
                /* float to double: an fptodp call generated with stale argument
                 * registers (tools/mwcc_prime/dp_compare.c, config/game_cflags.txt) */
                sprintf(buf, gStr31f_001FD350, e->weight / 10.0f);
                Text_Draw_2_001875C0(o->x38 - 20.0f, o->x3C - 4.0f, 0.9f, buf, 2, col.w);
            } else {
                col.w = 0x80808080;
                strcpy(buf, gDbCharProcDrawInfoRodata_001FD348);
                Text_Draw_2_001875C0(o->x38 - 20.0f, o->x3C - 4.0f, 0.9f, buf, 2, col.w);
            }
            break;
        }
        break;
    }
}

/* DbChar_UpdateWrap_0_00196930 */
/* DbChar_UpdateWrap_0_00196930 */
void DbChar_UpdateWrap_0_00196930(s32 arg0) {
    DbChar_Update_0_00196940((void *) arg0);
}

/* DbChar_Update_0_00196940 */

void DbChar_Update_0_00196940(Ev *arg0) {
    Q2 q;
    Arg a;
    Tbl *t2;
    Ent *e2;
    u32 i2;
    s32 cnt;
    u32 j;
    u32 i;
    Tbl *t;
    Ent *e;
    s32 n;
    s32 k;

    switch (arg0->x0) {
    case 0x19:
        gDatabookCharUpdateWrapBss_004A13E0[0] = 0;
        t = DbChar_GetCount_0_001958C0();
        gDatabookCharUpdateWrapSbss_0020218C = 0;
        e = t->e;
        for (i = 0; i < t->n; i++, e++) {
            if (Bestiary_IsSeen_2_001A9EC0(e->id)) {
                gDatabookCharUpdateWrapBss_004A11A0[gDatabookCharUpdateWrapSbss_0020218C] = e->id;
            } else {
                gDatabookCharUpdateWrapBss_004A11A0[gDatabookCharUpdateWrapSbss_0020218C] = -1;
            }
            gDatabookCharUpdateWrapSbss_0020218C++;
        }
        t2 = DbChar_GetCount_0_001958C0();
        if (t2 == 0) {
            break;
        }
        cnt = 0;
        j = 0;
        e2 = t2->e;
        for (i2 = 0; i2 < t2->n; i2++, e2++) {
            if (Bestiary_IsSeen_2_001A9EC0(e2->id)) {
                cnt++;
            }
            j++;
        }
        gDatabookCharUpdateWrapSbss_00202184 = (u32)(cnt * 100) / j;
        q = gDatabookCharUpdateWrapData_001F2EC0;
        a.p = (s32)gDatabookCharUpdateWrapBss_004A11A0;
        a.fn = DbChar_GetListName_1_00196C50;
        a.f = -3.0f;
        a.cb = DbCharProc_Pos_0_00196CB0;
        a.a = 0;
        a.b = 0;
        a.n = gDatabookCharUpdateWrapSbss_0020218C;
        UiAnim_SetColor_0_0017F890(0, &q, &a);
        UiAnim_SetVisible_1_0017F7C0(0, 1, 0);
        UiAnim_SetTarget_1_0017F470(gDatabookCharUpdateWrapBss_004A13E0[0], 0, 1);
        break;
    case 0x16:
        n = gDatabookCharUpdateWrapBss_004A13E0[0];
        k = n;
        if (arg0->x4 & 0x4000) {
            Snd_PlaySe_3_00131600(0x69, arg0->xE);
            arg0->x8 = 0x18;
            arg0->x4 = 0;
            arg0->x0 = 0x1A;
            UiAnim_SetVisible_1_0017F7C0(0, 0, 1);
            return;
        }
        if (arg0->x4 & 0x10) {
            k = n - 1;
        } else if (arg0->x4 & 0x40) {
            k = n + 1;
        }
        if (gDatabookCharUpdateWrapSbss_0020218C != 0) {
            k = (k + gDatabookCharUpdateWrapSbss_0020218C) % gDatabookCharUpdateWrapSbss_0020218C;
        }
        if (UiAnim_SetTarget_1_0017F470(n, 0, 0)) {
            if (gDatabookCharUpdateWrapBss_004A13E0[0] != k) {
                Snd_PlaySe_3_00131600(0x66, arg0->xE);
            }
            gDatabookCharUpdateWrapBss_004A13E0[0] = k;
        }
        break;
    }
    Ui_LoadCharImage_3_00183B90(gDatabookCharUpdateWrapBss_004A11A0[gDatabookCharUpdateWrapBss_004A13E0[0]]);
}

#ifdef NONMATCHING
#pragma explicit_zero_data on
/* data twins (src/game/data/sbss.c): gDatabookCharUpdateWrapSbss_00202184, gDatabookCharUpdateWrapSbss_0020218C */
u32 gDatabookCharUpdateWrapSbss_00202184;
s32 gDatabookCharUpdateWrapSbss_0020218C;
/* data twins (src/game/data/load_menu_bss_004A1120.c): gDatabookCharUpdateWrapBss_004A11A0 */
s32 gDatabookCharUpdateWrapBss_004A11A0[0x80];
/* data twins (src/game/data/load_menu_bss_004A1120.c): gDatabookCharUpdateWrapBss_004A13E0 */
s32 gDatabookCharUpdateWrapBss_004A13E0[0x4];
extern u8 gDatabookCharUpdateWrapData_001F2E80[];
/* data group (src/game/data/databook_item_reset_data.c): D_001F2EC0__grp: gDatabookCharUpdateWrapData_001F2EC0@0x0 */
s32 D_001F2EC0__grp[0x8] __attribute__((aligned(16))) = { 0, 5, 0, (s32)gDatabookCharUpdateWrapData_001F2E80, 7, -0x3fc00000, 0, 0 };
/* data twins (src/game/data/databook_item_reset_data.c): gDatabookCharUpdateWrapData_001F2E80 */
u8 gDatabookCharUpdateWrapData_001F2E80[0x40] = { 0, 0, 0x40, 0xc0, 0xa6, 0xf, 0, 0, 0, 0, 0, 0xc0, 0xa5, 0xf, 0, 0, 0, 0, 0x80, 0xbf, 0xa4, 0xf, 0, 0, 0, 0, 0, 0, 0xa3, 0xf, 0, 0, 0, 0, 0x80, 0x3f, 0xa2, 0xf, 0, 0, 0, 0, 0, 0x40, 0xa1, 0xf, 0, 0, 0, 0, 0x40, 0x40, 0xa0, 0xf, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
/* data twins (src/game/data/sbss.c): gDbCharProcDrawInfoSbss_00202188 */
s32 gDbCharProcDrawInfoSbss_00202188;
/* data group (src/game/data/load_menu_bss_004A1120.c): gDbCharProcDrawInfoBss_004A13A0__grp: gDbCharProcDrawInfoBss_004A13A0@0x0, gDbCharProcDrawInfoBss_004A13B4@0x14, gDbCharProcDrawInfoBss_004A13CC@0x2c, gDbCharProcDrawInfoBss_004A13D0@0x30, gDbCharProcDrawInfoBss_004A13DC@0x3c */
unsigned char gDbCharProcDrawInfoBss_004A13A0__grp[0x40] __attribute__((aligned(16)));
#endif
