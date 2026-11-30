#include "m2c.h"
#include "include_asm.h"
#include "actor.h"
#include "game/data.h"
#include "game/ui.h"
#include "game/math.h"
typedef struct { f32 x, y; } V2;
typedef struct { u32 idx; s32 f4; u8 pad8[0x24]; f32 x; f32 y; u8 pad34[0xC]; } Ent;
typedef struct { u32 n; Ent *p; } L;
typedef struct { u8 pad[0x20]; L *l; } O;
typedef union { u128 q[2]; u32 w[8]; } Q2;
typedef UiArg Arg;
typedef struct { s32 state; s32 btn; s8 x8; s8 pad[5]; u8 xE; } P;
extern s32 *gDatabookItemDrawSdata_00201D3C;
#ifdef NONMATCHING
extern u8 gEquipDrawBss_00495B60[];
#endif
extern Q2 gDatabookItemResetData_001F2F40;
extern Flags8 D_004A1444[];
#ifndef NONMATCHING
extern f32 gDatabookItemDrawSbss_0020219C;
extern f32 gDatabookItemDrawSbss_002021A0;
extern s32 gDatabookItemDrawBss_004A1434[];
extern s32 gDatabookItemDrawBss_004A1438[];
extern f32 gDatabookItemDrawBss_004A143C[];
extern s32 gDatabookItemDrawSbss_00202194;
#else
/* data twins (src/game/data/sbss.c): gDatabookItemDrawSbss_0020219C */
static f32 gDatabookItemDrawSbss_0020219C;
/* data twins (src/game/data/sbss.c): gDatabookItemDrawSbss_002021A0 */
static f32 gDatabookItemDrawSbss_002021A0;
/* data twins (src/game/data/load_menu_bss_004A1120.c): gDatabookItemDrawBss_004A1434 */
static s32 gDatabookItemDrawBss_004A1434[0x1];
/* data twins (src/game/data/load_menu_bss_004A1120.c): gDatabookItemDrawBss_004A1438 */
static s32 gDatabookItemDrawBss_004A1438[0x1];
/* data twins (src/game/data/load_menu_bss_004A1120.c): gDatabookItemDrawBss_004A143C */
static f32 gDatabookItemDrawBss_004A143C[0x1];
/* data twins (src/game/data/sbss.c): gDatabookItemDrawSbss_00202194 */
static s32 gDatabookItemDrawSbss_00202194;
#endif
void DbItem_Open_0_001979C0(s32 arg0);
void DbItem_Update_0_00197B80(P *p);
void memset(void *, s32, s32);
void Menu_DrawFrame_0_00185390(f32, s32, s32, s32);
void Menu_DrawStatRing_0_00186440(f32, f32 *, f32 *, f32 *, f32 *);
void Equip_CalcStatBars_0_0019A370(f32 *, f32 *, f32 *, f32 *, s32);
s32 Save_TestItemBit_1_001A9B40(s16);
void Menu_DrawItemFrame_0_001DF470(f32, s32);
O* MenuLayout_Get_1_00189050(s32);
s8* MenuLayout_GetSub_1_00189020(s32);
f32 Vec2_Angle_1_00187460(V2 *, V2 *);
f32 sinf(f32);
f32 cosf(f32);
f32 sqrtf(f32);
void DbItemProc_DrawInfo_0_001973F0(s8 *o, s32 sel, u32 id, s32 n);
void Ui_DrawList_1_001829B0(Ent *, s8 *, void (*)(void), s32);
void UiAnim_SetColor_0_0017F890(s32, Q2 *, Arg *);
s32 UiAnim_SetTarget_1_0017F470(f32, s32, s32);
void DbItem_GetListName_1_00197F30(void);
void DbItemProc_Pos_0_00198100(void);
void Ui_LoadItemImage_3_00183DC0(s32);
s32 ItemSort_GetEntry_0_00195B80(s32, s32 *);
void Snd_PlaySe_3_00131600(s32, u8);

/* DbItem_DrawStats_0_00196F90 */
/* DbItem_DrawStats_0_00196F90 */

void DbItem_DrawStats_0_00196F90(f32 arg0) {
    f32 a[4];
    f32 b[4];
    f32 c[4];
    f32 d[4];
    s32 id;
    s32 ok;
    s32 m;
    f32 t;

    Equip_CalcStatBars_0_0019A370(a, b, c, d, gDatabookItemDrawSdata_00201D3C[gDatabookItemDrawBss_004A1430[0]]);
    id = gDatabookItemDrawSdata_00201D3C[gDatabookItemDrawBss_004A1430[0]];
    if (id < 0) {
        ok = 0;
    } else {
        ok = Save_TestItemBit_1_001A9B40(id);
    }
    if (ok != 0) {
        Menu_DrawStatRing_0_00186440(arg0, a, b, c, d);
    } else {
        memset(a, -1, 0x10);
        memset(b, -1, 0x10);
        Menu_DrawStatRing_0_00186440(arg0, a, b, NULL, NULL);
    }
    if (gDatabookItemDrawBss_004A1434[0] == 1) {
        gDatabookItemDrawSbss_002021A0 = 10.0f;
    }
    if (!(gDatabookItemDrawSbss_002021A0 <= 0.0f)) {
        gDatabookItemDrawSbss_002021A0 -= 1.0f;
        gDatabookItemDrawSbss_0020219C = Approachf_3_00187770(gDatabookItemDrawSbss_0020219C, -2.99f, 3.5f);
    } else {
        gDatabookItemDrawSbss_0020219C = Approachf_3_00187770(gDatabookItemDrawSbss_0020219C, -0.02f, 3.5f);
    }
    Menu_DrawFrame_0_00185390(arg0 + gDatabookItemDrawSbss_0020219C, 1, gDatabookItemDrawSbss_00202198, gDatabookItemDrawBss_004A1430[0]);
    t = arg0 + gDatabookItemDrawSbss_0020219C;
    m = gDatabookItemDrawSdata_00201D38;
    Menu_DrawItemFrame_0_001DF470(t, m == 1 ? -1 : m);
}

/* DbItem_DrawRing_0_00197130 */

void DbItem_DrawRing_0_00197130(s32 arg, f32 ang) {
    u32 i;
    L *l;
    s8 *base;
    Ent e;
    V2 q;
f32 d, a, t, dx, dy;
    l = MenuLayout_Get_1_00189050(2)->l;
    base = MenuLayout_GetSub_1_00189020(2);
    Menu_DrawBackground_0_00187B20(0);
    for (i = 0; i < l->n; i++) {
        e = l->p[i];
        {
        V2 p = {0};
        if (e.f4 == 100) {
            p.x = -70.0f;
            p.y = 276.0f;
        q.x = e.x;
        q.y = e.y;
        dx = e.x - -70.0f;
        dy = e.y - 276.0f;
        d = sqrtf(dx * dx + dy * dy);
        t = Vec2_Angle_1_00187460(&q, &p);
        a = t + ang;
        e.x = -70.0f + d * sinf(a);
        e.y = 276.0f + d * cosf(a);
        } else {
            p.x = 735.0f;
            p.y = 129.0f;
        q.x = e.x;
        q.y = e.y;
        dx = e.x - 735.0f;
        dy = e.y - 129.0f;
        d = sqrtf(dx * dx + dy * dy);
        t = Vec2_Angle_1_00187460(&q, &p);
        a = t + ang;
        e.x = 735.0f + d * sinf(a);
        e.y = 129.0f + d * cosf(a);
        }
        }
        Ui_DrawList_1_001829B0(&e, base + l->p[i].idx * 8, DbItemProc_DrawInfo_0_001973F0, arg);
    }
}

/* DbItemProc_DrawInfo_0_001973F0 */
typedef struct { f32 m[4]; f32 x; f32 y; } S_DbItemProc_DrawInfo_0_001973F0;
typedef union { u32 w; u8 b[4]; } Col_DbItemProc_DrawInfo_0_001973F0;
typedef struct { u8 pad[4]; s32 x4; u8 pad8[8]; u8 x10[0x10]; u8 x20[0x10]; } Sprite_DbItemProc_DrawInfo_0_001973F0;
typedef struct { u8 p0[0x54]; Sprite_DbItemProc_DrawInfo_0_001973F0 *x54; u8 p58[4]; Sprite_DbItemProc_DrawInfo_0_001973F0 *x5C; } Sub_DbItemProc_DrawInfo_0_001973F0;
typedef struct { u8 pad[4]; u16 weight; u8 pad6[0x1A]; u16 x20; u8 pad22[0x1A]; u8 x3C; u8 pad3D[0x53]; } E_DbItemProc_DrawInfo_0_001973F0;
typedef struct { u8 pad[0x14]; f32 x14; f32 x18; u8 pad1C[0x10]; f32 x2C; f32 x30; u8 pad34[8]; u32 x3C; } Win_DbItemProc_DrawInfo_0_001973F0;
extern S_DbItemProc_DrawInfo_0_001973F0 gDbItemProcDrawInfoData_001F2F60[] __attribute__((aligned(16)));
#ifndef NONMATCHING
extern s8 gDbItemProcDrawInfoRodata_001FD368[];
extern s8 gDbItemProcDrawInfoRodata_001FD370[];
extern s8 gDbItemProcDrawInfoRodata_001FD378[];
extern s8 gStr31f_001FD380[];
#else
/* data twins (src/game/data/databook_item_reset_rodata.c): gDbItemProcDrawInfoRodata_001FD368 */
static s8 gDbItemProcDrawInfoRodata_001FD368[0x8] = { 0x25, 0x64, 0x20, -0x7f, -0x6d, 0, 0, 0 };
/* data twins (src/game/data/databook_item_reset_rodata.c): gDbItemProcDrawInfoRodata_001FD370 */
static s8 gDbItemProcDrawInfoRodata_001FD370[0x8] = { 0x2d, 0x2d, 0x2d, 0, 0, 0, 0, 0 };
/* data twins (src/game/data/databook_item_reset_rodata.c): gDbItemProcDrawInfoRodata_001FD378 */
static s8 gDbItemProcDrawInfoRodata_001FD378[0x8] = { 0x25, 0x64, 0, 0, 0, 0, 0, 0 };
/* data twins (src/game/data/databook_item_reset_rodata.c): gStr31f_001FD380 */
static s8 gStr31f_001FD380[0x6] = "%3.1f\000";
#endif
extern s32 gDatabookItemResetSbss_00202190;
extern Win_DbItemProc_DrawInfo_0_001973F0 gDbItemProcDrawInfoBss_004A13F0;
void Ui_DrawSprite_2_00181680(s32, void *, void *, void *, S_DbItemProc_DrawInfo_0_001973F0 *, s32);
#define MenuLayout_GetSub_1_00189020 MenuLayout_GetSub_1_00189020__as_DbItemProc_DrawInfo_0_001973F0
Sub_DbItemProc_DrawInfo_0_001973F0 *MenuLayout_GetSub_1_00189020__as_DbItemProc_DrawInfo_0_001973F0(s32);
void sprintf(s8 *, s8 *, ...);
void strcpy(s8 *, s8 *);
void Text_Draw_2_001875C0(f32, f32, f32, s8 *, s32, u32);
void Ui_DrawWindow_0_00183650(Win_DbItemProc_DrawInfo_0_001973F0 *);
E_DbItemProc_DrawInfo_0_001973F0 *Item_GetTable_1_001AFC90(void);
s32 Item_GetCategory_0_001AFBD0(s32);

void DbItemProc_DrawInfo_0_001973F0(s8 *o, s32 sel, u32 id, s32 n) {
    s32 k = (s16)n;
    S_DbItemProc_DrawInfo_0_001973F0 t __attribute__((aligned(16))) = gDbItemProcDrawInfoData_001F2F60[0];
    s8 buf[0x100] = {0};
    Col_DbItemProc_DrawInfo_0_001973F0 col;
    Sprite_DbItemProc_DrawInfo_0_001973F0 *q;
    E_DbItemProc_DrawInfo_0_001973F0 *e;
    E_DbItemProc_DrawInfo_0_001973F0 *r;

    if (id < 300) {
        t.x = *(f32 *)(o + 0x30);
        t.y = *(f32 *)(o + 0x34);
        if (id == 0) {
            o[0x2C] = 0x40;
            o[0x2D] = 0x40;
            o[0x2E] = 0x40;
        }
        Ui_DrawSprite_2_00181680(*(s32 *)(o + 0x28), o, o + 0x10, o + 0x2C, &t, id);
        return;
    }
    if (id == 500) {
        q = &MenuLayout_GetSub_1_00189020(0)->x54[19];
        col.w = 0x30808080;
        t.x = *(f32 *)(o + 0x38);
        t.y = *(f32 *)(o + 0x3C);
        Ui_DrawSprite_2_00181680(q->x4, q->x10, q->x20, &col, &t, id);
    }
    if (id == 0x1F5) {
        col.w = 0x80808080;
        sprintf(buf, gDbItemProcDrawInfoRodata_001FD368, gDatabookItemResetSbss_00202190);
        Text_Draw_2_001875C0(*(f32 *)(o + 0x38), *(f32 *)(o + 0x3C), 0.9f, buf, 2, col.w);
    }
    switch (id) {
    case 0x12C:
        q = &MenuLayout_GetSub_1_00189020(0)->x54[sel + 15];
        col.w = 0x30808080;
        t.x = *(f32 *)(o + 0x38);
        t.y = *(f32 *)(o + 0x3C);
        Ui_DrawSprite_2_00181680(q->x4, q->x10, q->x20, &col, &t, id);
        break;
    case 0x12D:
        q = &MenuLayout_GetSub_1_00189020(0)->x5C[sel + 15];
        col.w = 0x30808080;
        t.m[0] = 1.1f;
        t.m[3] = 1.0f;
        t.x = *(f32 *)(o + 0x38) - 5.0f;
        t.y = *(f32 *)(o + 0x3C) - 4.0f;
        Ui_DrawSprite_2_00181680(q->x4, q->x10, q->x20, &col, &t, id);
        break;
    }
    switch (sel) {
    case 0:
        switch (id) {
        case 0x2711:
            gDbItemProcDrawInfoBss_004A13F0.x2C = *(f32 *)(o + 0x38);
            gDbItemProcDrawInfoBss_004A13F0.x30 = *(f32 *)(o + 0x3C);
            gDbItemProcDrawInfoBss_004A13F0.x14 = 1.25f;
            gDbItemProcDrawInfoBss_004A13F0.x18 = 1.25f;
            gDbItemProcDrawInfoBss_004A13F0.x3C = 0x80FFFFFF;
            Ui_DrawWindow_0_00183650(&gDbItemProcDrawInfoBss_004A13F0);
            break;
        }
        break;
    case 1:
        switch (id) {
        case 0x12F:
            if (n > 0) {
                e = Item_GetTable_1_001AFC90() + n;
                if (Item_GetCategory_0_001AFBD0((s16)k) == 0) {
                    strcpy(buf, gDbItemProcDrawInfoRodata_001FD370);
                } else if (Item_GetCategory_0_001AFBD0((s16)k) == 1) {
                    r = Item_GetTable_1_001AFC90() + (s16)k;
                    sprintf(buf, gDbItemProcDrawInfoRodata_001FD378, r->x3C);
                    switch (r->x20) {
                    case 5:
                    case 6:
                        strcpy(buf, gDbItemProcDrawInfoRodata_001FD370);
                        break;
                    }
                } else {
                    sprintf(buf, gDbItemProcDrawInfoRodata_001FD378, e->x3C);
                }
                col.w = 0x80808080;
                Text_Draw_2_001875C0(*(f32 *)(o + 0x38) - 20.0f, *(f32 *)(o + 0x3C) - 4.0f, 0.9f, buf, 0, col.w);
            }
            break;
        case 0x130:
            break;
        }
        break;
    case 2:
        switch (id) {
        case 0x12E:
            if (n > 0) {
                e = Item_GetTable_1_001AFC90() + n;
                col.w = 0x80808080;
                /* float to double: an fptodp call generated with stale argument
                 * registers (tools/mwcc_prime/dp_compare.c, config/game_cflags.txt) */
                sprintf(buf, gStr31f_001FD380, e->weight / 10.0f);
                Text_Draw_2_001875C0(*(f32 *)(o + 0x38) - 20.0f, *(f32 *)(o + 0x3C) - 4.0f, 0.9f, buf, 2, col.w);
            } else {
                col.w = 0x80808080;
                strcpy(buf, gDbItemProcDrawInfoRodata_001FD370);
                Text_Draw_2_001875C0(*(f32 *)(o + 0x38) - 20.0f, *(f32 *)(o + 0x3C) - 4.0f, 0.9f, buf, 2, col.w);
            }
            break;
        }
        break;
    }
}
#undef MenuLayout_GetSub_1_00189020

/* DbItem_Open_0_001979C0 */
#define DbItem_Update_0_00197B80 DbItem_Update_0_00197B80__as_DbItem_Open_0_001979C0
void DbItem_Update_0_00197B80__as_DbItem_Open_0_001979C0();

/* DbItem_Open_0_001979C0 */
void DbItem_Update_0_00197B80__as_DbItem_Open_0_001979C0();

void DbItem_Open_0_001979C0(s32 arg0) {
    Q2 q;
    Arg a;

    if (!(gDatabookItemDrawBss_004A143C[0] <= 0.0f)) {
        gDatabookItemDrawBss_004A143C[0] -= 1.0f;
        D_004A1444[0].f.b1 = 0;
    } else {
        switch (gDatabookItemDrawBss_004A1434[0]) {
        case 1:
            gDatabookItemDrawBss_004A1430[0] = 0;
            gDatabookItemDrawSdata_00201D38 = gDatabookItemDrawBss_004A1438[0];
            DbItem_LoadEntry_0_00197F90(gDatabookItemDrawSdata_00201D38);
            q = gDatabookItemResetData_001F2F40;
            a.fn = DbItem_GetListName_1_00197F30;
            a.f = -3.0f;
            a.cb = DbItemProc_Pos_0_00198100;
            a.a = 0;
            a.b = 0;
            a.p = (s32)gDatabookItemDrawSdata_00201D3C;
            a.n = gDatabookItemDrawSbss_00202198;
            UiAnim_SetColor_0_0017F890(gDatabookItemDrawSdata_00201D38, &q, &a);
            UiAnim_SetVisible_1_0017F7C0(gDatabookItemDrawSdata_00201D38, 1, 1);
            UiAnim_SetTarget_1_0017F470(gDatabookItemDrawBss_004A1430[0], gDatabookItemDrawSdata_00201D38, 1);
        }
        gDatabookItemDrawBss_004A1434[0] = 0;
        gDatabookItemDrawBss_004A1438[0] = 0;
        D_004A1444[0].f.b1 = 1;
        gDatabookItemDrawBss_004A1440[0] += 8.0f;
        if (!(gDatabookItemDrawBss_004A1440[0] <= 128.0f)) {
            gDatabookItemDrawBss_004A1440[0] = 128.0f;
        }
    }
    if (D_004A1444[0].f.b1) {
        DbItem_Update_0_00197B80(arg0);
    }
}

/* DbItem_Update_0_00197B80 */

#undef DbItem_Update_0_00197B80
void DbItem_Update_0_00197B80(P *p) {
    s32 sel;

    switch (p->state) {
    case 25:
        gDatabookItemDrawSdata_00201D38 = 6;
        gDatabookItemDrawBss_004A1430[0] = 0;
        gDatabookItemDrawSbss_00202194 = 0;
        DbItem_LoadEntry_0_00197F90(6);
        DbItem_ResetLayout_0_00197DD0();
        break;
    case 22:
        sel = gDatabookItemDrawBss_004A1430[0];
        if (p->btn & 0x4000) {
            Snd_PlaySe_3_00131600(0x69, p->xE);
            p->x8 = 0x18;
            p->btn = 0;
            p->state = 0x1A;
            UiAnim_SetVisible_1_0017F7C0(gDatabookItemDrawSdata_00201D38, 0, 1);
            return;
        }
        if (p->btn & 0x10) {
            sel--;
        } else if (p->btn & 0x40) {
            sel++;
        } else if (p->btn & 0x480) {
            gDatabookItemDrawBss_004A1430[0] = 0;
            gDatabookItemDrawBss_004A1434[0] = 1;
            gDatabookItemDrawSbss_00202194--;
            gDatabookItemDrawBss_004A1438[0] = ItemSort_GetEntry_0_00195B80(7, &gDatabookItemDrawSbss_00202194);
            *(s32 *)gDatabookItemDrawBss_004A1440 = 0;
            UiAnim_SetVisible_1_0017F7C0(gDatabookItemDrawSdata_00201D38, 0, 1);
            Snd_PlaySe_3_00131600(0x66, p->xE);
            p->btn = 0;
        } else if (p->btn & 0x820) {
            gDatabookItemDrawBss_004A1430[0] = 0;
            gDatabookItemDrawBss_004A1434[0] = 1;
            gDatabookItemDrawSbss_00202194++;
            gDatabookItemDrawBss_004A1438[0] = ItemSort_GetEntry_0_00195B80(7, &gDatabookItemDrawSbss_00202194);
            *(s32 *)gDatabookItemDrawBss_004A1440 = 0;
            UiAnim_SetVisible_1_0017F7C0(gDatabookItemDrawSdata_00201D38, 0, 1);
            Snd_PlaySe_3_00131600(0x66, p->xE);
            p->btn = 0;
        }
        if (gDatabookItemDrawSbss_00202198 != 0) {
            sel = (sel + gDatabookItemDrawSbss_00202198) % gDatabookItemDrawSbss_00202198;
        }
        if (UiAnim_SetTarget_1_0017F470(gDatabookItemDrawBss_004A1430[0], gDatabookItemDrawSdata_00201D38, 0) != 0) {
            if (gDatabookItemDrawBss_004A1430[0] != sel) {
                Snd_PlaySe_3_00131600(0x66, p->xE);
            }
            gDatabookItemDrawBss_004A1430[0] = sel;
        }
        p->btn = 0;
        break;
    }
    Ui_LoadItemImage_3_00183DC0(gDatabookItemDrawSdata_00201D3C[gDatabookItemDrawBss_004A1430[0]]);
}
#undef DbItem_Update_0_00197B80

#ifdef NONMATCHING
#pragma explicit_zero_data on
extern u8 gEquipDrawBss_00495B60[];
/* data twins (src/game/data/sdata.c): gDatabookItemDrawSdata_00201D38, gDatabookItemDrawSdata_00201D3C */
s32 gDatabookItemDrawSdata_00201D38 = 6;
s32 *gDatabookItemDrawSdata_00201D3C = (s32 *)gEquipDrawBss_00495B60;
/* data twins (src/game/data/sbss.c): gDatabookItemDrawSbss_00202198 */
s32 gDatabookItemDrawSbss_00202198;
/* data twins (src/game/data/load_menu_bss_004A1120.c): gDatabookItemDrawBss_004A1430, gDatabookItemDrawBss_004A1440 */
s32 gDatabookItemDrawBss_004A1430[0x1];
f32 gDatabookItemDrawBss_004A1440[0x4];
/* data group (src/game/data/databook_item_reset_data.c): D_001F2F60__grp: gDbItemProcDrawInfoData_001F2F60@0x0 */
f32 D_001F2F60__grp[0x8] __attribute__((aligned(16))) = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };
/* data group (src/game/data/load_menu_bss_004A1120.c): gDbItemProcDrawInfoBss_004A13F0__grp: gDbItemProcDrawInfoBss_004A13F0@0x0, gDbItemProcDrawInfoBss_004A1404@0x14, gDbItemProcDrawInfoBss_004A141C@0x2c, gDbItemProcDrawInfoBss_004A1420@0x30, gDbItemProcDrawInfoBss_004A142C@0x3c */
unsigned char gDbItemProcDrawInfoBss_004A13F0__grp[0x40] __attribute__((aligned(16)));
#endif
