#include "game/player.h"
#include "game/sound.h"
#include "game/input_port.h"

s32 merchant_cursor[4];

static void Merchant_DrawStatus(MenuEvent *ev, f32 slide);
static void Merchant_HandleInput(MenuEvent *ev);
static void MerchantProc_Place(s32 idx, UiAnimDraw *draw, UiAnimList *list);

void Merchant_Draw(MenuEvent *ev) {
    UiColor col;

    Menu_ShowSwingLists(MENU_SWING_BOTTOM_RIGHT | MENU_SWING_LEFT);
    if (!(merchant_frame_slide <= -2.49f)) {
        Merchant_DrawStatus(ev, merchant_frame_slide);
    }

    if (ev->menu == MENU_MERCHANT) {
        merchant_frame_slide = Approachf(merchant_frame_slide, -0.02f, 3.5f);
        col.w = 0x80FFFFFF;
        if (merchant_cursor[0] >= 0) {
            Text_Draw(622.0f, 17.0f, Msg_GetText(merchant_cursor[0] + MSG_MERCHANT_HELP),
                    TEXT_ALIGN_RIGHT, col, 1.0f);
        }
    } else {
        merchant_frame_slide = Approachf(merchant_frame_slide, -2.99f, 3.5f);
    }
}

static void Merchant_DrawStatus(MenuEvent *ev, f32 slide) {
    u16 *stats;
    u16 *attack;
    ActorCtl *ctl;
    PlayerData *pd;

    PlayerData_Get();
    ctl = Player_GetCtl();
    pd = PlayerData_Get();
    if (Player_Exists()) {
        stats = ctl->stats;
        attack = ctl->attack;
    } else {
        return;
    }

    Menu_DrawStatRing(slide, stats, attack, 0, 0);
    Menu_DrawHpMpRing(slide, (s16 *)pd);
    Menu_SetHpMpDiff(0, 0);
    Menu_DrawWeightRing(slide, ctl);
    UiAnim_UpdateAll();
    Menu_DrawFrame(slide, 1, 4, merchant_cursor[0]);
}

void Merchant_Update(MenuEvent *ev) {
    UiAnimDraw draw;
    UiAnimList list;

    switch (ev->event) {
    case MENU_EV_ENTER:
        merchant_cursor[0] = 0;
        draw = merchant_anim_draw;
        list.keys = merchant_list_keys;
        list.count = 4;
        list.lookup = (void *(*)(s32))Merchant_GetLabel;
        list.pos = -3.0f;
        list.place = MerchantProc_Place;
        list.elem_of = 0;
        list.step = 0;
        UiAnim_Set(UI_ANIM_LIST, &draw, &list);
        UiAnim_SetVisible(UI_ANIM_LIST, 1, 1);
        UiAnim_SetTarget(UI_ANIM_LIST, 1, merchant_cursor[0]);
        break;
    case MENU_EV_IDLE:
        Merchant_HandleInput(ev);
        break;
    }
}

static void Merchant_HandleInput(MenuEvent *ev) {
    s32 buttons;
    s32 cursor;

    buttons = ev->buttons;
    cursor = merchant_cursor[0];
    if (buttons & PAD_UP) {
        cursor -= 1;
        if (cursor < 0) {
            cursor = 3;
        }
    } else if (buttons & PAD_DOWN) {
        cursor += 1;
        if (cursor > 3) {
            cursor = 0;
        }
    } else if (buttons & PAD_CIRCLE) {
        shop_screen.page = cursor + 1;
        ev->menu_arg = shop_screen.page;
        ev->menu = MENU_SHOP;
        MenuStack_Push(MENU_MERCHANT);
        UiAnim_SetVisible(UI_ANIM_LIST, 0, 0);
        ev->buttons = 0;
        ev->event = MENU_EV_LEAVE;
        Snd_PlaySe(SE_MENU_SWITCH, ev->se_volume);
    } else if (buttons & PAD_CROSS) {
        merchant_cursor[0] = 0;
        UiAnim_SetVisible(UI_ANIM_LIST, 0, 0);
        ev->menu = MENU_HUD;
        ev->buttons = 0;
        ev->event = MENU_EV_LEAVE;
        Shop_ClearNewMarksIfShown();
        Shop_ClearNewMarks();
        Snd_PlaySe(SE_MENU_CLOSE, ev->se_volume);
    }

    if (UiAnim_SetTarget(UI_ANIM_LIST, 0, merchant_cursor[0]) != 0) {
        if (merchant_cursor[0] != cursor) {
            Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
        }

        merchant_cursor[0] = cursor;
    }

    ev->buttons = 0;
}

static void MerchantProc_Place(s32 idx, UiAnimDraw *draw, UiAnimList *list) {
    UiAnim *anim;

    UiAnim_Get(UI_ANIM_LIST, &anim);
    draw->t = (f32)(list->pos - (f32)idx);
}

const u8 str_buy_item[16] = "BUY ITEM\000\000\000\000\000\000\000\000";
const u8 str_sell_item[16] = "SELL ITEM\000\000\000\000\000\000\000";
const u8 str_put_item[16] = "PUT ITEM\000\000\000\000\000\000\000\000";
const u8 str_draw_item[10] = "DRAW ITEM\000";
const u8 *merchant_menu_labels[8] = { str_buy_item, str_sell_item, str_put_item, str_draw_item };

const u8 *Merchant_GetLabel(s32 i) {
    if (i < 0 || i > 4) {
        return 0;
    }

    return merchant_menu_labels[i];
}

s32 merchant_list_keys[] = { 0, 1, 2, 3 };

UiAnimKey merchant_anim_keys[] = { { -3.0f, 4006 }, { -2.0f, 4005 }, { -1.0f, 4004 },
    { 0.0f, 4003 }, { 1.0f, 4002 }, { 2.0f, 4001 }, { 3.0f, 4000 }, { 0.0f, 0 } };

f32 merchant_frame_slide = -2.99f;
UiAnimDraw merchant_anim_draw = { 0, 5, 0, merchant_anim_keys, 7, -3.0f, 0, 0 };
