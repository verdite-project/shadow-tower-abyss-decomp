#include "m2c.h"
#include "include_asm.h"
#include "common.h"
#include "game/player.h"
#include "game/sound.h"
#include "game/ui.h"
#include "game/math.h"
typedef union { u128 q; u32 w[4]; } V;
typedef union { u32 w; u8 b[4]; } C_ItemMenu_Draw_0_0019C6D0;
typedef void (*Fn)(void);
typedef struct { s32 idx; s32 x4; s32 x8[9]; f32 f2C; s32 x30[4]; } A;
typedef struct { s32 idx; s32 x4; s32 x8; f32 fC; s32 x10[12]; } B;
typedef struct { u32 n; A *e; } LA;
typedef struct { u32 n; B *e; } LB;
typedef struct { f32 m[4]; f32 x; f32 y; } S;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { f32 x, y; } V2;
typedef struct { u32 idx; s32 f4; u8 pad8[0x24]; f32 x; f32 y; u8 pad34[0xC]; } Ent;
typedef struct { u32 n; Ent *p; } L;
typedef struct { L *l; } O;
typedef union { u128 q[2]; u32 w[8]; } Q2;
typedef UiArg Arg;
typedef struct { u8 b0 : 1; } F;
typedef struct { s32 state; s32 buttons; u8 next; u8 pad[5]; u8 pad_e; } Menu;
typedef struct { u8 b0:1; } BF;
typedef struct { u8 pad[0xA]; u16 xA; u8 pc[0x1D]; u8 x29; u8 p2a[0x66]; } E_ItemMenu_BuildList_1_0019DCF0;
typedef struct { u8 pad[2]; u8 x2; u8 x3; } C_ItemMenu_Open_0_0019D290;
typedef struct { char p0[0xA]; u16 h; char pc[0x1D]; u8 b; char rest[0x66]; } E_ItemMenu_IsUsable_0_0019DE30;
extern Fn gItemMenuDrawData_001F28D0[];
extern V gItemMenuDrawData_001F3120[];
extern V gItemMenuDrawData_001F3130[];
#ifdef NONMATCHING
extern u8 gEquipDrawBss_00495B60[];
extern u8 gEquipDrawBss_00496B60[];
#endif
extern s8 gItemMenuDrawBss_004A32A0[];
extern S gItemMenuDrawData_001F3100[] __attribute__((aligned(16)));
extern s8 gItemMenuProcDrawInfoBss_004A3150[];
extern u8 gItemMenuDrawBss_004A329C[];
extern Q2 gItemMenuDrawData_001F30C0;
#ifndef NONMATCHING
extern f32 gItemMenuDrawSdata_00201D70;
extern f32 gItemMenuDrawSdata_00201D74;
extern s32 *gItemMenuDrawSdata_00201D68;
extern s32 gItemMenuDrawSbss_002021E4;
extern s32 gItemMenuDrawSbss_002021E8;
extern s32 gItemMenuDrawSbss_002021F8;
extern s32 gItemMenuDrawSbss_00202200;
extern s32 gItemMenuDrawBss_004A3290[];
extern s8 gItemMenuDrawRodata_001FD5B0[];
extern s32 gItemMenuDrawSbss_002021E0;
extern s32 gItemMenuDrawSbss_002021EC;
extern s32 gItemMenuDrawSbss_002021F4;
extern s32 gItemMenuDrawBss_004A3294[];
extern f32 gItemMenuDrawBss_004A3298[];
extern s32 gItemMenuDrawSbss_002021F0;
extern s32 gItemMenuDrawSbss_002021FC;
extern f32 *gItemMenuDrawSdata_00201D6C;
#else
/* data twins (src/game/data/sdata.c): gItemMenuDrawSdata_00201D70 */
static f32 gItemMenuDrawSdata_00201D70 = -2.99f;
/* data twins (src/game/data/sdata.c): gItemMenuDrawSdata_00201D74 */
static f32 gItemMenuDrawSdata_00201D74 = -300.0f;
/* data twins (src/game/data/sdata.c): gItemMenuDrawSdata_00201D68 */
static s32 *gItemMenuDrawSdata_00201D68 = (s32 *)gEquipDrawBss_00495B60;
/* data twins (src/game/data/sbss.c): gItemMenuDrawSbss_002021E4 */
static s32 gItemMenuDrawSbss_002021E4;
/* data twins (src/game/data/sbss.c): gItemMenuDrawSbss_002021E8 */
static s32 gItemMenuDrawSbss_002021E8;
/* data twins (src/game/data/sbss.c): gItemMenuDrawSbss_002021F8 */
static s32 gItemMenuDrawSbss_002021F8;
/* data twins (src/game/data/sbss.c): gItemMenuDrawSbss_00202200 */
static s32 gItemMenuDrawSbss_00202200;
/* data twins (src/game/data/item_menu_draw_bss.c): gItemMenuDrawBss_004A3290 */
static s32 gItemMenuDrawBss_004A3290[0x1];
/* data twins (src/game/data/item_menu_draw_rodata.c): gItemMenuDrawRodata_001FD5B0 */
static s8 gItemMenuDrawRodata_001FD5B0[0x8] = "+%d\000\000\000\000\000";
/* data twins (src/game/data/sbss.c): gItemMenuDrawSbss_002021E0 */
static s32 gItemMenuDrawSbss_002021E0;
/* data twins (src/game/data/sbss.c): gItemMenuDrawSbss_002021EC */
static s32 gItemMenuDrawSbss_002021EC;
/* data twins (src/game/data/sbss.c): gItemMenuDrawSbss_002021F4 */
static s32 gItemMenuDrawSbss_002021F4;
/* data twins (src/game/data/item_menu_draw_bss.c): gItemMenuDrawBss_004A3294 */
static s32 gItemMenuDrawBss_004A3294[0x1];
/* data twins (src/game/data/item_menu_draw_bss.c): gItemMenuDrawBss_004A3298 */
static f32 gItemMenuDrawBss_004A3298[0x1];
/* data twins (src/game/data/sbss.c): gItemMenuDrawSbss_002021F0 */
static s32 gItemMenuDrawSbss_002021F0;
/* data twins (src/game/data/sbss.c): gItemMenuDrawSbss_002021FC */
static s32 gItemMenuDrawSbss_002021FC;
/* data twins (src/game/data/sdata.c): gItemMenuDrawSdata_00201D6C */
static f32 *gItemMenuDrawSdata_00201D6C = (f32 *)gEquipDrawBss_00496B60;
#endif
extern BF gItemMenuDrawBss_004A329C__as_ItemMenu_Update_0_0019D580[];
extern BF gItemMenuDrawBss_004A329C__as_ItemMenu_UseItem_0_0019DA70[];
extern u8 gItemMenuDrawBss_004A32A0__as_ItemMenu_UseItem_0_0019DA70[];
void ItemMenu_Draw_0_0019C6D0(u8 *arg0);
void ItemMenu_DrawStats_0_0019C9B0(f32 f);
void ItemMenuProc_DrawGauge_0_0019CB90(s8 *a0, s32 a1, u32 a2);
void ItemMenu_DrawRing_0_0019CCF0(s32 arg, f32 ang);
void ItemMenu_Open_0_0019D290(s32 *arg0);
void* DbItem_FindA_1_0019D4A0(s32 id);
void* DbItem_Find_1_0019D510(s32 id);
void ItemMenu_Update_0_0019D580(Menu *m);
void ItemMenu_UseItem_0_0019DA70(Menu *m);
void ItemMenu_BuildList_1_0019DCF0(void);
void ItemMenuProc_Pos_0_0019DE90(s32 i, s8 *a1, s8 *a2);
void Text_Draw_2_001875C0(s32, s32, u32, f32, f32, f32);
void Menu_DrawFrame_0_00185390(f32, s32, s32, s32);
void Ui_DrawSpriteRotated_1_00182080(s32, f32, V *, V *, C_ItemMenu_Draw_0_0019C6D0 *, s32);
s32 DbItem_GetCount_1_001958A0(void);
s32 DbTable_FindA_0_001957E0(s32, s32);
s8* MenuLayout_Get_1_00189050(s32);
s32 MenuLayout_GetSub_1_00189020(s32);
void Ui_DrawList_1_001829B0(void *, s32, void (*)(), s32);
void MenuProc_DrawStatValue_0_00186990(void);
s32 PlayerData_Get_2_001C9BA0();
s32 Menu_CalcStatBar_0_001866B0(s32, s32, s32, s8 *, s32);
void Ui_DrawSprite_2_00181680(s32, s8 *, s8 *, void *, S *, s32);
void sprintf(s8 *, s8 *, s32);
f32 Vec2_Angle_1_00187460(V2 *, V2 *);
f32 sinf(f32);
f32 cosf(f32);
f32 sqrtf(f32);
void ItemMenuProc_DrawInfo_0_0019CEF0(s8 *a0, s32 a1, u32 a2, s32 a3);
void ItemMenu_DrawRing_0_0019CCF0__as_ItemMenu_Draw_0_0019C6D0(f32, s32);
void ItemMenu_DrawStats_0_0019C9B0__as_ItemMenu_Draw_0_0019C6D0(u8 *, f32);
void Text_Draw_2_001875C0__as_ItemMenuProc_DrawGauge_0_0019CB90(f32, f32, f32, s32, s32, Col);
O* MenuLayout_Get_1_00189050__as_ItemMenu_DrawRing_0_0019CCF0(s32);
s8* MenuLayout_GetSub_1_00189020__as_ItemMenu_DrawRing_0_0019CCF0(s32);
void Ui_DrawList_1_001829B0__as_ItemMenu_DrawRing_0_0019CCF0(Ent *, s8 *, void (*)(void), s32);
void UiAnim_SetColor_0_0017F890(s32, Q2 *, Arg *);
void UiAnim_SetTarget_1_0017F470(f32, s32, s32);
void Ui_LoadItemImage_3_00183DC0(s32);
void* DbTable_FindB_0_00195840(void *h, s32 id);
void Snd_PlaySe_3_00131600(s32, u8);
void Player_OnEnemyKilled_1_001CB980(void *);
void memset(void *, s32, s32);
void Player_RecalcStats_1_001CEDC0(s32);
void Inventory_ChangeCount_1_001CBED0(s16, s32, s32);
void SndEmit_SetEnabled_0_0012F6E0(s32);
void Player_UseItem_1_001CAEF0(s16);
E_ItemMenu_BuildList_1_0019DCF0* Item_GetTable_1_001AFC90(void);
s32 ItemSort_GetCount_0_00195BE0(s32);
C_ItemMenu_Open_0_0019D290* Inventory_GetEntry_1_001CC3F0(s16);
void UiAnim_Get_1_0017F840(s32, s32 *);
void ItemMenu_Update_0_0019D580__as_ItemMenu_Open_0_0019D290(s32 *);
void ItemMenu_UseItem_0_0019DA70__as_ItemMenu_Open_0_0019D290(s32 *);
void DbItem_Find_1_0019D510__as_ItemMenu_Open_0_0019D290(void);
void ItemMenuProc_Pos_0_0019DE90__as_ItemMenu_Open_0_0019D290(void);
s32 UiAnim_SetTarget_1_0017F470__as_ItemMenu_UseItem_0_0019DA70(s32, s32, f32);
E_ItemMenu_IsUsable_0_0019DE30* Item_GetTable_1_001AFC90__as_ItemMenu_IsUsable_0_0019DE30(s32 i);

/* func_0019C6D0_ */
/* ItemMenu_Draw_0_0019C6D0 */
#define ItemMenu_DrawRing_0_0019CCF0 ItemMenu_DrawRing_0_0019CCF0__as_ItemMenu_Draw_0_0019C6D0
#define ItemMenu_DrawStats_0_0019C9B0 ItemMenu_DrawStats_0_0019C9B0__as_ItemMenu_Draw_0_0019C6D0
static inline s32 get(s32 id) {
    s32 t = DbItem_GetCount_1_001958A0();
    if (id == 0) {
        return 0;
    }
    if (id == -1) {
        return 0;
    }
    if (t == 0) {
        return 0;
    }
    return DbTable_FindA_0_001957E0(t, id);
}

void ItemMenu_Draw_0_0019C6D0(u8 *arg0) {
    C_ItemMenu_Draw_0_0019C6D0 c;
    C_ItemMenu_Draw_0_0019C6D0 col;
    V a;
    V b;
    s32 id;
    s32 k;
    f32 f;

    gItemMenuDrawData_001F28D0[0]();
    Menu_SetFlags_0_0018A310(0xC);
    if (arg0[8] == 0x15) {
        gItemMenuDrawSdata_00201D70 = Approachf_3_00187770(gItemMenuDrawSdata_00201D70, -0.02f, 3.5f);
        id = gItemMenuDrawSdata_00201D68[gItemMenuDrawBss_004A3290[0]];
        if (id > 0) {
            c.w = 0x80808080;
            Text_Draw_2_001875C0(get(id), 2, *(u32 *)&c, 622.0f, 17.0f, 1.1f);
        }
    } else {
        gItemMenuDrawSdata_00201D70 = Approachf_3_00187770(gItemMenuDrawSdata_00201D70, -2.99f, 3.5f);
    }
    if (!(gItemMenuDrawSdata_00201D70 <= -2.89f)) {
        UiAnim_UpdateAll_1_0017F5C0();
        gItemMenuDrawSbss_002021E4 = 0;
        f = -gItemMenuDrawSdata_00201D70 / 1.5f;
        k = gItemMenuDrawSdata_00201D68[gItemMenuDrawBss_004A3290[0]];
        if (gItemMenuDrawSbss_002021F8 <= 0) {
            k = -1;
        }
        ItemMenu_DrawRing_0_0019CCF0(f, k);
        Menu_DrawFrame_0_00185390(-f, 1, gItemMenuDrawSbss_002021F8 - 1, gItemMenuDrawBss_004A3290[0]);
    }
    a = gItemMenuDrawData_001F3120[0];
    b = gItemMenuDrawData_001F3130[0];
    if (gItemMenuDrawSbss_002021E8 == 1) {
        gItemMenuDrawSdata_00201D74 = gItemMenuDrawSdata_00201D74 - (gItemMenuDrawSdata_00201D74 - 10.0f) / 4.0f;
        gItemMenuDrawSbss_00202200 = gItemMenuDrawSbss_00202200 - (gItemMenuDrawSbss_00202200 - 64.0f) / 4.0f;
    } else {
        gItemMenuDrawSdata_00201D74 = gItemMenuDrawSdata_00201D74 - (gItemMenuDrawSdata_00201D74 + 300.0f) / 4.0f;
        gItemMenuDrawSbss_00202200 = gItemMenuDrawSbss_00202200 - gItemMenuDrawSbss_00202200 / 4.0f;
    }
    col.w = 0;
    col.b[3] = gItemMenuDrawSbss_00202200;
    Ui_DrawSpriteRotated_1_00182080(0, 0.0f, &a, &b, &col, 0);
    ItemMenu_DrawStats_0_0019C9B0(arg0, gItemMenuDrawSdata_00201D74);
}
#undef ItemMenu_DrawRing_0_0019CCF0
#undef ItemMenu_DrawStats_0_0019C9B0

/* ItemMenu_DrawStats_0_0019C9B0 */
void ItemMenu_DrawStats_0_0019C9B0(f32 f) {
    A a;
    B b;
    LB *lb;
    s32 base2;
    u32 i;
    LA *la;
    s32 t;
    s32 base;

    la = *(LA **)(MenuLayout_Get_1_00189050(2) + 4);
    base = MenuLayout_GetSub_1_00189020(2);
    Menu_DrawBackground_0_00187B20(0);
    for (i = 0; i < la->n; i++) {
        a = la->e[i];
        a.f2C = f;
        Ui_DrawList_1_001829B0(&a, base + la->e[i].idx * 8, (void (*)())ItemMenuProc_DrawGauge_0_0019CB90, 0);
    }
    lb = *(LB **)(MenuLayout_Get_1_00189050(0) + 0x2C);
    base2 = MenuLayout_GetSub_1_00189020(0);
    t = PlayerData_Get_2_001C9BA0();
    Menu_DrawBackground_0_00187B20(0);
    for (i = 0; i < lb->n; i++) {
        b = lb->e[i];
        b.fC = f;
        Ui_DrawList_1_001829B0(&b, base2 + lb->e[i].idx * 8, MenuProc_DrawStatValue_0_00186990, Menu_CalcStatBar_0_001866B0(b.x4, t + 0x20, 0, gItemMenuDrawBss_004A32A0, 0));
    }
}

/* ItemMenuProc_DrawGauge_0_0019CB90 */
#define Text_Draw_2_001875C0 Text_Draw_2_001875C0__as_ItemMenuProc_DrawGauge_0_0019CB90

void ItemMenuProc_DrawGauge_0_0019CB90(s8 *a0, s32 a1, u32 a2) {
    S t __attribute__((aligned(16)));
    Col col;

    if (a2 < 300) {
        t = gItemMenuDrawData_001F3100[0];
        t.x = *(f32 *)(a0 + 0x30);
        t.y = *(f32 *)(a0 + 0x34);
        Ui_DrawSprite_2_00181680(*(s32 *)(a0 + 0x28), a0, a0 + 0x10, a0 + 0x2C, &t, a2);
        return;
    }
    if ((gItemMenuDrawBss_004A329C[0] & 1) && gItemMenuDrawSbss_002021E0 + 300 == a2) {
        Ui_DrawGauge_0_00182EF0(*(f32 *)(a0 + 0x38) - 6.0f, *(f32 *)(a0 + 0x3C), 171.0f + *(f32 *)(a0 + 0x38), *(f32 *)(a0 + 0x3C), 0.0f, 0.0f, 128.0f);
    }
    if (a2 == 500) {
        sprintf(gItemMenuProcDrawInfoBss_004A3150, gItemMenuDrawRodata_001FD5B0, gItemMenuDrawSbss_002021EC);
        *(u32 *)&col = 0x80808080;
        Text_Draw_2_001875C0(*(f32 *)(a0 + 0x38), *(f32 *)(a0 + 0x3C), 1.1f, (s32)gItemMenuProcDrawInfoBss_004A3150, 2, col);
    }
}
#undef Text_Draw_2_001875C0

/* ItemMenu_DrawRing_0_0019CCF0 */
#define MenuLayout_Get_1_00189050 MenuLayout_Get_1_00189050__as_ItemMenu_DrawRing_0_0019CCF0
#define MenuLayout_GetSub_1_00189020 MenuLayout_GetSub_1_00189020__as_ItemMenu_DrawRing_0_0019CCF0
#define Ui_DrawList_1_001829B0 Ui_DrawList_1_001829B0__as_ItemMenu_DrawRing_0_0019CCF0

void ItemMenu_DrawRing_0_0019CCF0(s32 arg, f32 ang) {
    u32 i; L *l; s8 *base; Ent e; V2 q; f32 d, a, t, dx, dy;
    l = MenuLayout_Get_1_00189050(2)->l;
    base = MenuLayout_GetSub_1_00189020(2);
    Menu_DrawBackground_0_00187B20(0);
    for (i = 0; i < l->n; i++) {
        e = l->p[i];
        {
        V2 p = {0};
            p.x = -70.0f;
            p.y = 276.0f;
        q.x = e.x;
        q.y = e.y;
        dx = e.x - -70.0f; dy = e.y - 276.0f; d = sqrtf(dx * dx + dy * dy);
        t = Vec2_Angle_1_00187460(&q, &p);
        a = t + ang;
        e.x = -70.0f + d * sinf(a);
        e.y = 276.0f + d * cosf(a);
        }
        Ui_DrawList_1_001829B0(&e, base + l->p[i].idx * 8, ItemMenuProc_DrawInfo_0_0019CEF0, arg);
    }
}
#undef MenuLayout_Get_1_00189050
#undef MenuLayout_GetSub_1_00189020
#undef Ui_DrawList_1_001829B0
#undef ItemMenu_DrawRing_0_0019CCF0
#undef ItemMenu_DrawStats_0_0019C9B0
#undef Text_Draw_2_001875C0
#undef MenuLayout_Get_1_00189050
#undef MenuLayout_GetSub_1_00189020
#undef Ui_DrawList_1_001829B0

/* ItemMenuProc_DrawInfo_0_0019CEF0 */
typedef struct { u8 p0[0x4]; u16 weight; u8 p6[4]; u16 xA; u8 pC[0x1D]; u8 x29; u8 p2A[0x66]; } E_ItemMenuProc_DrawInfo_0_0019CEF0;
typedef struct { u8 p0[0x14]; f32 x14; f32 x18; u8 p1C[0x10]; f32 x2C; f32 x30; u8 p34[8]; u32 x3C; } Win_ItemMenuProc_DrawInfo_0_0019CEF0;
#ifndef NONMATCHING
extern S gItemMenuProcDrawInfoData_001F30E0 __attribute__((aligned(16)));
extern s8 gItemMenuProcDrawInfoRodata_001FD5B8[];
extern s8 gStrD_001FD5C0[];
extern s8 gStr31f_001FD5C8[];
#else
/* data twins (src/game/data/databook_item_reset_data.c): gItemMenuProcDrawInfoData_001F30E0 */
static S gItemMenuProcDrawInfoData_001F30E0 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f };
/* data twins (src/game/data/item_menu_draw_rodata.c): gItemMenuProcDrawInfoRodata_001FD5B8 */
static s8 gItemMenuProcDrawInfoRodata_001FD5B8[0x8] = { 0x25, 0x33, 0x64, 0, 0, 0, 0, 0 };
/* data twins (src/game/data/item_menu_draw_rodata.c): gStrD_001FD5C0 */
static s8 gStrD_001FD5C0[0x6] = "(+%d)\000";
/* data twins (src/game/data/item_menu_draw_rodata.c): gStr31f_001FD5C8 */
static s8 gStr31f_001FD5C8[0x6] = "%3.1f\000";
#endif
extern Win_ItemMenuProc_DrawInfo_0_0019CEF0 gItemMenuProcDrawInfoBss_004A3250;
void Ui_DrawWindow_0_00183650(Win_ItemMenuProc_DrawInfo_0_0019CEF0 *);
#define Text_Draw_2_001875C0 Text_Draw_2_001875C0__as_ItemMenuProc_DrawInfo_0_0019CEF0
void Text_Draw_2_001875C0__as_ItemMenuProc_DrawInfo_0_0019CEF0(f32, f32, f32, s8 *, s32, Col);
#define sprintf sprintf__as_ItemMenuProc_DrawInfo_0_0019CEF0
void sprintf__as_ItemMenuProc_DrawInfo_0_0019CEF0(s8 *, s8 *, ...);
#define Item_GetTable_1_001AFC90 Item_GetTable_1_001AFC90__as_ItemMenuProc_DrawInfo_0_0019CEF0
E_ItemMenuProc_DrawInfo_0_0019CEF0* Item_GetTable_1_001AFC90__as_ItemMenuProc_DrawInfo_0_0019CEF0(void);

static inline s32 isStackable(E_ItemMenuProc_DrawInfo_0_0019CEF0 *e) { if (e->xA == 0 && e->x29 == 5) return 1; return 0; }

void ItemMenuProc_DrawInfo_0_0019CEF0(s8 *a0, s32 a1, u32 a2, s32 a3) {
    S t __attribute__((aligned(16)));
    Col col;
    Col col2;
    s8 *q;
    E_ItemMenuProc_DrawInfo_0_0019CEF0 *e;

    t = gItemMenuProcDrawInfoData_001F30E0;
    if (a2 < 300) {
        t.x = *(f32 *)(a0 + 0x30);
        t.y = *(f32 *)(a0 + 0x34);
        if (a2 == 0) {
            a0[0x2C] = 0x40;
            a0[0x2D] = 0x40;
            a0[0x2E] = 0x40;
        }
        Ui_DrawSprite_2_00181680(*(s32 *)(a0 + 0x28), a0, a0 + 0x10, a0 + 0x2C, &t, a2);
        return;
    }
    switch (a2) {
    case 300:
        if (a3 > 0) {
            *(u32 *)&col = 0x80808080;
            if (isStackable(&Item_GetTable_1_001AFC90()[a3])) {
                sprintf(gItemMenuProcDrawInfoBss_004A3150, gItemMenuProcDrawInfoRodata_001FD5B8, Inventory_GetEntry_1_001CC3F0(a3)->x2);
                Text_Draw_2_001875C0(*(f32 *)(a0 + 0x38), *(f32 *)(a0 + 0x3C), 0.9f, gItemMenuProcDrawInfoBss_004A3150, 2, col);
                sprintf(gItemMenuProcDrawInfoBss_004A3150, gStrD_001FD5C0, Inventory_GetEntry_1_001CC3F0(a3)->x3);
                Text_Draw_2_001875C0(8.0f + *(f32 *)(a0 + 0x38), 3.0f + *(f32 *)(a0 + 0x3C), 0.7f, gItemMenuProcDrawInfoBss_004A3150, 0, col);
            } else {
                sprintf(gItemMenuProcDrawInfoBss_004A3150, gItemMenuProcDrawInfoRodata_001FD5B8, Inventory_GetEntry_1_001CC3F0(a3)->x2);
                Text_Draw_2_001875C0(*(f32 *)(a0 + 0x38), *(f32 *)(a0 + 0x3C), 0.9f, gItemMenuProcDrawInfoBss_004A3150, 2, col);
            }
        }
        break;
    case 10001:
        gItemMenuProcDrawInfoBss_004A3250.x2C = *(f32 *)(a0 + 0x38);
        gItemMenuProcDrawInfoBss_004A3250.x30 = *(f32 *)(a0 + 0x3C);
        gItemMenuProcDrawInfoBss_004A3250.x14 = 1.25f;
        gItemMenuProcDrawInfoBss_004A3250.x18 = 1.25f;
        gItemMenuProcDrawInfoBss_004A3250.x3C = 0x80FFFFFF;
        Ui_DrawWindow_0_00183650(&gItemMenuProcDrawInfoBss_004A3250);
        break;
    case 400:
        if (a3 > 0) {
            e = &Item_GetTable_1_001AFC90()[a3];
            *(u32 *)&col2 = 0x80808080;
            /* the float goes to sprintf as a double: an fptodp call that mwccps2
             * generates with the argument registers of the soft-double helpers
             * before it in the run, here Quat_Slerp's compare (see
             * tools/mwcc_state.py and this unit's line in config/game_cflags.txt) */
            sprintf(gItemMenuProcDrawInfoBss_004A3150, gStr31f_001FD5C8, e->weight / 10.0f);
            Text_Draw_2_001875C0(*(f32 *)(a0 + 0x38), *(f32 *)(a0 + 0x3C), 0.9f, gItemMenuProcDrawInfoBss_004A3150, 0, col2);
        }
        break;
    case 500:
        q = *(s8 **)(MenuLayout_GetSub_1_00189020(0) + 0x54) + 0x330;
        t.x = *(f32 *)(a0 + 0x38);
        t.y = *(f32 *)(a0 + 0x3C);
        Ui_DrawSprite_2_00181680(*(s32 *)(q + 4), q + 0x10, q + 0x20, a0 + 0x2C, &t, 0);
        break;
    }
}
#undef Text_Draw_2_001875C0
#undef sprintf
#undef Item_GetTable_1_001AFC90

/* func_0019D290_ */
#define gItemMenuDrawBss_004A329C gItemMenuDrawBss_004A329C__as_func_0019D290_
extern F gItemMenuDrawBss_004A329C__as_func_0019D290_[];
#define gItemMenuDrawBss_004A32A0 gItemMenuDrawBss_004A32A0__as_func_0019D290_
extern u16 gItemMenuDrawBss_004A32A0__as_func_0019D290_[];
#define DbItem_GetCount_1_001958A0 DbItem_GetCount_1_001958A0__as_func_0019D290_
void* DbItem_GetCount_1_001958A0__as_func_0019D290_(void);
#define DbTable_FindA_0_001957E0 DbTable_FindA_0_001957E0__as_func_0019D290_
void* DbTable_FindA_0_001957E0__as_func_0019D290_(void *h, s32 id);

/* ItemMenu_Open_0_0019D290 */

void ItemMenu_Open_0_0019D290(s32 *arg0) {
    Q2 q;
    Arg a;

    if (*arg0 == 0x19) {
        gItemMenuDrawBss_004A3290[0] = 0;
        ItemMenu_BuildList_1_0019DCF0();
        q = gItemMenuDrawData_001F30C0;
        a.fn = DbItem_Find_1_0019D510;
        a.f = -3.0f;
        a.cb = ItemMenuProc_Pos_0_0019DE90;
        a.a = 0;
        a.b = 0;
        a.p = (s32)gItemMenuDrawSdata_00201D68;
        a.n = gItemMenuDrawSbss_002021F8;
        UiAnim_SetColor_0_0017F890(1, &q, &a);
        UiAnim_SetVisible_1_0017F7C0(1, 1, 1);
        gItemMenuDrawSbss_002021F4 = 2;
        UiAnim_SetTarget_1_0017F470(gItemMenuDrawBss_004A3290[0], 1, 1);
    }
    Ui_LoadItemImage_3_00183DC0(gItemMenuDrawSdata_00201D68[gItemMenuDrawBss_004A3290[0]]);
    if (gItemMenuDrawBss_004A329C[0].b0) {
        switch (gItemMenuDrawSbss_002021E8) {
        case 0:
            ItemMenu_UseItem_0_0019DA70(arg0);
            break;
        case 1:
            ItemMenu_Update_0_0019D580(arg0);
            break;
        }
    }
    if (!gItemMenuDrawBss_004A329C[0].b0) {
        gItemMenuDrawBss_004A3298[0] -= 1.0f;
        if (gItemMenuDrawBss_004A3298[0] < 0.0f) {
            gItemMenuDrawBss_004A329C[0].b0 = 1;
            switch (gItemMenuDrawBss_004A3294[0]) {
            case 1:
                gItemMenuDrawSbss_002021E8 = 0;
                gItemMenuDrawBss_004A3298[0] = 15.0f;
                gItemMenuDrawBss_004A329C[0].b0 = 0;
                break;
            case 2:
                gItemMenuDrawSbss_002021E8 = 1;
                break;
            }
            gItemMenuDrawBss_004A3294[0] = -1;
            return;
        }
        gItemMenuDrawBss_004A329C[0].b0 = 0;
        return;
    }
}

/* DbItem_FindA_1_0019D4A0 */
void *DbItem_FindA_1_0019D4A0(s32 id)
{
    void *h = DbItem_GetCount_1_001958A0();
    if (!id)
        return NULL;
    if (id == -1)
        return NULL;
    if (h)
        return DbTable_FindA_0_001957E0(h, id);
    return NULL;
}

/* DbItem_Find_1_0019D510 */
void *DbItem_Find_1_0019D510(s32 id)
{
    void *h = DbItem_GetCount_1_001958A0();
    if (!id)
        return NULL;
    if (id == -1)
        return NULL;
    if (h)
        return DbTable_FindB_0_00195840(h, id);
    return NULL;
}

/* ItemMenu_Update_0_0019D580 */

void ItemMenu_Update_0_0019D580(Menu *m) {
    s32 n;

    PlayerData_Get_2_001C9BA0();
    if (m->buttons & 0x10) {
        gItemMenuDrawSbss_002021E0--;
        gItemMenuDrawSbss_002021FC = 0;
        if (gItemMenuDrawSbss_002021E0 < 0) {
            gItemMenuDrawSbss_002021E0 = 0;
        } else {
            Snd_PlaySe_3_00131600(0x66, m->pad_e);
        }
    } else if (m->buttons & 0x40) {
        gItemMenuDrawSbss_002021E0++;
        gItemMenuDrawSbss_002021FC = 0;
        if (gItemMenuDrawSbss_002021E0 > 7) {
            gItemMenuDrawSbss_002021E0 = 7;
        } else {
            Snd_PlaySe_3_00131600(0x66, m->pad_e);
        }
    } else if (m->buttons & 0x20) {
        if (gItemMenuDrawSbss_002021EC > 0) {
            switch (gItemMenuDrawSbss_002021E0) {
            case 0: gItemMenuDrawBss_004A32A0[0]++; break;
            case 1: gItemMenuDrawBss_004A32A0[1]++; break;
            case 2: gItemMenuDrawBss_004A32A0[2]++; break;
            case 3: gItemMenuDrawBss_004A32A0[3]++; break;
            case 4: gItemMenuDrawBss_004A32A0[4]++; break;
            case 5: gItemMenuDrawBss_004A32A0[5]++; break;
            case 6: gItemMenuDrawBss_004A32A0[6]++; break;
            case 7: gItemMenuDrawBss_004A32A0[7]++; break;
            }
            gItemMenuDrawSbss_002021EC--;
            Snd_PlaySe_3_00131600(0x6A, m->pad_e);
        }
    } else if (m->buttons & 0x80) {
        n = gItemMenuDrawSbss_002021EC;
        if (n < gItemMenuDrawSbss_002021F0) {
            switch (gItemMenuDrawSbss_002021E0) {
            case 0: if (gItemMenuDrawBss_004A32A0[0] > 0) { gItemMenuDrawBss_004A32A0[0]--; gItemMenuDrawSbss_002021EC = n + 1; Snd_PlaySe_3_00131600(0x6A, m->pad_e); } break;
            case 1: if (gItemMenuDrawBss_004A32A0[1] > 0) { gItemMenuDrawBss_004A32A0[1]--; gItemMenuDrawSbss_002021EC = n + 1; Snd_PlaySe_3_00131600(0x6A, m->pad_e); } break;
            case 2: if (gItemMenuDrawBss_004A32A0[2] > 0) { gItemMenuDrawBss_004A32A0[2]--; gItemMenuDrawSbss_002021EC = n + 1; Snd_PlaySe_3_00131600(0x6A, m->pad_e); } break;
            case 3: if (gItemMenuDrawBss_004A32A0[3] > 0) { gItemMenuDrawBss_004A32A0[3]--; gItemMenuDrawSbss_002021EC = n + 1; Snd_PlaySe_3_00131600(0x6A, m->pad_e); } break;
            case 4: if (gItemMenuDrawBss_004A32A0[4] > 0) { gItemMenuDrawBss_004A32A0[4]--; gItemMenuDrawSbss_002021EC = n + 1; Snd_PlaySe_3_00131600(0x6A, m->pad_e); } break;
            case 5: if (gItemMenuDrawBss_004A32A0[5] > 0) { gItemMenuDrawBss_004A32A0[5]--; gItemMenuDrawSbss_002021EC = n + 1; Snd_PlaySe_3_00131600(0x6A, m->pad_e); } break;
            case 6: if (gItemMenuDrawBss_004A32A0[6] > 0) { gItemMenuDrawBss_004A32A0[6]--; gItemMenuDrawSbss_002021EC = n + 1; Snd_PlaySe_3_00131600(0x6A, m->pad_e); } break;
            case 7: if (gItemMenuDrawBss_004A32A0[7] > 0) { gItemMenuDrawBss_004A32A0[7]--; gItemMenuDrawSbss_002021EC = n + 1; Snd_PlaySe_3_00131600(0x6A, m->pad_e); } break;
            }
        }
    } else if (m->buttons & 0x2000) {
        if (gItemMenuDrawSbss_002021EC == 0) {
            Player_OnEnemyKilled_1_001CB980(gItemMenuDrawBss_004A32A0);
            memset(gItemMenuDrawBss_004A32A0, 0, 0x10);
            Player_RecalcStats_1_001CEDC0(3);
            Player_RefreshEquipModel_0_001CEA50(1);
            gItemMenuDrawBss_004A3298[0] = 15.0f;
            gItemMenuDrawBss_004A329C[0].b0 = 0;
            gItemMenuDrawBss_004A3294[0] = 1;
            Inventory_ChangeCount_1_001CBED0(gItemMenuDrawSdata_00201D68[gItemMenuDrawBss_004A3290[0]], -1, -1);
            ItemMenu_BuildList_1_0019DCF0();
            Snd_PlaySe_3_00131600(0x67, m->pad_e);
        } else {
            Snd_PlaySe_3_00131600(0x68, m->pad_e);
        }
    } else if (m->buttons & 0x4000) {
        gItemMenuDrawSbss_002021E8 = 0;
        Snd_PlaySe_3_00131600(0x68, m->pad_e);
    }
    m->buttons = 0;
}

/* ItemMenu_UseItem_0_0019DA70 */
#define UiAnim_SetTarget_1_0017F470 UiAnim_SetTarget_1_0017F470__as_ItemMenu_UseItem_0_0019DA70

void ItemMenu_UseItem_0_0019DA70(Menu *m) {
    s32 sel = gItemMenuDrawBss_004A3290[0];
    s32 v;

    if (m->state != 0x16) {
        return;
    }
    if (m->buttons & 0x10) {
        sel--;
    } else if (m->buttons & 0x40) {
        sel++;
    } else if (m->buttons & 0x2000) {
        if (gItemMenuDrawSbss_002021F8 > 0) {
            v = gItemMenuDrawSdata_00201D68[sel];
            if (v == 2 || v == 0x50) {
                PlayerData_Get_2_001C9BA0();
                gItemMenuDrawBss_004A3298[0] = 15.0f;
                gItemMenuDrawSbss_002021E0 = 0;
                gItemMenuDrawBss_004A329C[0].b0 = 0;
                gItemMenuDrawBss_004A3294[0] = 2;
                gItemMenuDrawSbss_002021E8 = 1;
                memset(gItemMenuDrawBss_004A32A0, 0, 0x10);
                if (gItemMenuDrawSdata_00201D68[gItemMenuDrawBss_004A3290[0]] == 0x50) {
                    gItemMenuDrawSbss_002021EC = 0x14;
                    gItemMenuDrawSbss_002021F0 = 0x14;
                } else {
                    gItemMenuDrawSbss_002021EC = 5;
                    gItemMenuDrawSbss_002021F0 = 5;
                }
            } else {
                Player_UseItem_1_001CAEF0(v);
                ItemMenu_BuildList_1_0019DCF0();
                m->next = 0x12;
                m->buttons = 0;
                m->state = 0x1A;
                UiAnim_SetVisible_1_0017F7C0(1, 0, 0);
                SndEmit_SetEnabled_0_0012F6E0(1);
                SndCh_ResumePaused_1_0012C260();
            }
            Snd_PlaySe_3_00131600(0x67, m->pad_e);
        }
    } else if (m->buttons & 0x4000) {
        Snd_PlaySe_3_00131600(0x69, m->pad_e);
        m->next = 0x14;
        m->buttons = 0;
        m->state = 0x1A;
        UiAnim_SetVisible_1_0017F7C0(1, 0, 0);
        return;
    }
    if (sel < 0) {
        if (gItemMenuDrawSbss_002021F8 > 0) {
            sel = gItemMenuDrawSbss_002021F8 - 1;
        } else {
            sel = 0;
        }
    }
    if (sel >= gItemMenuDrawSbss_002021F8) {
        sel = 0;
    }
    if (UiAnim_SetTarget_1_0017F470(1, 0, gItemMenuDrawBss_004A3290[0]) != 0) {
        if (gItemMenuDrawBss_004A3290[0] != sel) {
            Snd_PlaySe_3_00131600(0x66, m->pad_e);
        }
        gItemMenuDrawBss_004A3290[0] = sel;
        gItemMenuDrawSbss_002021F4 = 0;
    }
}
#undef UiAnim_SetTarget_1_0017F470

/* ItemMenu_BuildList_1_0019DCF0 */
static inline s32 is5(s32 id) {
    E_ItemMenu_BuildList_1_0019DCF0 *e = &Item_GetTable_1_001AFC90()[id];
    if (e->xA == 0 && e->x29 == 5) return 1;
    return 0;
}

void ItemMenu_BuildList_1_0019DCF0(void) {
    s32 i;
    E_ItemMenu_BuildList_1_0019DCF0 *t;
    C_ItemMenu_Open_0_0019D290 *c;
    t = Item_GetTable_1_001AFC90();
    gItemMenuDrawSbss_002021F8 = 0;
    memset(gItemMenuDrawSdata_00201D68, -1, 0x1000);
    for (i = 0; i < 0x400; i++) {
        c = Inventory_GetEntry_1_001CC3F0(ItemSort_GetCount_0_00195BE0(i));
        if (c->x2 > 0 || (is5(ItemSort_GetCount_0_00195BE0(i)) && c->x3 > 0)) {
            if (t[ItemSort_GetCount_0_00195BE0(i)].xA == 0) {
                gItemMenuDrawSdata_00201D68[gItemMenuDrawSbss_002021F8] = ItemSort_GetCount_0_00195BE0(i);
                gItemMenuDrawSbss_002021F8++;
            }
        }
    }
}

/* ItemMenu_IsUsable_0_0019DE30 */
#define Item_GetTable_1_001AFC90 Item_GetTable_1_001AFC90__as_ItemMenu_IsUsable_0_0019DE30

s32 ItemMenu_IsUsable_0_0019DE30(s32 i)
{
    E_ItemMenu_IsUsable_0_0019DE30 *e = Item_GetTable_1_001AFC90(i);
    E_ItemMenu_IsUsable_0_0019DE30 *p = &e[i];
    if (p->h == 0 && p->b == 5)
        return 1;
    return 0;
}
#undef Item_GetTable_1_001AFC90

/* ItemMenuProc_Pos_0_0019DE90 */
void ItemMenuProc_Pos_0_0019DE90(s32 i, s8 *a1, s8 *a2) {
    s32 t;
    f32 f;
    UiAnim_Get_1_0017F840(1, &t);
    switch (gItemMenuDrawSbss_002021F4) {
    case 0:
        *(f32 *)(a1 + 0x14) = *(f32 *)(a2 + 8) - (f32)i;
        break;
    case 2:
        if (i >= gItemMenuDrawBss_004A3290[0] - 3 && i <= gItemMenuDrawBss_004A3290[0] + 3) {
            f = *(f32 *)(a2 + 8) - (f32)i;
            gItemMenuDrawSdata_00201D6C[i] = f;
            *(f32 *)(a1 + 0x14) = f;
        } else {
            gItemMenuDrawSdata_00201D6C[i] = -5.0f;
            *(f32 *)(a1 + 0x14) = -5.0f;
        }
        break;
    }
}
#undef DbItem_GetCount_1_001958A0
#undef DbTable_FindA_0_001957E0
#undef gItemMenuDrawBss_004A329C
#undef gItemMenuDrawBss_004A32A0
#undef ItemMenu_Update_0_0019D580
#undef ItemMenu_UseItem_0_0019DA70
#undef DbItem_Find_1_0019D510
#undef ItemMenuProc_Pos_0_0019DE90
#undef UiAnim_SetTarget_1_0017F470
#undef Item_GetTable_1_001AFC90

#ifdef NONMATCHING
#pragma explicit_zero_data on
extern u8 gEquipDrawBss_00495B60[];
extern u8 gEquipDrawBss_00496B60[];
/* data twins (src/game/data/item_menu_draw_bss.c): gItemMenuDrawBss_004A329C, gItemMenuDrawBss_004A32A0 */
u8 gItemMenuDrawBss_004A329C[0x4];
s8 gItemMenuDrawBss_004A32A0[0x4];
void Databook_Draw_0_001952B0(void);
void DbChar_Draw_0_00195E30(void);
void DbItem_Draw_0_00196E20(void);
void DbMap_Draw_0_00198160(void);
void Ending_DrawText_0_001ED850(void);
void Ending_Draw_0_001EDAD0(void);
void Ending_PlayMovie_2_00194EE0(void);
void Equip_Draw_0_00199190(void);
void GameOver_DrawFrame_0_0019E8B0(void);
void Loading_DrawFrame_0_0018E270(void);
void Shop_Draw_0_001A1460(void);
void Status_Draw_0_0019DF90(void);
void Storage_Draw_0_001A30E0(void);
/* data group (src/game/data/menu_draw_wrap_data.c): D_001F28D0__grp: gItemMenuDrawData_001F28D0@0x0 */
s32 D_001F28D0__grp[0x18] __attribute__((aligned(16))) = { (s32)Status_Draw_0_0019DF90, (s32)ItemMenu_Draw_0_0019C6D0, (s32)Equip_Draw_0_00199190, 0, (s32)Databook_Draw_0_001952B0, (s32)DbMap_Draw_0_00198160, (s32)DbChar_Draw_0_00195E30, (s32)DbItem_Draw_0_00196E20, 0, 0, 0, (s32)Storage_Draw_0_001A30E0, 0, 0, (s32)Shop_Draw_0_001A1460, 0, (s32)Ending_DrawText_0_001ED850, (s32)Ending_Draw_0_001EDAD0, 0, (s32)Loading_DrawFrame_0_0018E270, (s32)GameOver_DrawFrame_0_0019E8B0, (s32)Ending_PlayMovie_2_00194EE0, 0, 0 };
extern u8 gItemMenuDrawData_001F3080[];
/* data group (src/game/data/databook_item_reset_data.c): D_001F30C0__grp: gItemMenuDrawData_001F30C0@0x0 */
s32 D_001F30C0__grp[0x8] __attribute__((aligned(16))) = { 0, 5, 0, (s32)gItemMenuDrawData_001F3080, 7, -0x3fc00000, 0, 0 };
/* data group (src/game/data/databook_item_reset_data.c): D_001F3100__grp: gItemMenuDrawData_001F3100@0x0 */
f32 D_001F3100__grp[0x8] __attribute__((aligned(16))) = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };
/* data group (src/game/data/databook_item_reset_data.c): D_001F3120__grp: gItemMenuDrawData_001F3120@0x0 */
f32 D_001F3120__grp[0x4] __attribute__((aligned(16))) = { 0.0f, 0.0f, 640.0f, 480.0f };
/* data group (src/game/data/databook_item_reset_data.c): D_001F3130__grp: gItemMenuDrawData_001F3130@0x0 */
f32 D_001F3130__grp[0x4] __attribute__((aligned(16))) = { 0.0f, 0.0f, 640.0f, 480.0f };
/* data twins (src/game/data/databook_item_reset_data.c): gItemMenuDrawData_001F3080 */
u8 gItemMenuDrawData_001F3080[0x40] = { 0, 0, 0x40, 0xc0, 0xa6, 0xf, 0, 0, 0, 0, 0, 0xc0, 0xa5, 0xf, 0, 0, 0, 0, 0x80, 0xbf, 0xa4, 0xf, 0, 0, 0, 0, 0, 0, 0xa3, 0xf, 0, 0, 0, 0, 0x80, 0x3f, 0xa2, 0xf, 0, 0, 0, 0, 0, 0x40, 0xa1, 0xf, 0, 0, 0, 0, 0x40, 0x40, 0xa0, 0xf, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
/* data group (src/game/data/item_menu_draw_bss.c): D_004A1A4C__grp: gItemMenuDrawBss_004A1A4C@0x0 */
unsigned char D_004A1A4C__grp[0x4] __attribute__((aligned(4)));
/* data group (src/game/data/item_menu_draw_bss.c): D_004A32A4__grp: gItemMenuDrawBss_004A32A4@0x0 */
unsigned char D_004A32A4__grp[0x4] __attribute__((aligned(4)));
/* data group (src/game/data/item_menu_draw_bss.c): D_004A32A8__grp: gItemMenuDrawBss_004A32A8@0x0 */
unsigned char D_004A32A8__grp[0x4] __attribute__((aligned(8)));
/* data group (src/game/data/item_menu_draw_bss.c): D_004A32AC__grp: gItemMenuDrawBss_004A32AC@0x0 */
unsigned char D_004A32AC__grp[0x4] __attribute__((aligned(4)));
/* data group (src/game/data/item_menu_draw_bss.c): gItemMenuProcDrawInfoBss_004A30E0__grp: gItemMenuProcDrawInfoBss_004A30E0@0x0, gItemMenuProcDrawInfoBss_004A30F0@0x10, gItemMenuProcDrawInfoBss_004A3100@0x20, gItemMenuProcDrawInfoBss_004A3110@0x30, gItemMenuProcDrawInfoBss_004A3120@0x40, gItemMenuProcDrawInfoBss_004A3130@0x50, gItemMenuProcDrawInfoBss_004A3140@0x60, gItemMenuProcDrawInfoBss_004A3150@0x70 */
unsigned char gItemMenuProcDrawInfoBss_004A30E0__grp[0x170] __attribute__((aligned(16)));
/* data group (src/game/data/item_menu_draw_bss.c): gItemMenuProcDrawInfoBss_004A3250__grp: gItemMenuProcDrawInfoBss_004A3250@0x0, gItemMenuProcDrawInfoBss_004A3264@0x14, gItemMenuProcDrawInfoBss_004A327C@0x2c, gItemMenuProcDrawInfoBss_004A3280@0x30, gItemMenuProcDrawInfoBss_004A328C@0x3c */
unsigned char gItemMenuProcDrawInfoBss_004A3250__grp[0x40] __attribute__((aligned(16)));
#endif
