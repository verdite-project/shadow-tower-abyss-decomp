#include "game/gfx.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "game/item.h"
#include "game/player.h"

#ifdef __clang__
/* Retail uses the shop messages as format strings. */
#pragma clang diagnostic ignored "-Wformat-security"
#endif

static inline void ShopDialog_DrawText(
        f32 x, f32 y, f32 scale, const char *str, s32 align, UiColor *col) {
    Text_Draw(x, y, str, align, *col, scale);
}

void ShopDialog_DrawBackground(MenuEvent *ev) {
    UiColor col;
    Qword rect;
    Qword uv;

    rect = shop_dialog_bg_rect[0];
    uv = shop_dialog_bg_uv[0];
    col.w = 0x80808080;
    col.b[3] = shop_screen.alpha;
    if (shop_screen.flags.f.b2) {
        shop_screen.alpha = 0;
        shop_screen.delay = 10.0f;
        shop_deal.mode = SHOP_PAGE_NONE;
        ev->dialog = MENU_DIALOG_CLOSING;
    }

    GsPkt_BeginAD();
    GsPkt_SetReg(0x42, 0x46);
    GsPkt_Flush();
    Ui_DrawSpriteRotated(0, rect.f, uv.f, &col, 0.0f, 0);
    Ui_FlushSprites();
    GsPkt_BeginAD();
    GsPkt_SetReg(0x42, 0x44);
    GsPkt_Flush();
}

void ShopDialog_DrawRepair(MenuEvent *ev) {
    UiColor col;
    char buf[256] = { 0 };
    s32 id;
    s16 repair_cost;
    ItemDefinition *items;
    u8 *entry;
    s16 cost;

    col.w = 0x80808080;
    col.b[3] = (s32)MenuDialog_GetAlpha();
    ShopDialog_DrawText(320.0f, 150.0f, 1.1f, Msg_GetText(MSG_SHOP_REPAIR), 1, &col);
    ShopDialog_DrawText(320.0f, 180.0f, 1.1f, DbItem_GetName(shop_deal.item), 1, &col);
    sprintf(buf, Msg_GetText(MSG_SHOP_HP_COST));
    ShopDialog_DrawText(250.0f, 210.0f, 1.0f, buf, 0, &col);
    id = shop_deal.item;
    repair_cost = 0;
    items = Item_GetTable();
    entry = (u8 *)Inventory_GetEntry(id);
    if (id == -1) {
        cost = -1;
    } else {
        switch (items[id].category) {
        case ITEM_CATEGORY_ARMOUR:
            repair_cost = items[id].repair_cost;
            break;
        case ITEM_CATEGORY_WEAPON:
            repair_cost = items[id].repair_cost;
            break;
        }

        if (entry[0] <= 0) {
            cost = (100 - entry[0]) * (repair_cost / 5) * 2;
        } else {
            cost = (100 - entry[0]) * (repair_cost / 5);
        }
    }

    sprintf(buf, "%d", cost);
    ShopDialog_DrawText(340.0f, 210.0f, 1.0f, buf, 0, &col);
    strcpy(buf, Msg_GetText(MSG_SHOP_CONFIRM_PAY));
    ShopDialog_DrawText(320.0f, 240.0f, 1.0f, buf, 1, &col);
}

void ShopDialog_DrawHeal(MenuEvent *ev) {
    char buf[256] = { 0 };
    UiColor col;

    col.w = 0x80808080;
    col.b[3] = (s32)MenuDialog_GetAlpha();
    ShopDialog_DrawText(320.0f, 150.0f, 1.1f, Msg_GetText(MSG_SHOP_HEAL), 1, &col);
    ShopDialog_DrawText(320.0f, 180.0f, 1.1f, DbItem_GetName(shop_deal.item), 1, &col);
    strcpy(buf, Msg_GetText(MSG_SHOP_CONFIRM_PAY));
    ShopDialog_DrawText(320.0f, 220.0f, 1.0f, buf, 1, &col);
}

void ShopDialog_DrawWithdraw(MenuEvent *ev) {
    char buf[256] = { 0 };
    UiColor col;

    col.w = 0x80808080;
    col.b[3] = (s32)MenuDialog_GetAlpha();
    Text_Draw(320.0f, 150.0f, DbItem_GetName(shop_deal.item), TEXT_ALIGN_CENTER, col, 1.1f);
    sprintf(buf, Msg_GetText(MSG_SHOP_DEPOSIT_COUNT));
    Text_Draw(250.0f, 180.0f, buf, TEXT_ALIGN_LEFT, col, 1.0f);
    sprintf(buf, "\201~ %d", Inventory_GetSlot((s16)shop_deal.item)->deposit); /* × %d */
    Text_Draw(330.0f, 180.0f, buf, TEXT_ALIGN_LEFT, col, 1.0f);
    sprintf(buf, Msg_GetText(MSG_SHOP_HELD_COUNT));
    Text_Draw(250.0f, 210.0f, buf, TEXT_ALIGN_LEFT, col, 1.0f);
    sprintf(buf, "\201~ %d", Inventory_GetEntry((s16)shop_deal.item)->count); /* × %d */
    Text_Draw(330.0f, 210.0f, buf, TEXT_ALIGN_LEFT, col, 1.0f);
    sprintf(buf, Msg_GetText(MSG_SHOP_WITHDRAW_COUNT));
    Text_Draw(250.0f, 240.0f, buf, TEXT_ALIGN_LEFT, col, 1.0f);
    sprintf(buf, "\201~ %d", shop_deal.count); /* × %d */
    Text_Draw(330.0f, 240.0f, buf, TEXT_ALIGN_LEFT, col, 1.0f);
    Ui_DrawSideArrows(200, 240, 400, 240, 0.0f, 0.0f, MenuDialog_GetAlpha());
    strcpy(buf, Msg_GetText(MSG_SHOP_CONFIRM));
    Text_Draw(320.0f, 270.0f, buf, TEXT_ALIGN_CENTER, col, 1.0f);
}

void ShopDialog_DrawDeposit(MenuEvent *ev) {
    char buf[256] = { 0 };
    UiColor col;

    col.w = 0x80808080;
    col.b[3] = (s32)MenuDialog_GetAlpha();
    Text_Draw(320.0f, 160.0f, DbItem_GetName(shop_deal.item), TEXT_ALIGN_CENTER, col, 1.1f);
    sprintf(buf, Msg_GetText(MSG_SHOP_HELD_COUNT));
    Text_Draw(250.0f, 190.0f, buf, TEXT_ALIGN_LEFT, col, 1.0f);
    sprintf(buf, "\201~ %d", Inventory_GetEntry((s16)shop_deal.item)->count); /* × %d */
    Text_Draw(330.0f, 190.0f, buf, TEXT_ALIGN_LEFT, col, 1.0f);
    sprintf(buf, Msg_GetText(MSG_SHOP_DEPOSIT_COUNT));
    Text_Draw(250.0f, 220.0f, buf, TEXT_ALIGN_LEFT, col, 1.0f);
    sprintf(buf, "\201~ %d", shop_deal.count); /* × %d */
    Text_Draw(330.0f, 220.0f, buf, TEXT_ALIGN_LEFT, col, 1.0f);
    Ui_DrawSideArrows(200, 220, 400, 220, 0.0f, 0.0f, MenuDialog_GetAlpha());
    strcpy(buf, Msg_GetText(MSG_SHOP_CONFIRM));
    Text_Draw(320.0f, 250.0f, buf, TEXT_ALIGN_CENTER, col, 1.0f);
}

void ShopDialog_DrawSell(MenuEvent *ev) {
    UiColor col;
    char buf[256];
    s32 id;
    ItemDefinition *items;
    s16 price;

    col.w = 0x80808080;
    col.b[3] = (s32)MenuDialog_GetAlpha();
    ShopDialog_DrawText(320.0f, 160.0f, 1.1f, DbItem_GetName(shop_deal.item), 1, &col);
    id = shop_deal.item;
    items = Item_GetTable();
    if (Inventory_GetSlot((s16)id)->state == STOCK_STATE_2) {
        price = 5;
    } else if ((s32)Inventory_GetEntry(id)->durability <= 0) {
        price = 1;
    } else {
        price = items[id].sell_price;
    }

    sprintf(buf, "\202b %d", price); /* Ｃ %d */
    ShopDialog_DrawText(320.0f, 190.0f, 1.0f, buf, 1, &col);
    strcpy(buf, Msg_GetText(MSG_SHOP_CONFIRM_SELL));
    ShopDialog_DrawText(320.0f, 220.0f, 1.0f, buf, 1, &col);
}

void ShopDialog_DrawBuy(MenuEvent *ev) {
    UiColor col;
    char buf[256];
    s32 id;
    ItemDefinition *items;
    s16 price;

    col.w = 0x80808080;
    col.b[3] = (s32)MenuDialog_GetAlpha();
    ShopDialog_DrawText(330.0f, 140.0f, 1.1f, DbItem_GetName(shop_deal.item), 1, &col);
    sprintf(buf, Msg_GetText(MSG_SHOP_STOCK));
    ShopDialog_DrawText(250.0f, 170.0f, 1.0f, buf, 0, &col);
    sprintf(buf, "\201~ %d", (s16)Inventory_GetSlot((s16)shop_deal.item)->stock); /* × %d */
    ShopDialog_DrawText(330.0f, 170.0f, 1.0f, buf, 0, &col);
    sprintf(buf, Msg_GetText(MSG_SHOP_HELD_COUNT));
    ShopDialog_DrawText(250.0f, 200.0f, 1.0f, buf, 0, &col);
    sprintf(buf, "\201~ %d", Inventory_GetEntry(shop_deal.item)->count); /* × %d */
    ShopDialog_DrawText(330.0f, 200.0f, 1.0f, buf, 0, &col);
    sprintf(buf, Msg_GetText(MSG_SHOP_BUY_COUNT));
    ShopDialog_DrawText(220.0f, 230.0f, 1.0f, buf, 0, &col);
    sprintf(buf, "\201~ %d", shop_deal.count); /* × %d */
    ShopDialog_DrawText(300.0f, 230.0f, 1.0f, buf, 0, &col);
    id = shop_deal.item;
    items = Item_GetTable();
    if (Inventory_GetSlot((s16)id)->state == STOCK_STATE_2) {
        price = 5;
    } else {
        price = items[id].price;
    }

    sprintf(buf, "\202b %d", shop_deal.count * price); /* Ｃ %d */
    ShopDialog_DrawText(355.0f, 230.0f, 1.0f, buf, 0, &col);
    Ui_DrawSideArrows(0xB4, 0xE6, 0x1B8, 0xE6, 0.0f, 0.0f, MenuDialog_GetAlpha());
    strcpy(buf, Msg_GetText(MSG_SHOP_CONFIRM));
    ShopDialog_DrawText(320.0f, 260.0f, 1.0f, buf, 1, &col);
}

Qword shop_dialog_bg_rect[] = { { .w = { 0, 0, 0x44200000, 0x43e00000 } } };
Qword shop_dialog_bg_uv[] = { { .w = { 0, 0, 0x43000000, 0x43000000 } } };
