#include "game/ui_types.h"
#include "game/item.h"
#include "game/save.h"
#include "game/ui.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/math.h"
#include "game/math.h"
#include "game/gfx.h"

/* s32 ids passed without the s16 conversion of player.h's prototypes; player.h is not included. */
InventoryEntry *Inventory_GetEntry(s32);
StockEntry *Inventory_GetSlot(s32);
s32 PlayerData_GetCunes(void);
static void ShopProc_DrawItemInfo(UiSpriteDraw *spr, s32 pane, u32 mode, s32 arg);
static void ShopProc_DrawItemStats(UiSpriteDraw *spr, s32 elem_id, u32 mode, s32 item);
static void ShopProc_DrawCategory(UiSpriteDraw *spr, s32 elem_id, u32 mode, u32 category);

/* What Menu_DrawSlotLabel hands its label proc, by value: the equipment slot. */
typedef struct {
    s32 id;
} MsgId;

static void MenuProc_DrawLabel(UiSpriteDraw *spr, s32 elem_id, u32 mode, MsgId label);

UiElem shop_info_window;
ShopInfoFade shop_info_fade;
UiElem shop_stats_window;
char shop_text_buf[256];
s32 shop_menu_category;
s32 shop_menu_page; /* ShopPage, -1 before a page is set */
s32 shop_menu_unused;
f32 shop_orbit_b_x;
f32 shop_orbit_b_y;
f32 shop_orbit_x;
f32 shop_orbit_y;
f32 help_text_time;
f32 shop_cursor_phase;
s32 item_desc_alpha;

void Menu_DrawHelpText(s32 menu, s32 help) {
    UiColor color;
    TextParam text;
    const char *str;

    color.w = 0x80808080;
    menu += help;
    if (help_text_id != menu) {
        help_text_id = menu;
        help_text_time = ui_clock;
    }

    str = Msg_GetText(menu + MSG_MENU_HELP);
    if (str == 0) {
        return;
    }

    TextParam_Init(&text, str, strlen(str));
    text.x = 622.0f;
    text.y = 415.0f;
    text.align = TEXT_ALIGN_RIGHT;
    text.width_scale = 1.0f;
    text.scale = 0.7f;
    text.fade_time = 3.0f * (ui_clock - help_text_time);
    Text_Render(&text, color);
    Text_DrawGlyphs(TEXT_GLYPHS_TRAIL);
}

void ShopMenu_DrawItemInfoRing(s32 item, s32 page, f32 ang) {
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;
    UiElem elem;
    Vec2 pos;
    f32 dist, rot, dir, dx, dy;

    list = MenuLayout_Get(LAYOUT_MAIN)->lists[10];
    groups = MenuLayout_GetGroups(LAYOUT_MAIN);
    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
    if (page == -1) {
        shop_menu_page = -1;
    } else {
        shop_menu_page = page;
    }

    for (i = 0; i < list->count; i++) {
        elem = list->elems[i];
        {
            Vec2 center = { 0 };

            center.x = 735.0f;
            center.y = 129.0f;
            pos.x = elem.x;
            pos.y = elem.y;
            dx = elem.x - 735.0f;
            dy = elem.y - 129.0f;
            dist = sqrtf(dx * dx + dy * dy);
            dir = Vec2_Angle((f32 *)&pos, (f32 *)&center);
            rot = dir + ang / 2.0f;
            elem.x = 735.0f + dist * sinf(rot);
            elem.y = 129.0f + dist * cosf(rot);
        }
        Ui_DrawList(&elem, &groups[list->elems[i].group], ShopProc_DrawItemInfo, item);
    }
}

/* Needs mwcps2-3.0b38 (config/game_cflags.txt): b52 emits addiu at the switch range check. */

static void ShopProc_DrawItemInfo(UiSpriteDraw *spr, s32 pane, u32 mode, s32 arg) {
    char buf[256];
    Mtx2 xform;
    UiColor color;
    s32 item = (s16)arg;
    UiSprite *sprite;
    s32 in_stock;
    ItemDefinition *def;
    s32 durability;

    xform = shop_info_identity;
    if (mode < 300) {
        xform.x = spr->x;
        xform.y = spr->y;
        if (mode == 0) {
            spr->color.b[0] = 0x40;
            spr->color.b[1] = 0x40;
            spr->color.b[2] = 0x40;
        }

        Ui_DrawSprite(spr->tex, spr->rect.f, spr->uv.v, &spr->color, &xform, mode);

        return;
    }

    switch (mode) {
    case 300: {
        Mtx2 xform2;

        xform2 = shop_info_identity_b;
        sprite = &MenuLayout_GetGroups(LAYOUT_RES)[10].sprites[pane + 15];
        color.w = 0x30808080;
        xform2.x = spr->left;
        xform2.y = spr->top;
        Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &color, &xform2, mode);
        break;
    }
    case 301:
        sprite = &MenuLayout_GetGroups(LAYOUT_RES)[11].sprites[pane + 15];
        color.w = 0x30808080U;
        xform.m[0] = 1.1f;
        xform.m[3] = 1.0f;
        xform.x = spr->left - 5.0f;
        xform.y = spr->top - 4.0f;
        Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &color, &xform, mode);
        break;
    }

    switch (pane) {
    case 0:
        switch (mode) {
        case 10001:
            shop_info_window.x = spr->left;
            shop_info_window.y = spr->top;
            shop_info_window.scale_y = shop_info_window.scale_x = 1.25f;
            shop_info_window.color.w = 0x80FFFFFF;
            Ui_DrawImage(&shop_info_window);
            break;
        }

        break;
    case 1:
        switch (mode) {
        case 0x12F:
            if (item > 0) {
                durability = 0;
                in_stock = 0;
                if (item != shop_info_fade.item[pane]) {
                    shop_info_fade.alpha[pane] = 0;
                    shop_info_fade.item[pane] = item;
                }

                if (shop_info_fade.alpha[pane] < 0x80) {
                    shop_info_fade.alpha[pane] += 0x10;
                }

                color.w = 0x80808080;
                switch (shop_menu_page) {
                case SHOP_PAGE_NONE:
                    break;
                case SHOP_PAGE_BUY:
                case SHOP_PAGE_DRAW:
                    durability = Inventory_GetSlot(item)->durability;
                    in_stock = 1;
                    break;
                case -1:
                case SHOP_PAGE_SELL:
                case SHOP_PAGE_PUT:
                case SHOP_PAGE_HEALING:
                case SHOP_PAGE_REPAIR:
                    durability = Inventory_GetEntry(item)->durability;
                    in_stock = 0;
                    break;
                }

                sprintf(buf, "%3d", durability);
                if (Item_GetCategory(item) == ITEM_CATEGORY_CONSUMABLE) {
                    strcpy(buf, "---");
                } else if (Item_GetCategory(item) == ITEM_CATEGORY_ARMOUR) {
                    def = &Item_GetTable()[(s16)item];
                    switch (def->type) {
                    case ARMOUR_BRACELET:
                    case ARMOUR_AMULET:
                        strcpy(buf, "---");
                        break;
                    default:
                        Item_GetMaxDurability(item);
                        break;
                    }
                } else {
                    Item_GetMaxDurability(item);
                }

                if (Item_IsDurabilityLow(item, in_stock)) {
                    color.w = 0x80404080;
                } else {
                    color.w = 0x80808080;
                }

                Text_Draw(spr->left, spr->top, buf, TEXT_ALIGN_RIGHT, color, 0.9f);
            }

            break;
        case 0x130:
            durability = 0;
            if ((s16)item > 0) {
                def = &Item_GetTable()[arg];
                if (def->category == ITEM_CATEGORY_ARMOUR) {
                    durability = def->max_durability;
                    switch (def->type) {
                    case ARMOUR_BRACELET:
                    case ARMOUR_AMULET:
                        durability = 0;
                        break;
                    }
                } else if (def->category == ITEM_CATEGORY_WEAPON) {
                    durability = def->max_durability;
                }

                color.w = 0x80808080;
                if (durability == 0) {
                    strcpy(buf, "/---");
                } else {
                    sprintf(buf, "/%d", durability);
                }

                Text_Draw(spr->left, spr->top, buf, TEXT_ALIGN_LEFT, color, 0.8f);
            }

            break;
        }

        break;
    case 2:
        switch (mode) {
        case 0x12E:
            if ((s16)item > 0) {
                ItemDefinition *def2 = &Item_GetTable()[arg];

                if (item != shop_info_fade.item[pane]) {
                    shop_info_fade.alpha[pane] = 0;
                    shop_info_fade.item[pane] = item;
                }

                if (shop_info_fade.alpha[pane] < 0x80) {
                    shop_info_fade.alpha[pane] += 0x10;
                }

                color.w = 0x80808080;
                sprintf(buf, "%3.1f", (f64)(u2f(def2->weight) / 10.0f));
                Text_Draw(spr->left, spr->top, buf, TEXT_ALIGN_RIGHT, color, 0.9f);
            }

            break;
        }

        break;
    }
}

void ShopMenu_DrawItemStatsRing(s32 item, f32 ang) {
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;
    UiElem elem;
    Vec2 pos;
    f32 dist, rot, dir, dx, dy;

    list = MenuLayout_Get(LAYOUT_SHOP)->lists[1];
    groups = MenuLayout_GetGroups(LAYOUT_SHOP);
    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
    for (i = 0; i < list->count; i++) {
        elem = list->elems[i];
        {
            Vec2 center = { 0 };

            center.x = 735.0f;
            center.y = 129.0f;
            pos.x = elem.x;
            pos.y = elem.y;
            dx = elem.x - 735.0f;
            dy = elem.y - 129.0f;
            dist = sqrtf(dx * dx + dy * dy);
            dir = Vec2_Angle((f32 *)&pos, (f32 *)&center);
            rot = dir + ang;
            elem.x = 735.0f + dist * sinf(rot);
            elem.y = 129.0f + dist * cosf(rot);
        }
        Ui_DrawList(&elem, &groups[list->elems[i].group], ShopProc_DrawItemStats, item);
    }
}

static void ShopProc_DrawItemStats(UiSpriteDraw *spr, s32 elem_id, u32 mode, s32 item) {
    Mtx2 xform;
    UiColor color;
    UiColor price_color;
    UiColor coin_color;
    UiColor weight_color;
    UiColor max_color;
    UiColor durability_color;
    u32 unused;

    xform = shop_stats_identity;
    color.w = 0x80808080;
    if ((u32)(mode - 1000) <= 1 || mode == 1002) {
        switch (shop_menu_page) {
        case SHOP_PAGE_SELL:
        case SHOP_PAGE_PUT:
        case SHOP_PAGE_DRAW:
        case SHOP_PAGE_HEALING:
        case SHOP_PAGE_REPAIR:
            return;
        }
    }

    if (mode < 600) {
        xform.x = spr->x;
        xform.y = spr->y;
        if (mode == 0) {
            spr->color.b[0] = 0x40;
            spr->color.b[1] = 0x40;
            spr->color.b[2] = 0x40;
        }

        Ui_DrawSprite(spr->tex, spr->rect.f, spr->uv.v, &spr->color, &xform, mode);

        return;
    }

    switch (mode) {
    case 0x259:
        break;
    case 0x25A:
        break;
    case 0x25B: {
        UiSprite *r;
        UiSprite *q = MenuLayout_GetGroups(LAYOUT_RES)[10].sprites;

        xform.x = spr->left;
        xform.y = spr->top;
        r = &q[16];
        Ui_DrawSprite(r->tex, r->rect, r->uv.v, &spr->color, &xform, 0);

        return;
    }
    case 0x25C: {
        UiSprite *r;
        UiSprite *q = MenuLayout_GetGroups(LAYOUT_RES)[11].sprites;

        xform.x = spr->left;
        xform.y = spr->top;
        r = &q[16];
        Ui_DrawSprite(r->tex, r->rect, r->uv.v, &spr->color, &xform, 0);

        return;
    }
    case 0x25D:
        if (item > 0) {
            f32 durability;
            s32 in_stock;

            Item_GetMaxDurability(item);
            in_stock = 0;
            switch (shop_menu_page) {
            case SHOP_PAGE_BUY:
            case SHOP_PAGE_DRAW:
                durability = u2f(Inventory_GetSlot((s16)item)->durability);
                in_stock = 1;
                break;
            case SHOP_PAGE_SELL:
            case SHOP_PAGE_PUT:
            case SHOP_PAGE_HEALING:
            case SHOP_PAGE_REPAIR:
                durability = u2f(Inventory_GetEntry((s16)item)->durability);
                in_stock = 0;
                break;
            case SHOP_PAGE_NONE:
                break;
            }

            if (Item_IsDurabilityLow(item, in_stock) != 0) {
                durability_color.w = 0x80404080;
            } else {
                durability_color.w = 0x80808080;
            }

            sprintf(shop_text_buf, "%3d", (s32)durability);
            if (Item_GetCategory(item) == ITEM_CATEGORY_CONSUMABLE) {
                strcpy(shop_text_buf, "---");
            } else if (Item_GetCategory(item) == ITEM_CATEGORY_ARMOUR) {
                ItemDefinition *def = &Item_GetTable()[item];

                switch (def->type) {
                case ARMOUR_BRACELET:
                case ARMOUR_AMULET:
                    strcpy(shop_text_buf, "---");
                    break;
                }
            }

            Text_Draw(spr->left, spr->top, shop_text_buf, TEXT_ALIGN_LEFT, durability_color, 0.9f);
        }

        break;
    case 0x25E:
        if (item > 0) {
            s32 max_durability = 0;
            ItemDefinition *def = &Item_GetTable()[item];

            if (def != NULL && item != -1) {
                if (def->category == ITEM_CATEGORY_ARMOUR) {
                    def = &Item_GetTable()[item];
                    switch (def->type) {
                    case ARMOUR_BRACELET:
                    case ARMOUR_AMULET:
                        max_durability = 0;
                        break;
                    default:
                        max_durability = def->max_durability;
                        break;
                    }
                } else if (def->category == ITEM_CATEGORY_WEAPON) {
                    max_durability = def->max_durability;
                }

                max_color.w = 0x80808080;
                if (max_durability == 0) {
                    strcpy(shop_text_buf, "/---");
                } else {
                    sprintf(shop_text_buf, "/%3d", max_durability);
                }

                Text_Draw(spr->left, spr->top, shop_text_buf, TEXT_ALIGN_LEFT, max_color, 0.9f);

                return;
            }
        }

        break;
    case 0x25F: {
        UiSprite *r;
        UiSprite *q = MenuLayout_GetGroups(LAYOUT_RES)[10].sprites;

        xform.x = spr->left;
        xform.y = spr->top;
        r = &q[17];
        Ui_DrawSprite(r->tex, r->rect, r->uv.v, &spr->color, &xform, 0);

        return;
    }
    case 0x260: {
        UiSprite *r;
        UiSprite *q = MenuLayout_GetGroups(LAYOUT_RES)[11].sprites;

        xform.x = spr->left;
        xform.y = spr->top;
        r = &q[17];
        Ui_DrawSprite(r->tex, r->rect, r->uv.v, &spr->color, &xform, 0);

        return;
    }
    case 0x261:
        if (item > 0) {
            ItemDefinition *def = &Item_GetTable()[item];

            weight_color.w = 0x80808080;
            sprintf(shop_text_buf, "%3.1f", def->weight / 10.0f);
            Text_Draw(spr->left, spr->top, shop_text_buf, TEXT_ALIGN_LEFT, weight_color, 0.9f);

            return;
        }

        break;
    case 0x2711:
        shop_stats_window.x = spr->left;
        shop_stats_window.y = spr->top;
        shop_stats_window.scale_x = 1.0f;
        shop_stats_window.color.w = 0x80FFFFFF;
        shop_stats_window.scale_y = 1.0f;
        Ui_DrawImage(&shop_stats_window);

        return;
    case 0x3E8:
        xform.x = spr->x;
        xform.y = spr->y;
        Ui_DrawSprite(spr->tex, spr->rect.f, spr->uv.v, &spr->color, &xform, mode);

        return;
    case 0x3E9: {
        coin_color.w = 0x80808080;
        Text_Draw(spr->left, spr->top, "C", TEXT_ALIGN_RIGHT, coin_color, 0.9f);

        return;
    }
    case 0x3EA:
        if (item > 0) {
            ItemDefinition *def = &Item_GetTable()[item];
            StockEntry *r = Inventory_GetSlot((s16)item);

            price_color.w = 0x80808080;
            if (r->state == 2) {
                sprintf(shop_text_buf, "%d", 5);
            } else {
                sprintf(shop_text_buf, "%d", def->price);
            }

            Text_Draw(spr->left, spr->top, shop_text_buf, TEXT_ALIGN_RIGHT, price_color, 0.9f);

            return;
        }

        sprintf(shop_text_buf, "---");
        Text_Draw(spr->left, spr->top, shop_text_buf, TEXT_ALIGN_RIGHT, color, 0.9f);
        break;
    }
}

void ShopMenu_DrawCategoryRing(s32 category, s32 page, f32 ang) {
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;
    UiElem elem;
    Vec2 pos;
    f32 dist, rot, dir, dx, dy;
    s32 alpha;

    list = MenuLayout_Get(LAYOUT_SHOP)->lists[0];
    groups = MenuLayout_GetGroups(LAYOUT_SHOP);
    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
    shop_menu_page = page;
    shop_menu_category = category;
    for (i = 0; i < list->count; i++) {
        elem = list->elems[i];
        {
            Vec2 center = { 0 };

            center.x = 108.0f;
            center.y = 72.0f;
            pos.x = elem.x;
            pos.y = elem.y;
            dx = elem.x - 108.0f;
            dy = elem.y - 72.0f;
            dist = sqrtf(dx * dx + dy * dy);
            dir = Vec2_Angle((f32 *)&pos, (f32 *)&center);
            rot = dir + ang;
            alpha = (s32)(256.0f * (ang / -2.99f)) + 0x80;
            if (alpha < 0) {
                alpha = 0;
            }

            if (alpha > 0x80) {
                alpha = 0x80;
            }

            elem.color.b[3] = alpha;
            elem.x = 108.0f + dist * sinf(rot);
            elem.y = 72.0f + dist * cosf(rot);
        }
        Ui_DrawList(&elem, &groups[list->elems[i].group], (UiDrawProc *)ShopProc_DrawCategory,
                category);
    }
}

static void ShopProc_DrawCategory(UiSpriteDraw *spr, s32 elem_id, u32 mode, u32 category) {
    UiColor title_color;
    UiColor cunes_color;
    Mtx2 xform;
    UiSprite *sprite;
    s32 cursor_kind;

    xform = shop_category_identity;
    shop_cursor_phase += 0.1f;
    if (mode < 2000) {
        xform.x = spr->x;
        xform.y = spr->y;
        if (mode == 0) {
            spr->color.b[0xC - 0xC] = 0x40;
            spr->color.b[0xD - 0xC] = 0x40;
            spr->color.b[0xE - 0xC] = 0x40;
        }

        switch (shop_menu_page) {
        case SHOP_PAGE_NONE:
        case SHOP_PAGE_BUY:
            break;
        case SHOP_PAGE_SELL:
            if (mode == 0x1FD) {
                return;
            }

            break;
        case SHOP_PAGE_PUT:
            if (elem_id == 100) {
                return;
            }

            break;
        case SHOP_PAGE_DRAW:
            if (elem_id == 100) {
                return;
            }

            break;
        case SHOP_PAGE_HEALING:
            if (mode == 0x1FD) {
                return;
            }

            if (elem_id == 100) {
                return;
            }

            break;
        case SHOP_PAGE_REPAIR:
            if (mode == 0x1FB) {
                return;
            }

            if (mode == 0x1FC) {
                return;
            }

            if (mode == 0x1FD) {
                return;
            }

            if (elem_id == 100) {
                return;
            }

            break;
        }

        Ui_DrawSprite(spr->tex, spr->rect.f, spr->uv.v, &spr->color, &xform, mode);
    }

    if (category == mode - 1500) {
        shop_orbit_x = 32.0f + spr->left + 75.0f * sinf(0.1f * shop_cursor_phase);
        shop_orbit_y = 32.0f + spr->top + 75.0f * cosf(0.1f * shop_cursor_phase);
        sprite = MenuLayout_GetGroups(LAYOUT_SHOP)[6].sprites;
        xform.x = spr->left;
        xform.y = spr->top;
        xform.m[3] = 1.0f;
        xform.m[0] = 1.0f;
        Color_Pulse(ui_clock, spr->color.b);
        Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &spr->color, &xform, mode);
    }

    if (category == mode - 500) {
        shop_orbit_b_x = 32.0f + spr->left + 75.0f * sinf(3.14f + 0.1f * shop_cursor_phase);
        shop_orbit_b_y = 32.0f + spr->top + 75.0f * cosf(3.14f + 0.1f * shop_cursor_phase);
        if (category != 4) {
            shop_orbit_x = 32.0f + spr->left + 75.0f * sinf(0.1f * shop_cursor_phase);
            shop_orbit_y = 32.0f + spr->top + 75.0f * cosf(0.1f * shop_cursor_phase);
        }

        cursor_kind = 0;
        switch (category) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            cursor_kind = 0;
            break;
        case 6:
        case 7:
        case 8:
        case 9:
            cursor_kind = 1;
            break;
        }

        sprite = &MenuLayout_GetGroups(LAYOUT_SHOP)[6].sprites[cursor_kind];
        xform.x = spr->left;
        xform.y = spr->top;
        xform.m[3] = 1.0f;
        xform.m[0] = 1.0f;
        Color_Pulse(ui_clock, spr->color.b);
        Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &spr->color, &xform, mode);
    }

    if (mode == 5000) {
        title_color.w = 0x80808080;
        title_color.b[3] = spr->color.b[3] * 2;
        switch (shop_menu_page) {
        case SHOP_PAGE_NONE:
            break;
        case SHOP_PAGE_BUY:
            strcpy(shop_text_buf, "BUY");
            break;
        case SHOP_PAGE_SELL:
            strcpy(shop_text_buf, "SELL");
            break;
        case SHOP_PAGE_PUT:
            strcpy(shop_text_buf, "PUT");
            break;
        case SHOP_PAGE_DRAW:
            strcpy(shop_text_buf, "DRAW");
            break;
        case SHOP_PAGE_HEALING:
            strcpy(shop_text_buf, "HEALING");
            break;
        case SHOP_PAGE_REPAIR:
            strcpy(shop_text_buf, "REPAIR");
            break;
        }

        Text_Draw(spr->left, spr->top, shop_text_buf, TEXT_ALIGN_LEFT, title_color, 0.9f);
    }

    if (elem_id == 100) {
        cunes_color.w = 0x80808080;
        cunes_color.b[3] = spr->color.b[3] * 2;
        if (mode == 100) {
            Text_Draw(spr->left, spr->top, "C", TEXT_ALIGN_LEFT, cunes_color, 0.9f);
        }

        if (mode == 0x65) {
            sprintf(shop_text_buf, "%d", (s16)PlayerData_GetCunes());
            Text_Draw(spr->left, spr->top, shop_text_buf, TEXT_ALIGN_RIGHT, cunes_color, 0.9f);
        }
    }
}

void Menu_DrawItemDesc(s32 shown, s32 item) {
    TextParam text;
    UiColor color;
    char *str = DbItem_GetText(item);

    if (str == NULL) {
        return;
    }

    TextParam_Init(&text, str, strlen(str));
    text.x = 598.0f;
    text.y = 286.0f;
    text.align = TEXT_ALIGN_RIGHT;
    text.width_scale = 1.0f;
    text.scale = 1.1f;
    text.fade_time = 4096.0f;
    text.wrap_width = 100;
    color.w = 0x80808080;
    if (shown) {
        item_desc_alpha += 0x10;
        if (item_desc_alpha > 0x80) {
            item_desc_alpha = 0x80;
        }
    } else {
        item_desc_alpha = 0;
    }

    color.c.a = item_desc_alpha;
    Text_Render(&text, color);
}

void Menu_ResetItemDescFade(void) {
    item_desc_alpha = 0;
}

void Menu_DrawSlotLabel(f32 slide, s32 slot) {
    UiElem elem;
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;

    list = MenuLayout_Get(LAYOUT_RES)->lists[9];
    groups = MenuLayout_GetGroups(LAYOUT_RES);
    for (i = 0; i < list->count; i++) {
        elem = list->elems[i];
        elem.x -= 80.0f * slide;
        Ui_DrawList(&elem, &groups[list->elems[i].group], (UiDrawProc *)MenuProc_DrawLabel, slot);
    }
}

Mtx2 menu_proc_draw_label_identity = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };

static void MenuProc_DrawLabel(UiSpriteDraw *spr, s32 elem_id, u32 mode, MsgId label) {
    Mtx2 xform;
    UiColor color;
    s32 slot = label.id;

    if (mode < 0x2BC) {
        xform = menu_proc_draw_label_identity;
        xform.x = spr->x;
        xform.y = spr->y;
        Ui_DrawSprite(spr->tex, spr->rect.f, spr->uv.v, &spr->color, &xform, mode);

        return;
    }

    switch (mode) {
    case 0x2BC:
        if (slot == 100) {
            slot = 10;
        }

        color.w = 0x80808080;
        Text_Draw(spr->left, spr->top, Msg_GetText(slot + MSG_SLOT_NAMES), TEXT_ALIGN_CENTER, color,
                0.8f);
        break;
    case 0x2BD:
        break;
    }
}

Mtx2 shop_category_identity = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
Mtx2 shop_stats_identity = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
Mtx2 shop_info_identity = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
Mtx2 shop_info_identity_b = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
s32 help_text_id = -1;
