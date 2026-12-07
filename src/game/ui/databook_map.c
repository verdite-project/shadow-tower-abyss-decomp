#include "game/item.h"
#include "game/player.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/math.h"
#include "game/sound.h"
#include "game/map.h"
#include "game/input_port.h"
#include "game/item_id.h"

#ifdef __clang__
/* Retail passes arguments its format strings do not use. */
#pragma clang diagnostic ignored "-Wformat-extra-args"
#endif

static void DbMap_DrawRing(s32 area, f32 angle);
static void DbMapProc_DrawInfo(UiSpriteDraw *spr, s32 elem_id, u32 mode);
static void DbMap_Update(MenuEvent *ev);
static void DbMap_SetupList(void);
static char *DbMap_GetListName(s32 area);
static void DbMap_BuildList(void);
static void DbMapProc_Place(s32 row, UiAnimDraw *draw, UiAnimList *list);

DbMapPage dbmap_page;
UiElem dbmap_window;
char dbmap_name_buf[256];
s32 dbmap_areas[200];
s32 dbmap_count;
u32 dbmap_visited_percent;

void DbItem_SetupList(void) {
    UiAnimDraw draw;
    UiAnimList list;
    TextTable *table;
    TextEntry *entry;
    u32 i;
    s32 found;
    u32 total;

    table = DbItem_GetTable();
    if (table != 0) {
        found = 0;
        total = 0;
        entry = table->entries;
        for (i = 0; i < table->hdr.count; i++, entry++) {
            if (entry->id >= 100) {
                if (Save_TestItemBit(entry->id) != 0) {
                    found++;
                }

                total++;
            }
        }

        dbitem_found_percent = (u32)(found * 100) / total;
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
}

char *DbItem_GetListName(s32 item) {
    if (item < 0) {
        return "\201H\201H\201H\201H"; /* ？？？？ */
    }

    if (Save_TestItemBit(item)) {
        return DbItem_GetName(item);
    }

    return "\201H\201H\201H\201H"; /* ？？？？ */
}

void DbItem_BuildList(s32 category) {
    s32 found;
    ItemDefinition *def;
    s32 i;
    ItemDefinition *items;
    s32 item;

    items = Item_GetTable();
    dbitem_count = 0;
    memset(dbitem_ids, -1, sizeof(*dbitem_ids));
    for (i = 100; i < ITEM_MAX; i++) {
        Inventory_GetEntry(ItemSort_GetItem(i));
        def = &items[ItemSort_GetItem(i)];
        if (def->weight > 0 && (category >= 2 || def->category == ITEM_CATEGORY_WEAPON)) {
            if (category < 2 || category >= 9 ||
                    (def->category == ITEM_CATEGORY_ARMOUR && def->type == category - 2)) {
                item = ItemSort_GetItem(i);
                if (item < 0) {
                    found = 0;
                } else {
                    found = Save_TestItemBit(item);
                }

                if (found != 0) {
                    dbitem_ids[dbitem_count] = item;
                } else {
                    dbitem_ids[dbitem_count] = -1;
                }

                dbitem_count++;
            }
        }
    }
}

void DbItemProc_Place(s32 row, UiAnimDraw *draw, UiAnimList *list) {
    UiAnim *anim;

    UiAnim_Get(UI_ANIM_LIST, &anim);
    draw->t = (f32)(list->pos - (f32)row);
}

void DbMap_Draw(MenuEvent *ev) {
    UiColor color;
    s32 area;

    area = dbmap_areas[dbmap_page.cursor];
    Menu_ShowSwingLists(MENU_SWING_TOP_RIGHT | MENU_SWING_BOTTOM_RIGHT | MENU_SWING_LEFT);
    if (ev->menu == MENU_DB_MAP) {
        dbmap_angle = Approachf(dbmap_angle, -0.02f, 3.5f);
    } else {
        dbmap_angle = Approachf(dbmap_angle, -2.99f, 3.5f);
    }

    if (!(dbmap_angle <= -2.99f)) {
        DbMap_DrawRing(area, dbmap_angle);
    }

    if (area >= 0) {
        char *text = DbMap_GetText(area);

        color.w = 0x80FFFFFF;
        Text_Draw(622.0f, 17.0f, text, TEXT_ALIGN_RIGHT, color, 1.0f);
    }

    UiAnim_UpdateAll();
    Menu_DrawFrame(dbmap_angle, 1, dbmap_count, dbmap_page.cursor);
}

static void DbMap_DrawRing(s32 area, f32 angle) {
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;
    UiElem elem;
    Vec2 pos;
    f32 dist, rot, dir, dx, dy;

    list = MenuLayout_Get(LAYOUT_MAIN)->lists[7];
    groups = MenuLayout_GetGroups(LAYOUT_MAIN);
    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
    for (i = 0; i < list->count; i++) {
        elem = list->elems[i];
        {
            Vec2 center = { 0 };

            if (elem.id == 100 || elem.id == 200) {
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
        Ui_DrawList(&elem, &groups[list->elems[i].group], (UiDrawProc *)DbMapProc_DrawInfo, area);
    }
}

static inline s32 DbMap_AnyVisitedInline(u32 area) {
    u32 i;

    for (i = 0; (s32)i < 10; i++) {
        if (!(MapState_IsVisited(area * 10 + i) != 0) == 0) {
            return 1;
        }
    }

    return 0;
}

static void DbMapProc_DrawInfo(UiSpriteDraw *spr, s32 elem_id, u32 mode) {
    Mtx2 xform;
    UiColor color;
    s32 map_id;
    s32 area;
    f32 percent;
    u32 kills;
    UiSprite *sprite;

    xform = dbmap_info_identity;
    map_id = dbmap_areas[dbmap_page.cursor] * 10;
    {
        char buf[256] = { 0 };

        if (mode < 300) {
            if (PlayerData_Get()->summary.new_game_plus == 0 && elem_id == 200) {
                return;
            }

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

        if (mode == 501) {
            color.w = 0x80808080;
            sprintf(buf, "%d \201\223", dbmap_visited_percent); /* %d ％ */
            Text_Draw(spr->left, spr->top, buf, TEXT_ALIGN_RIGHT, color, 0.9f);
        }

        if (elem_id == 100) {
            if (mode == 400) {
                color.w = 0x80808080;
                strcpy(buf, "\201@\201@\223G\237r\226\305\227\246"); /* 敵殲滅率 */
                Text_Draw(spr->left, spr->top, buf, TEXT_ALIGN_LEFT, color, 0.9f);
            }

            if (mode == 401) {
                color.w = 0x80808080;
                if (map_id < 0) {
                    strcpy(dbmap_name_buf, "  \201H\201H\201H\201H"); /* ？？？？ */
                    strcpy(buf, "  \201H\201H\201H\201H"); /* ？？？？ */
                } else {
                    area = map_id / 10;
                    if (DbMap_AnyVisitedInline(map_id / 10)) {
                        kills = MapState_GetKills(area * 10);
                        percent = 100.0f * (u2f(kills) / (f32)DbMap_GetEnemyCount(area));
                        if (DbMap_GetEnemyCount(area) == 0) {
                            sprintf(buf, "--- \201\223", (s32)percent); /* --- ％ */
                        } else {
                            sprintf(buf, "%3d \201\223", (s32)percent); /* %3d ％ */
                        }
                    } else {
                        strcpy(buf, "  \201H\201H\201H\201H"); /* ？？？？ */
                    }
                }

                Text_Draw(spr->left, spr->top, buf, TEXT_ALIGN_LEFT, color, 0.9f);
            }
        }

        if (PlayerData_Get()->summary.new_game_plus != 0 && elem_id == 200) {
            if (mode == 400) {
                color.w = 0x80808080;
                strcpy(buf, "\201@\215\305\215\202\237r\226\305\227\246"); /* 最高殲滅率 */
                Text_Draw(spr->left, spr->top, buf, TEXT_ALIGN_LEFT, color, 0.9f);
            }

            if (mode == 401) {
                color.w = 0x80808080;
                if (map_id < 0) {
                    strcpy(dbmap_name_buf, "  \201H\201H\201H\201H"); /* ？？？？ */
                    strcpy(buf, "  \201H\201H\201H\201H"); /* ？？？？ */
                } else {
                    area = map_id / 10;
                    if (DbMap_AnyVisitedInline(map_id / 10)) {
                        kills = MapState_GetBestKills(area * 10);
                        percent = 100.0f * (u2f(kills) / (f32)DbMap_GetEnemyCount(area));
                        if (DbMap_GetEnemyCount(area) == 0) {
                            sprintf(buf, " --- \201\223", (s32)percent); /* --- ％ */
                        } else {
                            sprintf(buf, " %3d \201\223", (s32)percent); /* %3d ％ */
                        }
                    } else {
                        strcpy(buf, "  \201H\201H\201H\201H"); /* ？？？？ */
                    }
                }

                Text_Draw(spr->left, spr->top, buf, TEXT_ALIGN_LEFT, color, 0.9f);
            }
        }

        if (mode == 10001) {
            dbmap_window.x = spr->left;
            dbmap_window.y = spr->top;
            dbmap_window.scale_x = 1.25f;
            dbmap_window.color.w = 0x80FFFFFF;
            dbmap_window.scale_y = 1.25f;
            Ui_DrawImage(&dbmap_window);
        }
    }
}

void DbMap_UpdateWrap(MenuEvent *ev) {
    DbMap_Update(ev);
}

static void DbMap_Update(MenuEvent *ev) {
    s32 next;
    s32 cur;

    switch (ev->event) {
    case MENU_EV_ENTER:
        dbmap_page.cursor = 0;
        DbMap_BuildList();
        DbMap_SetupList();
        break;
    case MENU_EV_IDLE:
        cur = dbmap_page.cursor;
        next = cur;
        if (ev->buttons & PAD_CROSS) {
            UiProc_SetMarkedKeys(-2, -2);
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

        if (dbmap_count != 0) {
            next = (next + dbmap_count) % dbmap_count;
        }

        if (UiAnim_SetTarget(UI_ANIM_LIST, 0, cur)) {
            if (dbmap_page.cursor != next) {
                Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
            }

            dbmap_page.cursor = next;
        } else {
            dbmap_page.unk_8 = 10.0f;
        }

        break;
    }

    Ui_LoadAreaImage(dbmap_areas[dbmap_page.cursor] * 10);
}

static void DbMap_SetupList(void) {
    UiAnimDraw draw;
    UiAnimList list;
    TextTable *table;
    u32 i;
    u32 j;
    s32 visited;
    s32 found;

    UiProc_SetMarkedKeys(player_area_id / 10, -2);
    table = DbMap_GetTable();
    if (table != NULL) {
        visited = 0;
        for (i = 1; i < table->hdr.count + 1; i++) {
            found = 0;
            for (j = 0; j < 10; j++) {
                if (MapState_IsVisited(j + i * 10)) {
                    found = 1;
                }
            }

            if (found) {
                visited++;
            }
        }

        dbmap_visited_percent = (u32)(visited * 100) / table->hdr.count;
        draw = dbmap_list_draw;
        list.keys = dbmap_areas;
        list.lookup = (void *(*)(s32))DbMap_GetListName;
        list.pos = -3.0f;
        list.place = DbMapProc_Place;
        list.elem_of = 0;
        list.step = 0;
        list.count = dbmap_count;
        UiAnim_Set(UI_ANIM_LIST, &draw, &list);
        UiAnim_SetVisible(UI_ANIM_LIST, 1, 1);
        UiAnim_SetTarget(UI_ANIM_LIST, 1, dbmap_page.cursor);
    }
}

static char *DbMap_GetListName(s32 area) {
    s32 i;
    s32 found;
    s32 map_id;

    if (area < 0) {
        return "  \201H\201H\201H\201H"; /* ？？？？ */
    }

    found = 0;
    for (i = 0, map_id = area * 10; i < 10; i++, map_id++) {
        if (MapState_IsVisited(map_id)) {
            found = 1;
        }
    }

    if (found) {
        sprintf(dbmap_name_buf, "%s", DbMap_GetLocationName(area));

        return dbmap_name_buf;
    }

    return "  \201H\201H\201H\201H"; /* ？？？？ */
}

static void DbMap_BuildList(void) {
    TextTable *table;
    u32 i;
    u32 j;
    s32 found;

    table = DbMap_GetTable();
    if (table != NULL) {
        dbmap_count = 0;
        for (i = 1; i < table->hdr.count + 1; i++) {
            found = 0;
            for (j = 0; j < 10; j++) {
                if (MapState_IsVisited(i * 10 + j) != 0) {
                    found = 1;
                }
            }

            if (found != 0) {
                dbmap_areas[dbmap_count] = i;
            } else {
                dbmap_areas[dbmap_count] = -1;
            }

            dbmap_count++;
        }
    }
}

static void DbMapProc_Place(s32 row, UiAnimDraw *draw, UiAnimList *list) {
    UiAnim *anim;

    UiAnim_Get(UI_ANIM_LIST, &anim);
    draw->t = (f32)(list->pos - (f32)row);
}

UiAnimKey dbitem_list_keys[] = { { -3.0f, 4006 }, { -2.0f, 4005 }, { -1.0f, 4004 }, { 0.0f, 4003 },
    { 1.0f, 4002 }, { 2.0f, 4001 }, { 3.0f, 4000 }, { 0.0f, 0 } };

UiAnimDraw dbitem_list_draw = { 0, 5, 0, dbitem_list_keys, 7, -3.0f, 0, 0 };
f32 dbmap_angle = -2.99f;
Mtx2 dbitem_info_identity = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };

UiAnimKey dbmap_list_keys[] = { { -3.0f, 4006 }, { -2.0f, 4005 }, { -1.0f, 4004 }, { 0.0f, 4003 },
    { 1.0f, 4002 }, { 2.0f, 4001 }, { 3.0f, 4000 }, { 0.0f, 0 } };

UiAnimDraw dbmap_list_draw = { 0, 5, 0, dbmap_list_keys, 7, -3.0f, 0, 0 };
Mtx2 dbmap_info_identity = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
