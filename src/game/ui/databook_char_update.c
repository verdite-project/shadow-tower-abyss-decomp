#include "game/ui.h"
#include "game/core.h"
#include "game/mdl.h"
#include "game/ui_types.h"
#include "game/save.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "game/item.h"
#include "game/player.h"
#include "game/sound.h"
#include "game/input_port.h"

#ifdef __clang__
/* Retail passes arguments its format strings do not use. */
#pragma clang diagnostic ignored "-Wformat-extra-args"
#endif

static void DbChar_Update(MenuEvent *ev);

s32 dbchar_cursor[4];
UiElem dbchar_window;
s32 dbchar_ids[128];
s32 dbchar_count;
s32 dbchar_hp;
u32 dbchar_killed_percent;

void DbCharProc_DrawInfo(UiSpriteDraw *spr, s32 pane, u32 mode, s32 arg) {
    Mtx2 xform = dbchar_info_identity;
    char buf[256] = { 0 };
    UiColor color;
    UiSprite *sprite;
    ItemDefinition *def;

    if (mode < 300) {
        xform.x = spr->x;
        xform.y = spr->y;
        if (mode == 0) {
            spr->color.b[2] = spr->color.b[1] = spr->color.b[0] = 0x40;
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

    if (mode == 501) {
        color.w = 0x80808080;
        sprintf(buf, "%d \201\223", dbchar_killed_percent); /* %d ％ */
        Text_Draw(spr->left, spr->top, buf, TEXT_ALIGN_RIGHT, color, 0.9f);
    }

    if (mode == 1000) {
        color.w = 0x80808080;
        if (dbchar_hp != 0) {
            sprintf(buf, "HP %d", dbchar_hp);
        } else {
            sprintf(buf, "HP ----", dbchar_hp);
        }

        Text_Draw(spr->left, spr->top, buf, TEXT_ALIGN_LEFT, color, 0.9f);
    }

    switch (mode) {
    case 300:
        sprite = &MenuLayout_GetGroups(LAYOUT_RES)[10].sprites[pane + 15];
        color.w = 0x30808080;
        xform.x = spr->left;
        xform.y = spr->top;
        Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &color, &xform, mode);
        break;
    case 301:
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
        case 10001:
            dbchar_window.x = spr->left;
            dbchar_window.y = spr->top;
            dbchar_window.scale_x = 1.25f;
            dbchar_window.color.w = 0x80FFFFFF;
            dbchar_window.scale_y = 1.25f;
            Ui_DrawImage(&dbchar_window);
            break;
        }

        break;
    case 1:
        switch (mode) {
        case 303:
            color.w = 0x80808080;
            if (arg > 0) {
                sprintf(buf, "%3d", Inventory_GetEntry(arg)->durability);
                if (Item_GetCategory(arg) == ITEM_CATEGORY_CONSUMABLE) {
                    strcpy(buf, "---");
                } else if (Item_GetCategory(arg) == ITEM_CATEGORY_ARMOUR) {
                    u16 type = Item_GetTable()[arg].type;

                    switch (type) {
                    case 5:
                    case 6:
                        strcpy(buf, "---");
                        break;
                    }
                }
            } else {
                strcpy(buf, "---");
            }

            Text_Draw(spr->left, spr->top, buf, TEXT_ALIGN_RIGHT, color, 0.9f);
            break;
        }

        break;
    case 2:
        switch (mode) {
        case 302:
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

void DbChar_UpdateWrap(MenuEvent *ev) {
    DbChar_Update(ev);
}

static void DbChar_Update(MenuEvent *ev) {
    UiAnimDraw draw;
    UiAnimList list;
    TextTable *count_table;
    TextEntry *count_entry;
    u32 count_i;
    s32 killed;
    u32 total;
    u32 i;
    TextTable *table;
    TextEntry *entry;
    s32 cur;
    s32 next;

    switch (ev->event) {
    case MENU_EV_ENTER:
        dbchar_cursor[0] = 0;
        table = DbChar_GetTable();
        dbchar_count = 0;
        entry = table->entries;
        for (i = 0; i < table->hdr.count; i++, entry++) {
            if (Bestiary_WasKilled(entry->id)) {
                dbchar_ids[dbchar_count] = entry->id;
            } else {
                dbchar_ids[dbchar_count] = -1;
            }

            dbchar_count++;
        }

        count_table = DbChar_GetTable();
        if (count_table == 0) {
            break;
        }

        killed = 0;
        total = 0;
        count_entry = count_table->entries;
        for (count_i = 0; count_i < count_table->hdr.count; count_i++, count_entry++) {
            if (Bestiary_WasKilled(count_entry->id)) {
                killed++;
            }

            total++;
        }

        dbchar_killed_percent = (u32)(killed * 100) / total;
        draw = dbchar_list_draw;
        list.keys = dbchar_ids;
        list.lookup = (void *(*)(s32))DbChar_GetListName;
        list.pos = -3.0f;
        list.place = DbCharProc_Place;
        list.elem_of = 0;
        list.step = 0;
        list.count = dbchar_count;
        UiAnim_Set(UI_ANIM_LIST, &draw, &list);
        UiAnim_SetVisible(UI_ANIM_LIST, 1, 0);
        UiAnim_SetTarget(UI_ANIM_LIST, 1, dbchar_cursor[0]);
        break;
    case MENU_EV_IDLE:
        cur = dbchar_cursor[0];
        next = cur;
        if (ev->buttons & PAD_CROSS) {
            Snd_PlaySe(SE_MENU_SWITCH, ev->se_volume);
            ev->menu = MENU_DATABOOK;
            ev->buttons = 0;
            ev->event = MENU_EV_LEAVE;
            UiAnim_SetVisible(UI_ANIM_LIST, 0, 1);

            return;
        }

        if (ev->buttons & PAD_UP) {
            next = cur - 1;
        } else if (ev->buttons & PAD_DOWN) {
            next = cur + 1;
        }

        if (dbchar_count != 0) {
            next = (next + dbchar_count) % dbchar_count;
        }

        if (UiAnim_SetTarget(UI_ANIM_LIST, 0, cur)) {
            if (dbchar_cursor[0] != next) {
                Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
            }

            dbchar_cursor[0] = next;
        }

        break;
    }

    Ui_LoadCharImage(dbchar_ids[dbchar_cursor[0]]);
}

UiAnimKey dbchar_list_keys[] = { { -3.0f, 4006 }, { -2.0f, 4005 }, { -1.0f, 4004 }, { 0.0f, 4003 },
    { 1.0f, 4002 }, { 2.0f, 4001 }, { 3.0f, 4000 }, { 0.0f, 0 } };

UiAnimDraw dbchar_list_draw = { 0, 5, 0, dbchar_list_keys, 7, -3.0f, 0, 0 };
Mtx2 dbchar_info_identity = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
