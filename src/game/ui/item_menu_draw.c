#include "game/item_id.h"
#include "game/item.h"
#include "game/player.h"
#include "game/sound.h"
#include "game/ui.h"
#include "game/math.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/math.h"
#include "game/core.h"
#include "game/mdl.h"
#include "game/ui_types.h"
#include "game/input_port.h"

/* Not in item.h: its callers disagree on the id's type (s16 in two units, s32 elsewhere). */
void Inventory_ChangeCount(s16 id, s32 n, s32 durability);
static void ItemMenu_DrawSoulPot(MenuEvent *ev, f32 x);
static void ItemMenuProc_DrawSoulPot(UiSpriteDraw *spr, s32 elem_id, u32 mode);
static void ItemMenu_DrawRing(f32 angle, s32 item);
static void ItemMenu_UpdateSoulPot(MenuEvent *ev);
static void ItemMenu_UpdateList(MenuEvent *ev);
static void ItemMenu_BuildList(void);
static void ItemMenuProc_Place(s32 row, UiAnimDraw *draw, UiAnimList *list);
static void ItemMenuProc_DrawInfo(UiSpriteDraw *spr, s32 elem_id, u32 mode, s32 item);
/* Not in player.h: player.c calls it through an s32 prototype. */
s16 Player_UseItem(s16);

u16 soul_pot_points[8];
ItemMenuState item_menu;
UiElem item_menu_window;
char item_menu_text_buf[256];
s32 item_menu_dim_alpha;
s32 soul_pot_scroll;
s32 item_menu_count;
s32 item_menu_place_mode;
s32 soul_pot_total;
s32 soul_pot_left;
s32 item_menu_mode;
s32 item_menu_draw_flag;
s32 soul_pot_cursor;

static inline char *DbItem_GetTextInline(s32 item) {
    TextTable *table = DbItem_GetTable();

    if (item == 0) {
        return 0;
    }

    if (item == -1) {
        return 0;
    }

    if (table == NULL) {
        return 0;
    }

    return DbTable_GetText(table, item);
}

void ItemMenu_Draw(MenuEvent *ev) {
    UiColor color;
    UiColor dim_color;
    Qword rect;
    Qword uv;
    s32 item;
    s32 item_shown;
    f32 angle;

    menu_draw_handlers[20](ev);
    Menu_ShowSwingLists(MENU_SWING_BOTTOM_RIGHT | MENU_SWING_LEFT);
    if (ev->menu == MENU_ITEMS) {
        item_menu_angle = Approachf(item_menu_angle, -0.02f, 3.5f);
        item = item_menu_items[item_menu.cursor];
        if (item > 0) {
            color.w = 0x80808080;
            Text_Draw(622.0f, 17.0f, DbItem_GetTextInline(item), TEXT_ALIGN_RIGHT, color, 1.1f);
        }
    } else {
        item_menu_angle = Approachf(item_menu_angle, -2.99f, 3.5f);
    }

    if (!(item_menu_angle <= -2.89f)) {
        UiAnim_UpdateAll();
        item_menu_draw_flag = 0;
        angle = -item_menu_angle / 1.5f;
        item_shown = item_menu_items[item_menu.cursor];
        if (item_menu_count <= 0) {
            item_shown = -1;
        }

        ItemMenu_DrawRing(angle, item_shown);
        Menu_DrawFrame(-angle, 1, item_menu_count - 1, item_menu.cursor);
    }

    rect = item_menu_dim_rect[0];
    uv = item_menu_dim_uv[0];
    if (item_menu_mode == ITEM_MENU_MODE_SOUL_POT) {
        soul_pot_x = soul_pot_x - (soul_pot_x - 10.0f) / 4.0f;
        item_menu_dim_alpha = item_menu_dim_alpha - (item_menu_dim_alpha - 64.0f) / 4.0f;
    } else {
        soul_pot_x = soul_pot_x - (soul_pot_x + 300.0f) / 4.0f;
        item_menu_dim_alpha = item_menu_dim_alpha - item_menu_dim_alpha / 4.0f;
    }

    dim_color.w = 0;
    dim_color.b[3] = item_menu_dim_alpha;
    Ui_DrawSpriteRotated(0, rect.f, uv.f, &dim_color, 0.0f, 0);
    ItemMenu_DrawSoulPot(ev, soul_pot_x);
}

static void ItemMenu_DrawSoulPot(MenuEvent *ev, f32 x) {
    UiElem gauge_elem;
    UiElem value_elem;
    UiList *value_list;
    UiSpriteGroup *value_groups;
    u32 i;
    UiList *gauge_list;
    PlayerData *player;
    UiSpriteGroup *gauge_groups;

    gauge_list = MenuLayout_Get(LAYOUT_MAIN)->lists[1];
    gauge_groups = MenuLayout_GetGroups(LAYOUT_MAIN);
    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
    for (i = 0; i < gauge_list->count; i++) {
        gauge_elem = gauge_list->elems[i];
        gauge_elem.x = x;
        Ui_DrawList(&gauge_elem, &gauge_groups[gauge_list->elems[i].group],
                (UiDrawProc *)ItemMenuProc_DrawSoulPot, (s32)(0));
    }

    value_list = MenuLayout_Get(LAYOUT_RES)->lists[11];
    value_groups = MenuLayout_GetGroups(LAYOUT_RES);
    player = PlayerData_Get();
    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
    for (i = 0; i < value_list->count; i++) {
        value_elem = value_list->elems[i];
        value_elem.ofs_x = x;
        Ui_DrawList(&value_elem, &value_groups[value_list->elems[i].group],
                (UiDrawProc *)MenuProc_DrawStatValue,
                (s32)Menu_PackStatValue(
                        value_elem.id, player->stats, (u16 *)(0), soul_pot_points, (u16 *)(0)));
    }
}

static void ItemMenuProc_DrawSoulPot(UiSpriteDraw *spr, s32 elem_id, u32 mode) {
    Mtx2 xform;
    UiColor color;

    if (mode < 300) {
        xform = soul_pot_identity;
        xform.x = spr->x;
        xform.y = spr->y;
        Ui_DrawSprite(spr->tex, spr->rect.f, spr->uv.v, &spr->color, &xform, mode);

        return;
    }

    if (item_menu.flags.f.b0 && soul_pot_cursor + 300 == mode) {
        Ui_DrawSideArrows(
                spr->left - 6.0f, spr->top, 171.0f + spr->left, spr->top, 0.0f, 0.0f, 128.0f);
    }

    if (mode == 500) {
        sprintf(item_menu_text_buf, ("+%d"), soul_pot_left);
        *(u32 *)&color = 0x80808080;
        Text_Draw(spr->left, spr->top, item_menu_text_buf, TEXT_ALIGN_RIGHT, color, 1.1f);
    }
}

static void ItemMenu_DrawRing(f32 angle, s32 item) {
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;
    UiElem elem;
    Vec2 pos;
    f32 dist, rot, dir, dx, dy;

    list = MenuLayout_Get(LAYOUT_MAIN)->lists[0];
    groups = MenuLayout_GetGroups(LAYOUT_MAIN);
    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
    for (i = 0; i < list->count; i++) {
        elem = list->elems[i];
        {
            Vec2 center = { 0 };

            center.x = -70.0f;
            center.y = 276.0f;
            pos.x = elem.x;
            pos.y = elem.y;
            dx = elem.x - -70.0f;
            dy = elem.y - 276.0f;
            dist = sqrtf(dx * dx + dy * dy);
            dir = Vec2_Angle((f32 *)&pos, (f32 *)&center);
            rot = dir + angle;
            elem.x = -70.0f + dist * sinf(rot);
            elem.y = 276.0f + dist * cosf(rot);
        }
        Ui_DrawList(&elem, &groups[list->elems[i].group], ItemMenuProc_DrawInfo, item);
    }
}

static inline s32 ItemMenu_IsAmmoInline(ItemDefinition *def) {
    if (def->category == ITEM_CATEGORY_CONSUMABLE && def->use.use_type == ITEM_USE_AMMO) {
        return 1;
    }

    return 0;
}

static void ItemMenuProc_DrawInfo(UiSpriteDraw *spr, s32 elem_id, u32 mode, s32 item) {
    Mtx2 xform;
    UiColor count_color;
    UiColor weight_color;
    UiSprite *sprite;
    ItemDefinition *def;

    xform = item_menu_info_identity;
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
    case 300:
        if (item > 0) {
            *(u32 *)&count_color = 0x80808080;
            if (ItemMenu_IsAmmoInline(&Item_GetTable()[item])) {
                sprintf(item_menu_text_buf, ("%3d"), Inventory_GetEntry(item)->count);
                Text_Draw(spr->left, spr->top, item_menu_text_buf, TEXT_ALIGN_RIGHT, count_color,
                        0.9f);
                sprintf(item_menu_text_buf, ("(+%d)"), Inventory_GetEntry(item)->rounds);
                Text_Draw(8.0f + spr->left, 3.0f + spr->top, item_menu_text_buf, TEXT_ALIGN_LEFT,
                        count_color, 0.7f);
            } else {
                sprintf(item_menu_text_buf, ("%3d"), Inventory_GetEntry(item)->count);
                Text_Draw(spr->left, spr->top, item_menu_text_buf, TEXT_ALIGN_RIGHT, count_color,
                        0.9f);
            }
        }

        break;
    case 10001:
        item_menu_window.x = spr->left;
        item_menu_window.y = spr->top;
        item_menu_window.scale_x = 1.25f;
        item_menu_window.scale_y = 1.25f;
        item_menu_window.color.w = 0x80FFFFFF;
        Ui_DrawImage(&item_menu_window);
        break;
    case 400:
        if (item > 0) {
            def = &Item_GetTable()[item];
            *(u32 *)&weight_color = 0x80808080;
            /* The float to double conversion needs the fptodp state of config/game_cflags.txt. */
            sprintf(item_menu_text_buf, ("%3.1f"), def->weight / 10.0f);
            Text_Draw(spr->left, spr->top, item_menu_text_buf, TEXT_ALIGN_LEFT, weight_color, 0.9f);
        }

        break;
    case 500:
        sprite = &MenuLayout_GetGroups(LAYOUT_RES)[10].sprites[17];
        xform.x = spr->left;
        xform.y = spr->top;
        Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &spr->color, &xform, 0);
        break;
    }
}

void ItemMenu_Update(MenuEvent *ev) {
    UiAnimDraw draw;
    UiAnimList list;

    if (ev->event == MENU_EV_ENTER) {
        item_menu.cursor = 0;
        ItemMenu_BuildList();
        draw = item_menu_list_draw;
        list.lookup = (void *(*)(s32))DbItem_GetName;
        list.pos = -3.0f;
        list.place = ItemMenuProc_Place;
        list.elem_of = 0;
        list.step = 0;
        list.keys = item_menu_items;
        list.count = item_menu_count;
        UiAnim_Set(UI_ANIM_ITEM_MENU, &draw, &list);
        UiAnim_SetVisible(UI_ANIM_ITEM_MENU, 1, 1);
        item_menu_place_mode = ITEM_MENU_PLACE_NEAR_CURSOR;
        UiAnim_SetTarget(UI_ANIM_ITEM_MENU, 1, item_menu.cursor);
    }

    Ui_LoadItemImage(item_menu_items[item_menu.cursor]);
    if (item_menu.flags.f.b0) {
        switch (item_menu_mode) {
        case ITEM_MENU_MODE_LIST:
            ItemMenu_UpdateList(ev);
            break;
        case ITEM_MENU_MODE_SOUL_POT:
            ItemMenu_UpdateSoulPot(ev);
            break;
        }
    }

    if (!item_menu.flags.f.b0) {
        item_menu.delay -= 1.0f;
        if (item_menu.delay < 0.0f) {
            item_menu.flags.f.b0 = 1;
            switch (item_menu.state) {
            case ITEM_MENU_USED_SOUL_POT:
                item_menu_mode = ITEM_MENU_MODE_LIST;
                item_menu.delay = 15.0f;
                item_menu.flags.f.b0 = 0;
                break;
            case ITEM_MENU_OPEN_SOUL_POT:
                item_menu_mode = ITEM_MENU_MODE_SOUL_POT;
                break;
            }

            item_menu.state = -1;

            return;
        }

        item_menu.flags.f.b0 = 0;

        return;
    }
}

char *DbItem_GetText(s32 item) {
    TextTable *table = DbItem_GetTable();

    if (!item) {
        return NULL;
    }

    if (item == -1) {
        return NULL;
    }

    if (table) {
        return DbTable_GetText(table, item);
    }

    return NULL;
}

char *DbItem_GetName(s32 item) {
    TextTable *table = DbItem_GetTable();

    if (!item) {
        return NULL;
    }

    if (item == -1) {
        return NULL;
    }

    if (table) {
        return DbTable_GetName(table, item);
    }

    return NULL;
}

static void ItemMenu_UpdateSoulPot(MenuEvent *ev) {
    s32 left;

    PlayerData_Get();
    if (ev->buttons & PAD_UP) {
        soul_pot_cursor--;
        soul_pot_scroll = 0;
        if (soul_pot_cursor < 0) {
            soul_pot_cursor = 0;
        } else {
            Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
        }
    } else if (ev->buttons & PAD_DOWN) {
        soul_pot_cursor++;
        soul_pot_scroll = 0;
        if (soul_pot_cursor > 7) {
            soul_pot_cursor = 7;
        } else {
            Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
        }
    } else if (ev->buttons & PAD_RIGHT) {
        if (soul_pot_left > 0) {
            switch (soul_pot_cursor) {
            case 0:
                soul_pot_points[0]++;
                break;
            case 1:
                soul_pot_points[1]++;
                break;
            case 2:
                soul_pot_points[2]++;
                break;
            case 3:
                soul_pot_points[3]++;
                break;
            case 4:
                soul_pot_points[4]++;
                break;
            case 5:
                soul_pot_points[5]++;
                break;
            case 6:
                soul_pot_points[6]++;
                break;
            case 7:
                soul_pot_points[7]++;
                break;
            }

            soul_pot_left--;
            Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
        }
    } else if (ev->buttons & PAD_LEFT) {
        left = soul_pot_left;
        if (left < soul_pot_total) {
            switch (soul_pot_cursor) {
            case 0:
                if (soul_pot_points[0] > 0) {
                    soul_pot_points[0]--;
                    soul_pot_left = left + 1;
                    Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
                }

                break;
            case 1:
                if (soul_pot_points[1] > 0) {
                    soul_pot_points[1]--;
                    soul_pot_left = left + 1;
                    Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
                }

                break;
            case 2:
                if (soul_pot_points[2] > 0) {
                    soul_pot_points[2]--;
                    soul_pot_left = left + 1;
                    Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
                }

                break;
            case 3:
                if (soul_pot_points[3] > 0) {
                    soul_pot_points[3]--;
                    soul_pot_left = left + 1;
                    Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
                }

                break;
            case 4:
                if (soul_pot_points[4] > 0) {
                    soul_pot_points[4]--;
                    soul_pot_left = left + 1;
                    Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
                }

                break;
            case 5:
                if (soul_pot_points[5] > 0) {
                    soul_pot_points[5]--;
                    soul_pot_left = left + 1;
                    Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
                }

                break;
            case 6:
                if (soul_pot_points[6] > 0) {
                    soul_pot_points[6]--;
                    soul_pot_left = left + 1;
                    Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
                }

                break;
            case 7:
                if (soul_pot_points[7] > 0) {
                    soul_pot_points[7]--;
                    soul_pot_left = left + 1;
                    Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
                }

                break;
            }
        }
    } else if (ev->buttons & PAD_CIRCLE) {
        if (soul_pot_left == 0) {
            Player_AddBaseStats(soul_pot_points);
            memset(soul_pot_points, 0, sizeof(soul_pot_points));
            Player_RecalcStats(STATS_HAND_RIGHT | STATS_HAND_LEFT);
            Player_SetupGauges(1);
            item_menu.delay = 15.0f;
            item_menu.flags.f.b0 = 0;
            item_menu.state = ITEM_MENU_USED_SOUL_POT;
            Inventory_ChangeCount(item_menu_items[item_menu.cursor], -1, -1);
            ItemMenu_BuildList();
            Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
        } else {
            Snd_PlaySe(SE_MENU_DECIDE, ev->se_volume);
        }
    } else if (ev->buttons & PAD_CROSS) {
        item_menu_mode = ITEM_MENU_MODE_LIST;
        Snd_PlaySe(SE_MENU_DECIDE, ev->se_volume);
    }

    ev->buttons = 0;
}

static void ItemMenu_UpdateList(MenuEvent *ev) {
    s32 cursor = item_menu.cursor;
    s32 item;

    if (ev->event != MENU_EV_IDLE) {
        return;
    }

    if (ev->buttons & PAD_UP) {
        cursor--;
    } else if (ev->buttons & PAD_DOWN) {
        cursor++;
    } else if (ev->buttons & PAD_CIRCLE) {
        if (item_menu_count > 0) {
            item = item_menu_items[cursor];
            if (item == ITEM_SOUL_POT || item == ITEM_SOUL_POT_50) {
                PlayerData_Get();
                item_menu.delay = 15.0f;
                soul_pot_cursor = 0;
                item_menu.flags.f.b0 = 0;
                item_menu.state = ITEM_MENU_OPEN_SOUL_POT;
                item_menu_mode = ITEM_MENU_MODE_SOUL_POT;
                memset(soul_pot_points, 0, sizeof(soul_pot_points));
                if (item_menu_items[item_menu.cursor] == ITEM_SOUL_POT_50) {
                    soul_pot_left = 0x14;
                    soul_pot_total = 0x14;
                } else {
                    soul_pot_left = 5;
                    soul_pot_total = 5;
                }
            } else {
                Player_UseItem(item);
                ItemMenu_BuildList();
                ev->menu = MENU_HUD;
                ev->buttons = 0;
                ev->event = MENU_EV_LEAVE;
                UiAnim_SetVisible(UI_ANIM_ITEM_MENU, 0, 0);
                SndEmit_SetEnabled(1);
                SndCh_ResumePaused();
            }

            Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
        }
    } else if (ev->buttons & PAD_CROSS) {
        Snd_PlaySe(SE_MENU_SWITCH, ev->se_volume);
        ev->menu = MENU_STATUS;
        ev->buttons = 0;
        ev->event = MENU_EV_LEAVE;
        UiAnim_SetVisible(UI_ANIM_ITEM_MENU, 0, 0);

        return;
    }

    if (cursor < 0) {
        if (item_menu_count > 0) {
            cursor = item_menu_count - 1;
        } else {
            cursor = 0;
        }
    }

    if (cursor >= item_menu_count) {
        cursor = 0;
    }

    if (UiAnim_SetTarget(UI_ANIM_ITEM_MENU, 0, item_menu.cursor) != 0) {
        if (item_menu.cursor != cursor) {
            Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
        }

        item_menu.cursor = cursor;
        item_menu_place_mode = ITEM_MENU_PLACE_PLAIN;
    }
}

static inline s32 ItemMenu_IsAmmoIdInline(s32 item) {
    ItemDefinition *def = &Item_GetTable()[item];

    if (def->category == ITEM_CATEGORY_CONSUMABLE && def->use.use_type == ITEM_USE_AMMO) {
        return 1;
    }

    return 0;
}

static void ItemMenu_BuildList(void) {
    s32 i;
    ItemDefinition *items;
    InventoryEntry *entry;

    items = Item_GetTable();
    item_menu_count = 0;
    memset(item_menu_items, -1, 0x1000);
    for (i = 0; i < ITEM_MAX; i++) {
        entry = Inventory_GetEntry(ItemSort_GetItem(i));
        if (entry->count > 0 ||
                (ItemMenu_IsAmmoIdInline(ItemSort_GetItem(i)) && entry->rounds > 0)) {
            if (items[ItemSort_GetItem(i)].category == ITEM_CATEGORY_CONSUMABLE) {
                item_menu_items[item_menu_count] = ItemSort_GetItem(i);
                item_menu_count++;
            }
        }
    }
}

s32 ItemMenu_IsAmmo(s32 item) {
    ItemDefinition *items = Item_GetTable();
    ItemDefinition *def = &items[item];

    if (def->category == ITEM_CATEGORY_CONSUMABLE && def->use.use_type == ITEM_USE_AMMO) {
        return 1;
    }

    return 0;
}

static void ItemMenuProc_Place(s32 row, UiAnimDraw *draw, UiAnimList *list) {
    UiAnim *anim;
    f32 pos;

    UiAnim_Get(UI_ANIM_ITEM_MENU, &anim);
    switch (item_menu_place_mode) {
    case ITEM_MENU_PLACE_PLAIN:
        draw->t = list->pos - (f32)row;
        break;
    case ITEM_MENU_PLACE_NEAR_CURSOR:
        if (row >= item_menu.cursor - 3 && row <= item_menu.cursor + 3) {
            pos = list->pos - (f32)row;
            item_menu_item_pos[row] = pos;
            draw->t = pos;
        } else {
            item_menu_item_pos[row] = -5.0f;
            draw->t = -5.0f;
        }

        break;
    }
}

UiAnimKey item_menu_list_keys[] = { { -3.0f, 4006 }, { -2.0f, 4005 }, { -1.0f, 4004 },
    { 0.0f, 4003 }, { 1.0f, 4002 }, { 2.0f, 4001 }, { 3.0f, 4000 }, { 0.0f, 0 } };

UiAnimDraw item_menu_list_draw = { 0, 5, 0, item_menu_list_keys, 7, -3.0f, 0, 0 };
Mtx2 item_menu_info_identity = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
Mtx2 soul_pot_identity = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
Qword item_menu_dim_rect[] = { { .w = { 0, 0, 0x44200000, 0x43f00000 } } };
Qword item_menu_dim_uv[] = { { .w = { 0, 0, 0x44200000, 0x43f00000 } } };
s32 *item_menu_items = (s32 *)menu_list_items_buf;
f32 *item_menu_item_pos = (f32 *)menu_list_pos_buf;
f32 item_menu_angle = -2.99f;
f32 soul_pot_x = -300.0f;
