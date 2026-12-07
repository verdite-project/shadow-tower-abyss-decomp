#include "game/core.h"
#include "game/mdl.h"
#include "game/ui_types.h"
#include "game/ui.h"
#include "game/math.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/math.h"
#include "game/item.h"
#include "game/player.h"
#include "game/save.h"
#include "game/sound.h"
#include "game/input_port.h"

DbItemPage dbitem_page;
UiElem dbitem_window;
f32 dbitem_label_delay;
f32 dbitem_label_slide;
s32 dbitem_count;
s32 dbitem_tab;
s32 dbitem_found_percent;

char *DbChar_GetListName(s32 creature) {
    if (creature < 0) {
        return "\201H\201H\201H\201H"; /* ？？？？ */
    }

    if (Bestiary_WasKilled(creature)) {
        return DbChar_GetName(creature);
    }

    return "\201H\201H\201H\201H"; /* ？？？？ */
}

void DbCharProc_Place(s32 row, UiAnimDraw *draw, UiAnimList *list) {
    UiAnim *anim;

    UiAnim_Get(UI_ANIM_LIST, &anim);
    draw->t = (f32)(list->pos - (f32)row);
}

void DbChar_CalcStatBars(
        u16 *stats, u16 *damage, u16 *stats_diff, u16 *damage_diff, DbCharEntry *entry) {
    memset(damage, 0, 0x10);
    memset(stats, 0, 0x10);
    memset(damage_diff, 0, 0x10);
    memset(stats_diff, 0, 0x10);
    if (entry != NULL) {
        stats[0] = entry->stats[0];
        stats[1] = entry->stats[1];
        stats[2] = entry->stats[2];
        stats[3] = entry->stats[3];
        stats[4] = entry->stats[4];
        stats[5] = entry->stats[5];
        stats[6] = entry->stats[6];
        stats[7] = entry->stats[7];
        damage[0] = entry->damage[0];
        damage[1] = entry->damage[1];
        damage[2] = entry->damage[2];
        damage[3] = entry->damage[3];
        damage[4] = entry->damage[4];
        damage[5] = entry->damage[5];
    }
}

void DbItem_Draw(MenuEvent *ev) {
    UiColor color;
    char *text;

    Menu_ShowSwingLists(MENU_SWING_TOP_RIGHT | MENU_SWING_BOTTOM_RIGHT | MENU_SWING_LEFT);
    if (ev->menu == MENU_DB_ITEM) {
        dbitem_angle = Approachf(dbitem_angle, -0.02f, 3.5f);
    } else {
        dbitem_angle = Approachf(dbitem_angle, -2.99f, 3.5f);
    }

    text = DbItem_GetText(dbitem_ids[dbitem_page.cursor]);
    color.w = 0x80FFFFFF;
    color.b[3] = dbitem_page.alpha;
    Text_Draw(622.0f, 17.0f, text, TEXT_ALIGN_RIGHT, color, 1.0f);
    UiAnim_UpdateAll();
    if (!(dbitem_angle <= -2.99f)) {
        DbItem_DrawRing(dbitem_ids[dbitem_page.cursor], dbitem_angle);
        DbItem_DrawStats(dbitem_angle);
    }
}

static void DbItemProc_DrawInfo(UiSpriteDraw *spr, s32 pane, u32 mode, s32 arg);

void DbItem_DrawStats(f32 angle) {
    u16 stats[8];
    u16 damage[8];
    u16 stats_diff[8];
    u16 damage_diff[8];
    s32 item;
    s32 found;
    s32 list;
    f32 slide;

    Equip_CalcStatBars(stats, damage, stats_diff, damage_diff, dbitem_ids[dbitem_page.cursor]);
    item = dbitem_ids[dbitem_page.cursor];
    if (item < 0) {
        found = 0;
    } else {
        found = Save_TestItemBit(item);
    }

    if (found != 0) {
        Menu_DrawStatRing(angle, stats, damage, stats_diff, damage_diff);
    } else {
        memset(stats, -1, sizeof(stats));
        memset(damage, -1, sizeof(damage));
        Menu_DrawStatRing(angle, stats, damage, NULL, NULL);
    }

    if (dbitem_page.state == DB_ITEM_PAGE_SWITCH_LIST) {
        dbitem_label_delay = 10.0f;
    }

    if (!(dbitem_label_delay <= 0.0f)) {
        dbitem_label_delay -= 1.0f;
        dbitem_label_slide = Approachf(dbitem_label_slide, -2.99f, 3.5f);
    } else {
        dbitem_label_slide = Approachf(dbitem_label_slide, -0.02f, 3.5f);
    }

    Menu_DrawFrame(angle + dbitem_label_slide, 1, dbitem_count, dbitem_page.cursor);
    slide = angle + dbitem_label_slide;
    list = dbitem_category;
    Menu_DrawSlotLabel(slide, list == 1 ? -1 : list);
}

void DbItem_DrawRing(s32 item, f32 angle) {
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;
    UiElem elem;
    Vec2 pos;
    f32 dist, rot, dir, dx, dy;

    list = MenuLayout_Get(LAYOUT_MAIN)->lists[8];
    groups = MenuLayout_GetGroups(LAYOUT_MAIN);
    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
    for (i = 0; i < list->count; i++) {
        elem = list->elems[i];
        {
            Vec2 center = { 0 };

            if (elem.id == 100) {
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
            } else {
                center.x = 735.0f;
                center.y = 129.0f;
                pos.x = elem.x;
                pos.y = elem.y;
                dx = elem.x - 735.0f;
                dy = elem.y - 129.0f;
                dist = sqrtf(dx * dx + dy * dy);
                dir = Vec2_Angle((f32 *)&pos, (f32 *)&center);
                rot = dir + angle;
                elem.x = 735.0f + dist * sinf(rot);
                elem.y = 129.0f + dist * cosf(rot);
            }
        }
        Ui_DrawList(&elem, &groups[list->elems[i].group], DbItemProc_DrawInfo, item);
    }
}

static void DbItemProc_DrawInfo(UiSpriteDraw *spr, s32 pane, u32 mode, s32 arg) {
    s32 item = (s16)arg;
    Mtx2 xform = dbitem_info_identity;
    char buf[256] = { 0 };
    UiColor color;
    UiSprite *sprite;
    ItemDefinition *def;
    ItemDefinition *def_b;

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

    if (mode == 500) {
        sprite = &MenuLayout_GetGroups(LAYOUT_RES)[10].sprites[19];
        color.w = 0x30808080;
        xform.x = spr->left;
        xform.y = spr->top;
        Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &color, &xform, mode);
    }

    if (mode == 0x1F5) {
        color.w = 0x80808080;
        sprintf(buf, "%d \201\223", dbitem_found_percent); /* %d ％ */
        Text_Draw(spr->left, spr->top, buf, TEXT_ALIGN_RIGHT, color, 0.9f);
    }

    switch (mode) {
    case 0x12C:
        sprite = &MenuLayout_GetGroups(LAYOUT_RES)[10].sprites[pane + 15];
        color.w = 0x30808080;
        xform.x = spr->left;
        xform.y = spr->top;
        Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &color, &xform, mode);
        break;
    case 0x12D:
        sprite = &MenuLayout_GetGroups(LAYOUT_RES)[11].sprites[pane + 15];
        color.w = 0x30808080;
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
        case 0x2711:
            dbitem_window.x = spr->left;
            dbitem_window.y = spr->top;
            dbitem_window.scale_x = 1.25f;
            dbitem_window.scale_y = 1.25f;
            dbitem_window.color.w = 0x80FFFFFF;
            Ui_DrawImage(&dbitem_window);
            break;
        }

        break;
    case 1:
        switch (mode) {
        case 0x12F:
            if (arg > 0) {
                def = Item_GetTable() + arg;
                if (Item_GetCategory((s16)item) == 0) {
                    strcpy(buf, "---");
                } else if (Item_GetCategory((s16)item) == 1) {
                    def_b = Item_GetTable() + (s16)item;
                    sprintf(buf, "%d", def_b->max_durability);
                    switch (def_b->type) {
                    case 5:
                    case 6:
                        strcpy(buf, "---");
                        break;
                    }
                } else {
                    sprintf(buf, "%d", def->max_durability);
                }

                color.w = 0x80808080;
                Text_Draw(spr->left - 20.0f, spr->top - 4.0f, buf, TEXT_ALIGN_LEFT, color, 0.9f);
            }

            break;
        case 0x130:
            break;
        }

        break;
    case 2:
        switch (mode) {
        case 0x12E:
            if (arg > 0) {
                def = Item_GetTable() + arg;
                color.w = 0x80808080;
                /* The float to double conversion needs the fptodp state of config/game_cflags.txt. */
                sprintf(buf, "%3.1f", def->weight / 10.0f);
                Text_Draw(spr->left - 20.0f, spr->top - 4.0f, buf, TEXT_ALIGN_RIGHT, color, 0.9f);
            } else {
                color.w = 0x80808080;
                strcpy(buf, "---");
                Text_Draw(spr->left - 20.0f, spr->top - 4.0f, buf, TEXT_ALIGN_RIGHT, color, 0.9f);
            }

            break;
        }

        break;
    }
}

static void DbItem_UpdateList(MenuEvent *ev);

void DbItem_Update(MenuEvent *ev) {
    UiAnimDraw draw;
    UiAnimList list;

    if (!(dbitem_page.delay <= 0.0f)) {
        dbitem_page.delay -= 1.0f;
        dbitem_page.flags.f.b1 = 0;
    } else {
        switch (dbitem_page.state) {
        case DB_ITEM_PAGE_SWITCH_LIST:
            dbitem_page.cursor = 0;
            dbitem_category = dbitem_page.next_list;
            DbItem_BuildList(dbitem_category);
            draw = dbitem_list_draw;
            list.lookup = (void *(*)(s32))DbItem_GetListName;
            list.pos = -3.0f;
            list.place = DbItemProc_Place;
            list.elem_of = 0;
            list.step = 0;
            list.keys = dbitem_ids;
            list.count = dbitem_count;
            UiAnim_Set(dbitem_category, &draw, &list);
            UiAnim_SetVisible(dbitem_category, 1, 1);
            UiAnim_SetTarget(dbitem_category, 1, dbitem_page.cursor);
        }

        dbitem_page.state = DB_ITEM_PAGE_IDLE;
        dbitem_page.next_list = 0;
        dbitem_page.flags.f.b1 = 1;
        dbitem_page.alpha += 8.0f;
        if (!(dbitem_page.alpha <= 128.0f)) {
            dbitem_page.alpha = 128.0f;
        }
    }

    if (dbitem_page.flags.f.b1) {
        DbItem_UpdateList(ev);
    }
}

static void DbItem_UpdateList(MenuEvent *ev) {
    s32 cursor;

    switch (ev->event) {
    case MENU_EV_ENTER:
        dbitem_category = 6;
        dbitem_page.cursor = 0;
        dbitem_tab = 0;
        DbItem_BuildList(6);
        DbItem_SetupList();
        break;
    case MENU_EV_IDLE:
        cursor = dbitem_page.cursor;
        if (ev->buttons & PAD_CROSS) {
            Snd_PlaySe(SE_MENU_SWITCH, ev->se_volume);
            ev->menu = MENU_DATABOOK;
            ev->buttons = 0;
            ev->event = MENU_EV_LEAVE;
            UiAnim_SetVisible(dbitem_category, 0, 1);

            return;
        }

        if (ev->buttons & PAD_UP) {
            cursor--;
        } else if (ev->buttons & PAD_DOWN) {
            cursor++;
        } else if (ev->buttons & (PAD_LEFT | PAD_L1)) {
            dbitem_page.cursor = 0;
            dbitem_page.state = DB_ITEM_PAGE_SWITCH_LIST;
            dbitem_tab--;
            dbitem_page.next_list = ItemSort_GetEntry(7, &dbitem_tab);
            dbitem_page.alpha = 0;
            UiAnim_SetVisible(dbitem_category, 0, 1);
            Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
            ev->buttons = 0;
        } else if (ev->buttons & (PAD_RIGHT | PAD_R1)) {
            dbitem_page.cursor = 0;
            dbitem_page.state = DB_ITEM_PAGE_SWITCH_LIST;
            dbitem_tab++;
            dbitem_page.next_list = ItemSort_GetEntry(7, &dbitem_tab);
            dbitem_page.alpha = 0;
            UiAnim_SetVisible(dbitem_category, 0, 1);
            Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
            ev->buttons = 0;
        }

        if (dbitem_count != 0) {
            cursor = (cursor + dbitem_count) % dbitem_count;
        }

        if (UiAnim_SetTarget(dbitem_category, 0, dbitem_page.cursor) != 0) {
            if (dbitem_page.cursor != cursor) {
                Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
            }

            dbitem_page.cursor = cursor;
        }

        ev->buttons = 0;
        break;
    }

    Ui_LoadItemImage(dbitem_ids[dbitem_page.cursor]);
}

s32 dbitem_category = 6;
s32 *dbitem_ids = (s32 *)menu_list_items_buf;
f32 dbitem_angle = -2.99f;
