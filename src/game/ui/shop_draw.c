#include "game/item.h"
#include "game/player.h"
#include "sdk/string.h"
#include "game/sound.h"
#include "game/input_port.h"
#include "game/item_id.h"

UiAnimKey shop_list_keys[] = { { -3.0f, 4006 }, { -2.0f, 4005 }, { -1.0f, 4004 }, { 0.0f, 4003 },
    { 1.0f, 4002 }, { 2.0f, 4001 }, { 3.0f, 4000 }, { 0.0f, 0 } };

UiAnimDraw shop_list_draw = { 0, 5, 0, shop_list_keys, 7, -3.0f, 0, 0 };

static void Shop_DrawStatus(MenuEvent *ev, f32 angle);
static void Shop_UpdateList(MenuEvent *ev);
static void Shop_BuildList(s32 category, s32 source);
static void Shop_LoadIcons(u32 page);
static void ShopProc_Place(s32 row, UiAnimDraw *draw, UiAnimList *list);

ShopList shop_list;
s32 shop_new_marks[ITEM_MAX];
ShopScreen shop_screen;
s32 shop_category;
s32 shop_count_before;
s32 shop_place_mode;
f32 shop_label_delay;
f32 shop_label_slide;
s32 shop_item_count;
s32 shop_tab;

void Shop_Draw(MenuEvent *ev) {
    Menu_ShowSwingLists(MENU_SWING_ALL);
    if (ev->menu == MENU_SHOP) {
        shop_status_angle = Approachf(shop_status_angle, -0.02f, 3.5f);
    } else {
        shop_status_angle = Approachf(shop_status_angle, -2.99f, 3.5f);
    }

    if (!shop_list.flags.f.b2) {
        UiAnim_UpdateAll();
    }

    if (!(shop_status_angle <= -2.99f)) {
        Shop_DrawStatus(ev, shop_status_angle);
    }

    Ui_FlushSprites();
    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
    if (shop_deal.mode) {
        ShopDialog_DrawBackground(ev);
    }
}

static inline s32 Shop_PageSourceInline(s32 page) {
    s32 source;

    switch (page) {
    case SHOP_PAGE_NONE:
        source = 0;
        break;
    case SHOP_PAGE_BUY:
        source = 0;
        break;
    case SHOP_PAGE_SELL:
        source = 2;
        break;
    case SHOP_PAGE_PUT:
        source = 2;
        break;
    case SHOP_PAGE_DRAW:
        source = 1;
        break;
    case SHOP_PAGE_HEALING:
        source = 2;
        break;
    case SHOP_PAGE_REPAIR:
        source = 2;
        break;
    default:
        source = -1;
        break;
    }

    return source;
}

static inline s32 Shop_LabelSlotInline(s32 category) {
    if (category == 1) {
        return 1;
    }

    if (category == 9) {
        return 100;
    }

    return category;
}

static void Shop_DrawStatus(MenuEvent *ev, f32 angle) {
    s32 weight;
    s32 hp_max;
    s32 mp_max;
    s32 new_hp_max;
    s32 new_mp_max;
    StatSet stats;
    StatSet damage;
    StatSet stats_diff;
    StatSet damage_diff;
    StatSet item_bonus;
    StatSet item_damage;
    s32 page;
    PlayerData *player;
    PlayerData *player_b;
    ActorCtl *ctl;
    s32 item;
    s32 i;
    s32 unused;
    f32 speed;
    f32 away;

    page = shop_screen.page;
    player = PlayerData_Get();
    player_b = PlayerData_Get();
    ctl = Player_GetCtl();
    item = shop_items[shop_list.cursor];
    if (shop_item_count <= 0) {
        item = -1;
    }

    if (ev->menu == MENU_SHOP) {
        if (shop_list.flags.f.b2) {
            speed = 3.5f;
            shop_info_angle = Approachf(shop_info_angle, -0.02f, speed);
            away = -2.99f;
            shop_stats_angle = Approachf(shop_stats_angle, away, 3.5f);
        } else {
            speed = 3.5f;
            away = -2.99f;
            shop_info_angle = Approachf(shop_info_angle, away, speed);
            shop_stats_angle = Approachf(shop_stats_angle, -0.02f, 3.5f);
        }
    } else {
        speed = 3.5f;
        away = -2.99f;
        shop_info_angle = Approachf(shop_info_angle, away, speed);
        shop_stats_angle = Approachf(shop_stats_angle, -2.99f, 3.5f);
    }

    ShopMenu_DrawItemInfoRing(item, page, shop_info_angle);
    Menu_DrawItemDesc(shop_list.flags.f.b2, item);
    ShopMenu_DrawCategoryRing(shop_category, page, -shop_stats_angle / 2.0f);
    Menu_DrawItemImageRing((s8 *)player->equip, -shop_stats_angle / 2.0f);
    ShopMenu_DrawItemStatsRing(item, shop_stats_angle);
    if (shop_list.flags.f.b3) {
        Equip_CalcStatBars(item_bonus.v, item_damage.v, stats_diff.v, damage_diff.v, item);
        Menu_DrawStatRing(angle, (u16 *)&item_bonus, (u16 *)&item_damage, (u16 *)&stats_diff,
                (u16 *)&damage_diff);
        Menu_SetHpMpDiff(0, 0);
    } else {
        if (Player_Exists()) {
            Player_CalcStats(stats.v, damage.v, &weight, &hp_max, &mp_max, -1, -1, 0);
        }

        if (shop_item_count <= 0) {
            Player_CalcStats(
                    stats_diff.v, damage_diff.v, &weight, &new_hp_max, &new_mp_max, -1, -1, 0);
        } else {
            Player_CalcStats(stats_diff.v, damage_diff.v, &weight, &new_hp_max, &new_mp_max,
                    shop_category, item, Shop_PageSourceInline(page) != 2);
        }

        for (i = 0; i < 8; i++) {
            stats_diff.v[7 - i] -= stats.v[7 - i];
            damage_diff.v[7 - i] -= damage.v[7 - i];
        }

        if (item == (s16)Equip_GetSlotItem(shop_category)) {
            Menu_SetHpMpDiff(0, 0);
            Menu_DrawStatRing(angle, (u16 *)&stats, (u16 *)&damage, NULL, NULL);
        } else {
            Menu_SetHpMpDiff(new_hp_max - hp_max, new_mp_max - mp_max);
            Menu_DrawStatRing(
                    angle, (u16 *)&stats, (u16 *)&damage, (u16 *)&stats_diff, (u16 *)&damage_diff);
        }
    }

    Menu_DrawHpMpRing(angle, (s16 *)player_b);
    Menu_DrawWeightRing(angle, ctl);
    if (shop_list.state == 1) {
        shop_label_delay = 10.0f;
    }

    if (shop_label_delay > 0.0f) {
        shop_label_delay -= 1.0f;
        shop_label_slide = Approachf(shop_label_slide, away, speed);
    } else {
        shop_label_slide = Approachf(shop_label_slide, -0.02f, speed);
    }

    Menu_DrawFrame(angle + shop_label_slide, 1, shop_item_count, shop_list.cursor);
    Menu_DrawSlotLabel(angle + shop_label_slide, Shop_LabelSlotInline(shop_category));
}

void Shop_Update(MenuEvent *ev) {
    s32 item;
    s32 page;

    page = shop_screen.page;
    item = shop_items[shop_list.cursor];
    if (shop_item_count <= 0) {
        item = -1;
    }

    shop_list.state = 0;
    Shop_LoadIcons(page);
    Ui_LoadItemImage(item);
    if (shop_screen.delay > 0.0f) {
        shop_screen.delay -= 1.0f;

        return;
    }

    switch (shop_deal.mode) {
    case SHOP_PAGE_NONE:
        Shop_UpdateList(ev);
        break;
    case SHOP_PAGE_BUY:
        Shop_BuyQuantity(ev);
        break;
    case SHOP_PAGE_SELL:
        Shop_ConfirmSell(ev);
        break;
    case SHOP_PAGE_PUT:
        Shop_DepositQuantity(ev);
        break;
    case SHOP_PAGE_DRAW:
        Shop_WithdrawQuantity(ev);
        break;
    case SHOP_PAGE_HEALING:
        Shop_ConfirmHeal(ev);
        break;
    case SHOP_PAGE_REPAIR:
        Shop_ConfirmRepair(ev);
        break;
    }
}

static inline s32 Shop_NextCategoryInline(s32 page) {
    s32 category;

    switch (page) {
    case SHOP_PAGE_BUY:
        category = ItemSort_GetEntry(1, &shop_tab);
        break;
    case SHOP_PAGE_SELL:
        category = ItemSort_GetEntry(2, &shop_tab);
        break;
    case SHOP_PAGE_PUT:
        category = ItemSort_GetEntry(3, &shop_tab);
        break;
    case SHOP_PAGE_DRAW:
        category = ItemSort_GetEntry(4, &shop_tab);
        break;
    case SHOP_PAGE_HEALING:
        category = ItemSort_GetEntry(5, &shop_tab);
        break;
    case SHOP_PAGE_REPAIR:
        category = ItemSort_GetEntry(6, &shop_tab);
        break;
    case SHOP_PAGE_NONE:
    default:
        category = -1;
        break;
    }

    return category;
}

static inline void Shop_ShowListCountInline(s32 count) {
    UiAnimDraw draw;
    UiAnimList list;

    draw = shop_list_draw;
    list.lookup = (void *(*)(s32))DbItem_GetName;
    list.count = count;
    list.pos = -3.0f;
    list.place = ShopProc_Place;
    list.elem_of = 0;
    list.step = 0;
    list.keys = shop_items;
    UiAnim_Set(shop_category, &draw, &list);
    UiAnim_SetVisible(shop_category, 1, 1);
    shop_place_mode = 2;
    UiAnim_SetTarget(shop_category, 1, shop_list.cursor);
}

static inline void Shop_ShowListInline(void) {
    UiAnimDraw draw;
    UiAnimList list;

    draw = shop_list_draw;
    list.lookup = (void *(*)(s32))DbItem_GetName;
    list.pos = -3.0f;
    list.place = ShopProc_Place;
    list.elem_of = 0;
    list.step = 0;
    list.keys = shop_items;
    list.count = shop_item_count;
    UiAnim_Set(shop_category, &draw, &list);
    UiAnim_SetVisible(shop_category, 1, 1);
    shop_place_mode = 2;
    UiAnim_SetTarget(shop_category, 1, shop_list.cursor);
}

static void Shop_UpdateList(MenuEvent *ev) {
    s32 page;
    u8 max_durability;
    s32 cursor;
    s32 i;
    s32 buttons;
    s32 *p;
    s32 item;
    ItemDefinition *def;
    s32 full;
    u8 desc_shown;
    s32 category;

    page = shop_screen.page;
    category = shop_category;
    if (page == SHOP_PAGE_BUY) {
        UiProc_SetMarkedKeys(-2, -2);
    } else {
        UiProc_SetMarkedKeys((s16)Equip_GetSlotItem(category), -2);
    }

    if (shop_screen.flags.f.b2) {
        Shop_ApplyTransaction();
        Shop_BuildList(shop_category, Shop_PageSourceInline(page));
        shop_list.flags.f.b5 = shop_count_before != shop_item_count;
        if (shop_list.flags.f.b5) {
            Shop_ShowListCountInline(shop_item_count);
            shop_list.flags.f.b5 = 0;
        }

        Inventory_Recount();
        Player_RecalcStats(STATS_HAND_RIGHT | STATS_HAND_LEFT);
        Player_SetupGauges(1);
        shop_screen.flags.f.b2 = 0;
    }

    if (shop_screen.flags.f.b3) {
        Shop_BuildList(shop_category, Shop_PageSourceInline(page));
        shop_screen.flags.f.b3 = 0;
        shop_list.delay = 10.0f;
    }

    if (!(shop_list.cursor < shop_item_count)) {
        shop_list.cursor = shop_item_count - 1;
    }

    cursor = shop_list.cursor;
    item = shop_items[cursor];
    if (shop_item_count <= 0) {
        cursor = 0;
        shop_list.cursor = 0;
        item = -1;
    }

    if (ev->event == MENU_EV_ENTER) {
        shop_list.cursor = 0;
        shop_list.flags.f.b3 = 0;
        shop_list.flags.f.b2 = 0;
        Menu_ResetItemDescFade();
        Equip_MarkWornItems(Shop_PageSourceInline(page) != 2);
        if (page == SHOP_PAGE_BUY) {
            p = shop_new_marks;
            for (i = 0; i < ITEM_MAX; i++, p++) {
                *p = 0;
                if (Inventory_GetSlot(i)->state == STOCK_STATE_NEW) {
                    Item_GetTable();
                    *p = 1;
                }
            }

            shop_list.flags.f.b6 = 1;
            UiProc_SetBadgeTable(shop_new_marks, 0);
        } else {
            UiProc_SetBadgeTable(NULL, 0);
        }

        shop_tab = 0;
        shop_category = 6;
        Shop_BuildList(6, Shop_PageSourceInline(page));
        Shop_ShowListInline();
    }

    if (ev->event != MENU_EV_IDLE) {
        return;
    }

    buttons = ev->buttons;
    if (buttons & PAD_UP) {
        cursor--;
        if (cursor < 0) {
            cursor = shop_item_count - 1;
            if (cursor < 0) {
                cursor = 0;
            }
        }

        ev->buttons = 0;
    } else if (buttons & PAD_DOWN) {
        cursor++;
        if (!(cursor < shop_item_count)) {
            cursor = 0;
        }

        ev->buttons = 0;
    } else if (buttons & (PAD_LEFT | PAD_L1)) {
        UiAnim_SetVisible(shop_category, 0, 1);
        Menu_ResetItemDescFade();
        shop_list.cursor = 0;
        shop_list.state = 1;
        shop_place_mode = 2;
        shop_tab--;
        shop_category = Shop_NextCategoryInline(shop_screen.page);
        Shop_BuildList(shop_category, Shop_PageSourceInline(page));
        Shop_ShowListInline();
        Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
        ev->buttons = 0;

        return;
    } else if (buttons & (PAD_RIGHT | PAD_R1)) {
        UiAnim_SetVisible(shop_category, 0, 1);
        Menu_ResetItemDescFade();
        shop_list.cursor = 0;
        shop_list.state = 1;
        shop_place_mode = 2;
        shop_tab++;
        shop_category = Shop_NextCategoryInline(shop_screen.page);
        Shop_BuildList(shop_category, Shop_PageSourceInline(page));
        Shop_ShowListInline();
        Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
        ev->buttons = 0;

        return;
    } else if (buttons & PAD_TRIANGLE) {
        UiAnim_SetVisible(shop_category, shop_list.flags.f.b2, 1);
        if (shop_list.flags.f.b2) {
            Shop_ShowListInline();
        }

        shop_place_mode = 2;
        shop_list.flags.f.b2 = !shop_list.flags.f.b2;
        shop_list.delay = 15.0f;
        ev->help = shop_list.flags.f.b2;
        Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
        ev->buttons = 0;
    } else if (buttons & PAD_SQUARE) {
        shop_list.flags.f.b3 = !shop_list.flags.f.b3;
        Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
        ev->buttons = 0;
    } else if (buttons & PAD_CIRCLE) {
        if (shop_item_count > 0) {
            full = 0;
            if (page == SHOP_PAGE_REPAIR) {
                def = &Item_GetTable()[item];
                if (def->category == ITEM_CATEGORY_ARMOUR) {
                    max_durability = def->max_durability;
                    if (max_durability == Inventory_GetEntry(item)->durability) {
                        full = 1;
                    }
                } else if (def->category == ITEM_CATEGORY_WEAPON) {
                    max_durability = def->max_durability;
                    if (max_durability == Inventory_GetEntry(item)->durability) {
                        full = 1;
                    }
                }
            }

            if (full) {
                Snd_PlaySe(SE_MENU_DECIDE, ev->se_volume);
            } else {
                shop_deal.item = item;
                shop_screen.flags.f.b4 = 1;
                shop_deal.mode = page;
                shop_list.delay = 10.0f;
                shop_deal.count = 1;
                shop_count_before = shop_item_count;
                Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
            }

            ev->buttons = 0;
        }
    } else if (buttons & PAD_CROSS) {
        desc_shown = shop_list.flags.f.b2;
        if (desc_shown) {
            UiAnim_SetVisible(shop_category, desc_shown, 1);
            if (shop_list.flags.f.b2) {
                Shop_ShowListInline();
            }

            shop_place_mode = 2;
            shop_list.flags.f.b2 = !shop_list.flags.f.b2;
            shop_list.delay = 15.0f;
            ev->help = shop_list.flags.f.b2;
            Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
            ev->buttons = 0;
        } else {
            ev->menu = MenuStack_Pop();
            UiAnim_SetVisible(shop_category, 0, 1);
            if (shop_category > 4) {
                ev->menu_arg = shop_category + 1;
            } else {
                ev->menu_arg = shop_category;
            }

            UiProc_SetBadgeTable(NULL, 0);
            UiProc_SetRedTable(0, 0);
            ev->buttons = 0;
            ev->event = MENU_EV_LEAVE;
            Snd_PlaySe(SE_MENU_SWITCH, ev->se_volume);
            ev->buttons = 0;
        }
    }

    if (UiAnim_SetTarget(shop_category, 0, shop_list.cursor) != 0 || shop_list.flags.f.b2) {
        if (shop_list.cursor != cursor) {
            Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
        }

        shop_list.cursor = cursor;
        shop_place_mode = 0;
        shop_list.flags.f.b4 = 0;
    }
}

static void Shop_BuildList(s32 category, s32 source) {
    ItemDefinition *def;
    s32 i;
    ItemDefinition *items;
    u8 *entry;

    items = Item_GetTable();
    shop_item_count = 0;
    memset(shop_items, -1, 0x1000);
    for (i = 0; i < ITEM_MAX; i++) {
        entry = (u8 *)(Inventory_GetEntry(ItemSort_GetItem(i)));
        switch (source) {
        case 0:
            if (Inventory_GetSlot(ItemSort_GetItem(i))->state == 0) {
                continue;
            }

            if ((s32)Inventory_GetSlot(ItemSort_GetItem(i))->stock <= 0) {
                continue;
            }

            break;
        case 1:
            if ((s32)Inventory_GetSlot(ItemSort_GetItem(i))->deposit <= 0) {
                continue;
            }

            break;
        case 2:
            if ((s32)entry[2] <= 0) {
                continue;
            }

            break;
        }

        def = &items[ItemSort_GetItem(i)];
        if (category >= 2 || def->category == ITEM_CATEGORY_WEAPON) {
            if (category < 2 || category >= 9 ||
                    (def->category == ITEM_CATEGORY_ARMOUR && def->type == category - 2)) {
                if (category != 9 || def->category == ITEM_CATEGORY_CONSUMABLE) {
                    shop_items[shop_item_count] = ItemSort_GetItem(i);
                    shop_item_count++;
                }
            }
        }
    }
}

void Shop_ClearNewMarksIfShown(void) {
    s32 i;

    if (shop_list.flags.f.b6) {
        for (i = 0; i < ITEM_MAX; i++) {
            shop_new_marks[i] = 0;
            if (Inventory_GetSlot(i)->state == STOCK_STATE_NEW) {
                Inventory_GetSlot(i)->state = STOCK_STATE_LISTED;
            }
        }
    }

    shop_list.flags.f.b6 = 0;
}

void Shop_ClearNewMarks(void) {
    s32 i;
    s32 *p = shop_new_marks;

    for (i = 0; i < ITEM_MAX; i++, p++) {
        *p = 0;
        if (Inventory_GetSlot(i)->state == STOCK_STATE_NEW) {
            Inventory_GetSlot(i)->state = STOCK_STATE_LISTED;
        }
    }
}

static void Shop_LoadIcons(u32 page) {
    s32 count = 10;
    s32 i;

    switch (page) {
    case SHOP_PAGE_BUY:
    case SHOP_PAGE_PUT:
    case SHOP_PAGE_DRAW:
        count = 10;
        break;
    case SHOP_PAGE_SELL:
    case SHOP_PAGE_HEALING:
        count = 9;
        break;
    case SHOP_PAGE_REPAIR:
        count = 7;
        break;
    }

    for (i = 0; i < count; i++) {
        Ui_LoadItemImageSmall((s16)Equip_GetSlotItem(i), i);
    }

    for (; count < 10; count++) {
        Ui_LoadItemImageSmall(-1, count);
    }
}

static void ShopProc_Place(s32 row, UiAnimDraw *draw, UiAnimList *list) {
    UiAnim *info;

    UiAnim_Get(shop_category, &info);
    switch (shop_place_mode) {
    case 0:
        draw->t = list->pos - (f32)row;
        break;
    case 2:
        if (row >= shop_list.cursor - 3 && row <= shop_list.cursor + 3) {
            draw->t = shop_item_pos[row] = list->pos - (f32)row;
        } else {
            draw->t = shop_item_pos[row] = -5.0f;
        }

        break;
    }
}

s32 *shop_items = (s32 *)menu_list_items_buf;
f32 *shop_item_pos = (f32 *)menu_list_pos_buf;
f32 shop_info_angle = -2.99f;
f32 shop_stats_angle = -2.99f;
f32 shop_status_angle = -2.99f;
