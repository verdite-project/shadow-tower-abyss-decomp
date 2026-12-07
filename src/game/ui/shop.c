#include "game/item.h"
#include "game/player.h"
#include "game/sound.h"
#include "game/input_port.h"

ShopDeal shop_deal;

static void Shop_CloseDealOnOk(MenuEvent *ev);
static void Shop_ReopenDealOnOk(MenuEvent *ev);

void Shop_ConfirmRepair(MenuEvent *ev) {
    s32 item;
    s16 repair_cost;
    ItemDefinition *items;
    u8 *entry;
    s16 hp_cost;

    if (shop_screen.flags.f.b4) {
        shop_dialog.msg = 0;
        shop_dialog.prompt = MENU_PROMPT_OK_CANCEL;
        shop_dialog.on_draw = ShopDialog_DrawRepair;
        shop_dialog.scale = 1.0f;
        shop_dialog.on_ready = 0;
        MenuDialog_Open(&shop_dialog);
        ev->dialog = MENU_DIALOG_OPEN;
        shop_screen.flags.f.b4 = 0;
        shop_screen.delay = 10.0f;
    } else if (ev->buttons & PAD_CIRCLE) {
        item = shop_deal.item;
        repair_cost = 0;
        items = Item_GetTable();
        entry = (u8 *)Inventory_GetEntry(item);
        if (item == -1) {
            hp_cost = -1;
        } else {
            switch (items[item].category) {
            case ITEM_CATEGORY_ARMOUR:
                repair_cost = items[item].repair_cost;
                break;
            case ITEM_CATEGORY_WEAPON:
                repair_cost = items[item].repair_cost;
                break;
            }

            if (entry[0] <= 0) {
                hp_cost = (100 - entry[0]) * (repair_cost / 5) * 2;
            } else {
                hp_cost = (100 - entry[0]) * (repair_cost / 5);
            }
        }

        if (PlayerData_Get()->summary.hp > hp_cost) {
            shop_deal.pending = shop_deal.mode;
            shop_screen.flags.f.b2 = 1;
            Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
        } else {
            MenuDialog_Init(
                    &shop_dialog, MSG_SHOP_NO_HP, MENU_PROMPT_OK, Shop_CloseDealOnOk, 0, 1.0f);
            MenuDialog_Open(&shop_dialog);
            ev->dialog = MENU_DIALOG_OPEN;
            ev->modal = 1;
            Snd_PlaySe(SE_MENU_ERROR, ev->se_volume);
        }
    } else if (ev->buttons & PAD_CROSS) {
        shop_screen.flags.f.b2 = 1;
        Snd_PlaySe(SE_MENU_DECIDE, ev->se_volume);
    }
}

void Shop_ConfirmHeal(MenuEvent *ev) {
    if (shop_screen.flags.f.b4) {
        shop_dialog.msg = 0;
        shop_dialog.prompt = MENU_PROMPT_OK_CANCEL;
        shop_dialog.on_draw = ShopDialog_DrawHeal;
        shop_dialog.scale = 1.0f;
        shop_dialog.on_ready = 0;
        MenuDialog_Open(&shop_dialog);
        ev->dialog = MENU_DIALOG_OPEN;
        shop_screen.flags.f.b4 = 0;
        shop_screen.delay = 10.0f;

        return;
    }

    if (ev->buttons & PAD_CIRCLE) {
        if (PlayerData_Get()->summary.hp == PlayerData_Get()->summary.hp_max &&
                PlayerData_Get()->summary.mp == PlayerData_Get()->summary.mp_max) {
            Snd_PlaySe(SE_MENU_ERROR, ev->se_volume);

            return;
        }

        shop_deal.pending = shop_deal.mode;
        shop_screen.flags.f.b2 = 1;
        Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);

        return;
    }

    if (ev->buttons & PAD_CROSS) {
        shop_screen.flags.f.b2 = 1;
        Snd_PlaySe(SE_MENU_DECIDE, ev->se_volume);
    }
}

void Shop_WithdrawQuantity(MenuEvent *ev) {
    s16 count;
    s32 wanted;
    u8 held;

    if (shop_screen.flags.f.b4) {
        shop_dialog.msg = 0;
        shop_dialog.prompt = MENU_PROMPT_OK_CANCEL;
        shop_dialog.on_draw = ShopDialog_DrawWithdraw;
        shop_dialog.scale = 1.0f;
        shop_dialog.on_ready = 0;
        MenuDialog_Open(&shop_dialog);
        ev->dialog = MENU_DIALOG_OPEN;
        shop_screen.flags.f.b4 = 0;
        shop_screen.delay = 10.0f;

        return;
    }

    if (ev->buttons & PAD_LEFT) {
        shop_deal.count--;
        if (shop_deal.count <= 0) {
            shop_deal.count = 1;

            return;
        }

        Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);

        return;
    }

    if (ev->buttons & PAD_RIGHT) {
        shop_deal.count++;
        wanted = shop_deal.count;
        if (Inventory_GetSlot(shop_deal.item)->deposit < wanted) {
            shop_deal.count = Inventory_GetSlot(shop_deal.item)->deposit;

            return;
        }

        Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);

        return;
    }

    if (ev->buttons & PAD_CIRCLE) {
        count = shop_deal.count;
        held = Inventory_GetEntry(shop_deal.item)->count;
        if ((s16)count + held > 99) {
            MenuDialog_Init(&shop_dialog, MSG_SHOP_CANT_WITHDRAW, MENU_PROMPT_OK,
                    Shop_ReopenDealOnOk, 0, 1.0f);
            MenuDialog_Open(&shop_dialog);
            ev->dialog = MENU_DIALOG_OPEN;
            ev->modal = 1;
            Snd_PlaySe(SE_MENU_ERROR, ev->se_volume);

            return;
        }

        if (count) {
            shop_deal.pending = shop_deal.mode;
            shop_screen.flags.f.b2 = 1;
            Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);

            return;
        }

        Snd_PlaySe(SE_MENU_DECIDE, ev->se_volume);

        return;
    }

    if (ev->buttons & PAD_CROSS) {
        shop_screen.flags.f.b2 = 1;
        Snd_PlaySe(SE_MENU_DECIDE, ev->se_volume);
    }
}

void Shop_DepositQuantity(MenuEvent *ev) {
    s16 count;
    s32 wanted;
    u8 deposited;

    if (shop_screen.flags.f.b4) {
        shop_dialog.msg = 0;
        shop_dialog.prompt = MENU_PROMPT_OK_CANCEL;
        shop_dialog.on_draw = ShopDialog_DrawDeposit;
        shop_dialog.scale = 1.0f;
        shop_dialog.on_ready = 0;
        MenuDialog_Open(&shop_dialog);
        ev->dialog = MENU_DIALOG_OPEN;
        shop_screen.flags.f.b4 = 0;
        shop_screen.delay = 10.0f;

        return;
    }

    if (ev->buttons & PAD_LEFT) {
        shop_deal.count--;
        if (shop_deal.count <= 0) {
            shop_deal.count = 1;

            return;
        }

        Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);

        return;
    }

    if (ev->buttons & PAD_RIGHT) {
        shop_deal.count++;
        wanted = shop_deal.count;
        if (Inventory_GetEntry(shop_deal.item)->count < wanted) {
            shop_deal.count = Inventory_GetEntry(shop_deal.item)->count;

            return;
        }

        Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);

        return;
    }

    if (ev->buttons & PAD_CIRCLE) {
        count = shop_deal.count;
        deposited = Inventory_GetSlot(shop_deal.item)->deposit;
        if ((s16)count + deposited > 99) {
            MenuDialog_Init(&shop_dialog, MSG_SHOP_CANT_DEPOSIT, MENU_PROMPT_OK,
                    Shop_ReopenDealOnOk, 0, 1.0f);
            MenuDialog_Open(&shop_dialog);
            ev->dialog = MENU_DIALOG_OPEN;
            ev->modal = 1;
            Snd_PlaySe(SE_MENU_ERROR, ev->se_volume);

            return;
        }

        if (count) {
            shop_deal.pending = shop_deal.mode;
            shop_screen.flags.f.b2 = 1;
            Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);

            return;
        }

        Snd_PlaySe(SE_MENU_DECIDE, ev->se_volume);

        return;
    }

    if (ev->buttons & PAD_CROSS) {
        shop_screen.flags.f.b2 = 1;
        Snd_PlaySe(SE_MENU_DECIDE, ev->se_volume);
    }
}

void Shop_ConfirmSell(MenuEvent *ev) {
    s32 item;
    ItemDefinition *items;
    s16 price;
    s16 cunes;

    if (shop_screen.flags.f.b4) {
        shop_dialog.msg = 0;
        shop_dialog.prompt = MENU_PROMPT_OK_CANCEL;
        shop_dialog.on_draw = ShopDialog_DrawSell;
        shop_dialog.scale = 1.0f;
        shop_dialog.on_ready = 0;
        MenuDialog_Open(&shop_dialog);
        ev->dialog = MENU_DIALOG_OPEN;
        shop_screen.flags.f.b4 = 0;
        shop_screen.delay = 10.0f;

        return;
    }

    if (ev->buttons & PAD_CIRCLE) {
        item = shop_deal.item;
        items = Item_GetTable();
        if (Inventory_GetSlot(item)->state == STOCK_STATE_2) {
            price = 5;
        } else if (Inventory_GetEntry(item)->durability <= 0) {
            price = 1;
        } else {
            price = items[item].sell_price;
        }

        cunes = PlayerData_GetCunes();
        if (cunes + shop_deal.count * price > 99) {
            MenuDialog_Init(&shop_dialog, MSG_SHOP_TOO_MANY_CUNES, MENU_PROMPT_OK,
                    Shop_ReopenDealOnOk, 0, 1.0f);
            MenuDialog_Open(&shop_dialog);
            ev->dialog = MENU_DIALOG_OPEN;
            ev->modal = 1;
            Snd_PlaySe(SE_MENU_ERROR, ev->se_volume);

            return;
        }

        shop_deal.pending = shop_deal.mode;
        shop_screen.flags.f.b2 = 1;
        Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);

        return;
    }

    if (ev->buttons & PAD_CROSS) {
        shop_screen.flags.f.b2 = 1;
        Snd_PlaySe(SE_MENU_DECIDE, ev->se_volume);
    }
}

void Shop_BuyQuantity(MenuEvent *ev) {
    s32 wanted;
    s32 item;
    ItemDefinition *items;
    s16 price;
    s16 cunes;

    if (shop_screen.flags.f.b4) {
        shop_dialog.msg = 0;
        shop_dialog.prompt = MENU_PROMPT_OK_CANCEL;
        shop_dialog.on_draw = ShopDialog_DrawBuy;
        shop_dialog.scale = 1.0f;
        shop_dialog.on_ready = 0;
        MenuDialog_Open(&shop_dialog);
        ev->dialog = MENU_DIALOG_OPEN;
        shop_screen.flags.f.b4 = 0;
        shop_screen.delay = 10.0f;

        return;
    }

    if (ev->buttons & PAD_LEFT) {
        shop_deal.count--;
        if (shop_deal.count <= 0) {
            shop_deal.count = 1;

            return;
        }

        Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);

        return;
    }

    if (ev->buttons & PAD_RIGHT) {
        shop_deal.count++;
        wanted = shop_deal.count;
        if (Inventory_GetSlot(shop_deal.item)->stock < wanted) {
            shop_deal.count = Inventory_GetSlot(shop_deal.item)->stock;
        } else {
            Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
        }

        if (shop_deal.count > 99) {
            shop_deal.count = 99;
        }
    } else if (ev->buttons & PAD_CIRCLE) {
        if (shop_deal.count + Inventory_GetEntry(shop_deal.item)->count > 99) {
            MenuDialog_Init(
                    &shop_dialog, MSG_SHOP_CANT_BUY, MENU_PROMPT_OK, Shop_ReopenDealOnOk, 0, 1.0f);
            MenuDialog_Open(&shop_dialog);
            ev->dialog = MENU_DIALOG_OPEN;
            ev->modal = 1;
            Snd_PlaySe(SE_MENU_ERROR, ev->se_volume);

            return;
        }

        item = (u16)shop_deal.item;
        items = Item_GetTable();
        if (Inventory_GetSlot(item)->state == STOCK_STATE_2) {
            price = 5;
        } else {
            price = items[item].price;
        }

        cunes = PlayerData_GetCunes();
        if (!(cunes < shop_deal.count * price)) {
            shop_deal.pending = shop_deal.mode;
            shop_screen.flags.f.b2 = 1;
            Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);

            return;
        }

        MenuDialog_Init(
                &shop_dialog, MSG_SHOP_NO_CUNES, MENU_PROMPT_OK, Shop_ReopenDealOnOk, 0, 1.0f);
        MenuDialog_Open(&shop_dialog);
        ev->dialog = MENU_DIALOG_OPEN;
        ev->modal = 1;
        Snd_PlaySe(SE_MENU_ERROR, ev->se_volume);
    } else if (ev->buttons & PAD_CROSS) {
        shop_screen.flags.f.b2 = 1;
        Snd_PlaySe(SE_MENU_DECIDE, ev->se_volume);
    }
}

static void Shop_CloseDealOnOk(MenuEvent *ev) {
    if (ev->buttons & PAD_CIRCLE) {
        Snd_PlaySe(SE_MENU_DECIDE, ev->se_volume);
        ev->dialog = MENU_DIALOG_CLOSING;
        shop_screen.flags.f.b2 = 1;
    }

    ev->buttons = 0;
}

static void Shop_ReopenDealOnOk(MenuEvent *ev) {
    if (ev->buttons & PAD_CIRCLE) {
        Snd_PlaySe(SE_MENU_DECIDE, ev->se_volume);
        ev->dialog = MENU_DIALOG_CLOSING;
        shop_screen.flags.f.b4 = 1;
    }

    ev->buttons = 0;
}

MenuDialog shop_dialog;
