#include "m2c.h"
#include "game/data.h"
#include "game/ui.h"
#include "game/gfx.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "game/item.h"

InventoryEntry *Inventory_GetEntry(s16);

typedef struct {
    u8 pad[4];
    u8 x4;
} Ent4;

typedef struct {
    u8 pad[6];
    u8 x6;
    u8 pad7[0x89];
} E_Notify_DrawItemGold;

extern s32 shop_bss_004A3328[];
extern Rec1f shop_bss_004A332C[];
extern Qword pause_menu_open_data_001F3200[0x1];
extern Qword pause_menu_open_data_001F3210[0x1];

void Ui_DrawSpriteRotated(s32, f32, Qword *, Qword *, UiColor *, s32);
void Text_Draw(s8 *, s32, s32, f32, f32, f32);

static inline void Notify_DrawText(f32 x, f32 y, f32 z, void *s, s32 k, Rec4d *c) {
    Text_Draw(s, k, c->w, x, y, z);
}

void *Msg_GetText(int);
ItemDefinition *Item_GetTable(void);
void *Inventory_GetSlot(s16);

void Notify_DrawBackground(u8 *arg0) {
    UiColor col;
    Qword a;
    Qword b;

    a = pause_menu_open_data_001F3200[0];
    b = pause_menu_open_data_001F3210[0];
    col.x0 = 0x80808080;
    col.x0b[3] = notify_bss_004A3324[0];
    if (shop_bss_004A332C[0].v) {
        notify_bss_004A3324[0] = 0;
        shop_bss_004A3328[0] = 0x41200000;
        shop_bss_004A331C[0] = 0;
        arg0[0xA] = 2;
    }
    GsPkt_BeginAD();
    GsPkt_SetReg(0x42, 0x46);
    GsPkt_Flush();
    Ui_DrawSpriteRotated(0, 0.0f, &a, &b, &col, 0);
    Ui_BeginSprites();
    GsPkt_BeginAD();
    GsPkt_SetReg(0x42, 0x44);
    GsPkt_Flush();
}

void Notify_DrawItemGet(void) {
    UiColor c;
    s8 buf[0x100] = { 0 };
    s32 id;
    s16 v;
    ItemDefinition *e;
    u8 *q;
    s16 r;

    c.x0 = 0x80808080;
    c.x0b[3] = (s32)Msg_GetAlpha();
    Notify_DrawText(320.0f, 150.0f, 1.1f, ((void *)Msg_GetText(0x92)), 1, (Rec4d *)&c);
    Notify_DrawText(320.0f, 180.0f, 1.1f, (DbItem_Find(shop_bss_004A3310[0])), 1, (Rec4d *)&c);
    sprintf(buf, (void *)Msg_GetText(0x9E));
    Notify_DrawText(250.0f, 210.0f, 1.0f, buf, 0, (Rec4d *)&c);
    id = shop_bss_004A3310[0];
    v = 0;
    e = Item_GetTable();
    q = Inventory_GetEntry(id);
    if (id == -1) {
        r = -1;
    } else {
        switch (e[id].xA) {
        case 1:
            v = e[id].x3D;
            break;
        case 2:
            v = e[id].x3D;
            break;
        }
        if (q[0] <= 0) {
            r = (100 - q[0]) * (v / 5) * 2;
        } else {
            r = (100 - q[0]) * (v / 5);
        }
    }
    sprintf(buf, "%d", r);
    Notify_DrawText(340.0f, 210.0f, 1.0f, buf, 0, (Rec4d *)&c);
    strcpy(buf, ((void *)Msg_GetText(0x9D)));
    Notify_DrawText(320.0f, 240.0f, 1.0f, buf, 1, (Rec4d *)&c);
}

void Notify_DrawItemName(void) {
    s8 buf[0x100] = { 0 };
    union {
        u32 w;
        s8 b[4];
    } col;

    col.w = 0x80808080;
    col.b[3] = Msg_GetAlpha();
    Notify_DrawText(
            320.0f, 150.0f, 1.1f, (void *)((s32)(void *)Msg_GetText(0x91)), 1, (Rec4d *)&col);
    Notify_DrawText(320.0f, 180.0f, 1.1f, (void *)((s32)DbItem_Find(shop_bss_004A3310[0])), 1,
            (Rec4d *)&col);
    strcpy(buf, (void *)((s32)(void *)Msg_GetText(0x9D)));
    Notify_DrawText(320.0f, 220.0f, 1.0f, buf, 1, (Rec4d *)&col);
}

void Notify_DrawItemCount(void) {
    Byte256 buf = { 0 };
    Rec4d col;

    col.w = 0x80808080;
    col.b[3] = (s32)Msg_GetAlpha();
    Text_Draw(DbItem_Find((u16)((s16 *)shop_bss_004A3310)[0]), 1, col.w, 320.0f, 150.0f, 1.1f);
    sprintf((s8 *)&buf, (void *)Msg_GetText(0x9A));
    Text_Draw((s8 *)&buf, 0, col.w, 250.0f, 180.0f, 1.0f);
    sprintf((s8 *)&buf, "\201~ %d",
            ((Ent4 *)Inventory_GetSlot(((s16 *)shop_bss_004A3310)[0]))->x4); /* × %d */
    Text_Draw((s8 *)&buf, 0, col.w, 330.0f, 180.0f, 1.0f);
    sprintf((s8 *)&buf, (void *)Msg_GetText(0x98));
    Text_Draw((s8 *)&buf, 0, col.w, 250.0f, 210.0f, 1.0f);
    sprintf((s8 *)&buf, "\201~ %d",
            Inventory_GetEntry(((s16 *)shop_bss_004A3310)[0])->x2); /* × %d */
    Text_Draw((s8 *)&buf, 0, col.w, 330.0f, 210.0f, 1.0f);
    sprintf((s8 *)&buf, (void *)Msg_GetText(0x99));
    Text_Draw((s8 *)&buf, 0, col.w, 250.0f, 240.0f, 1.0f);
    sprintf((s8 *)&buf, "\201~ %d", D_004A3312[0]); /* × %d */
    Text_Draw((s8 *)&buf, 0, col.w, 330.0f, 240.0f, 1.0f);
    Ui_DrawGauge(200, 240, 400, 240, 0.0f, 0.0f, Msg_GetAlpha());
    strcpy(&buf, ((void *)Msg_GetText(0x9B)));
    Text_Draw((s8 *)&buf, 1, col.w, 320.0f, 270.0f, 1.0f);
}

void Notify_DrawItemCountB(void) {
    Byte256 buf = { 0 };
    Rec4d col;

    col.w = 0x80808080;
    col.b[3] = (s32)Msg_GetAlpha();
    Text_Draw(DbItem_Find((u16)((s16 *)shop_bss_004A3310)[0]), 1, col.w, 320.0f, 160.0f, 1.1f);
    sprintf((s8 *)&buf, (void *)Msg_GetText(0x98));
    Text_Draw((s8 *)&buf, 0, col.w, 250.0f, 190.0f, 1.0f);
    sprintf((s8 *)&buf, "\201~ %d",
            Inventory_GetEntry(((s16 *)shop_bss_004A3310)[0])->x2); /* × %d */
    Text_Draw((s8 *)&buf, 0, col.w, 330.0f, 190.0f, 1.0f);
    sprintf((s8 *)&buf, (void *)Msg_GetText(0x9A));
    Text_Draw((s8 *)&buf, 0, col.w, 250.0f, 220.0f, 1.0f);
    sprintf((s8 *)&buf, "\201~ %d", D_004A3312[0]); /* × %d */
    Text_Draw((s8 *)&buf, 0, col.w, 330.0f, 220.0f, 1.0f);
    Ui_DrawGauge(200, 220, 400, 220, 0.0f, 0.0f, Msg_GetAlpha());
    strcpy(&buf, ((void *)Msg_GetText(0x9B)));
    Text_Draw((s8 *)&buf, 1, col.w, 320.0f, 250.0f, 1.0f);
}

void Notify_DrawGold(void) {
    UiColor col;
    s8 buf[0x100];
    s32 id;
    u8 *base;
    s16 v;

    col.x0 = 0x80808080;
    col.x0b[3] = (s32)Msg_GetAlpha();
    Notify_DrawText(320.0f, 160.0f, 1.1f, (DbItem_Find(shop_bss_004A3310[0])), 1, (Rec4d *)&col);
    id = shop_bss_004A3310[0];
    base = (u8 *)Item_GetTable();
    if (((u8 *)Inventory_GetSlot((s16)id))[5] == 2) {
        v = 5;
    } else if ((s32)Inventory_GetEntry(id)->x0 <= 0) {
        v = 1;
    } else {
        v = (base + id * 0x90)[7];
    }
    sprintf(buf, "\202b %d", v); /* Ｃ %d */
    Notify_DrawText(320.0f, 190.0f, 1.0f, buf, 1, (Rec4d *)&col);
    strcpy(buf, (void *)((s32)(void *)Msg_GetText(0x9C)));
    Notify_DrawText(320.0f, 220.0f, 1.0f, buf, 1, (Rec4d *)&col);
}

void Notify_DrawItemGold(void) {
    UiColor c;
    s8 buf[0x100];
    s32 id;
    E_Notify_DrawItemGold *e;
    s16 v;

    c.x0 = 0x80808080;
    c.x0b[3] = (s32)Msg_GetAlpha();
    Notify_DrawText(330.0f, 140.0f, 1.1f, (DbItem_Find(shop_bss_004A3310[0])), 1, (Rec4d *)&c);
    sprintf(buf, (void *)Msg_GetText(0x96));
    Notify_DrawText(250.0f, 170.0f, 1.0f, buf, 0, (Rec4d *)&c);
    sprintf(buf, "\201~ %d",
            (s16)((Byte6 *)Inventory_GetSlot((s16)shop_bss_004A3310[0]))->x2); /* × %d */
    Notify_DrawText(330.0f, 170.0f, 1.0f, buf, 0, (Rec4d *)&c);
    sprintf(buf, (void *)Msg_GetText(0x98));
    Notify_DrawText(250.0f, 200.0f, 1.0f, buf, 0, (Rec4d *)&c);
    sprintf(buf, "\201~ %d", Inventory_GetEntry(shop_bss_004A3310[0])->x2); /* × %d */
    Notify_DrawText(330.0f, 200.0f, 1.0f, buf, 0, (Rec4d *)&c);
    sprintf(buf, (void *)Msg_GetText(0x97));
    Notify_DrawText(220.0f, 230.0f, 1.0f, buf, 0, (Rec4d *)&c);
    sprintf(buf, "\201~ %d", D_004A3312[0]); /* × %d */
    Notify_DrawText(300.0f, 230.0f, 1.0f, buf, 0, (Rec4d *)&c);
    id = shop_bss_004A3310[0];
    e = Item_GetTable();
    if (((Byte6 *)Inventory_GetSlot((s16)id))->x5 == 2) {
        v = 5;
    } else {
        v = e[id].x6;
    }
    sprintf(buf, "\202b %d", D_004A3312[0] * v); /* Ｃ %d */
    Notify_DrawText(355.0f, 230.0f, 1.0f, buf, 0, (Rec4d *)&c);
    Ui_DrawGauge(0xB4, 0xE6, 0x1B8, 0xE6, 0.0f, 0.0f, Msg_GetAlpha());
    strcpy(buf, ((void *)Msg_GetText(0x9B)));
    Notify_DrawText(320.0f, 260.0f, 1.0f, buf, 1, (Rec4d *)&c);
}

/* .data */
Qword pause_menu_open_data_001F3200[0x1] = { { .w = { 0, 0, 0x44200000, 0x43e00000 } } };
Qword pause_menu_open_data_001F3210[0x1] = { { .w = { 0, 0, 0x43000000, 0x43000000 } } };

/* .rodata */
