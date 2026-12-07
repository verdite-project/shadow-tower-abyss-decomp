#include "game/ui.h"
#include "game/sound.h"
#include "game/map.h"
#include "game/input_port.h"

static void Databook_Update(MenuEvent *ev);
static void DatabookProc_PlaceTab(s32 row, UiAnimDraw *draw, UiAnimList *list);

const char db_empty_text[] = { 0, 0, 0, 0, 0, 0, 0, 0 };

UiAnimKey databook_tab_keys[] = { { -3.0f, 4006 }, { -2.0f, 4005 }, { -1.0f, 4004 }, { 0.0f, 4003 },
    { 1.0f, 4002 }, { 2.0f, 4001 }, { 3.0f, 4000 }, { 0.0f, 0 } };

UiAnimDraw databook_tab_draw = { 0, 5, 0, databook_tab_keys, 7, -3.0f, 0, 0 };
s32 databook_tab_ids[] = { 0, 1, 2, 0 };
MsgTable **help_txm;
ItemList *item_menu_lists;
ItemList **itemmenu_tbl;
s16 *item_sort_order;
s16 **itemsort_tbl;
DbMapStat **dbmap_sta;
DbCharTable **dbchar_sta;
TextTable **dbchar_txm;
TextTable **dbitem_txm;
TextTable **dbmap_txm;
/* volatile: retail reads it from memory each time it is named, in source order. */
MemPool *volatile databook_pool;
s32 databook_tab;

static inline const char *Msg_GetTextInline(s32 id) {
    u32 i;
    MsgEntry *entry;
    MsgTable *table;

    table = *help_txm;
    if (table == NULL) {
        return NULL;
    }

    for (entry = table->entries, i = 0; i < table->hdr.count; i++, entry++) {
        if (entry->id == id) {
            return (const char *)table + entry->text;
        }
    }

    return NULL;
}

static inline TextTable *DbMap_GetTableInline(void) {
    if (dbmap_txm != NULL) {
        return *dbmap_txm;
    }

    return NULL;
}

static inline TextTable *DbChar_GetTableInline(void) {
    if (dbchar_txm != NULL) {
        return *dbchar_txm;
    }

    return NULL;
}

static inline char *DbTable_GetNameInline(TextTable *table, s32 id) {
    TextEntry *entry;
    u32 i;

    if (table == NULL) {
        return (char *)db_empty_text;
    }

    entry = table->entries;
    for (i = 0; i < table->hdr.count; i++, entry++) {
        if (entry->id == id) {
            return (char *)table + entry->name;
        }
    }

    return (char *)db_empty_text;
}

static inline char *DbTable_GetTextInline(TextTable *table, s32 id) {
    TextEntry *entry;
    u32 i;

    if (table == NULL) {
        return (char *)db_empty_text;
    }

    entry = table->entries;
    for (i = 0; i < table->hdr.count; i++, entry++) {
        if (entry->id == id) {
            return (char *)table + entry->text;
        }
    }

    return (char *)db_empty_text;
}

void Databook_Draw(MenuEvent *ev) {
    UiColor color;

    Menu_ShowSwingLists(MENU_SWING_BOTTOM_RIGHT);
    if (ev->menu == MENU_DATABOOK) {
        databook_angle = Approachf(databook_angle, -0.02f, 3.5f);
    } else {
        databook_angle = Approachf(databook_angle, -2.99f, 3.5f);
    }

    if (!(databook_angle <= -2.99f)) {
        color.w = 0x80FFFFFF;
        if (databook_tab >= 0) {
            Text_Draw(622.0f, 17.0f, Msg_GetTextInline(databook_tab + MSG_DATABOOK_HELP),
                    TEXT_ALIGN_RIGHT, color, 1.0f);
        }

        UiAnim_UpdateAll();
    }

    Menu_DrawFrame(databook_angle, 1, 3, databook_tab);
}

void Databook_UpdateWrap(MenuEvent *ev) {
    Databook_Update(ev);
}

const char *databook_tab_names[4] = { "MAP", "CREATURE", "ITEM" };

static const char *Databook_GetTab(s32 tab) {
    if (tab < 0 || tab > 3) {
        return NULL;
    }

    return databook_tab_names[tab];
}

static void Databook_Update(MenuEvent *ev) {
    UiAnimDraw draw;
    UiAnimList list;
    s32 cur;
    s32 next;
    TextTable *table;
    u32 area;

    if (ev->event == MENU_EV_ENTER) {
        area = player_area_id / 10;
        table = DbMap_GetTableInline();
        if (table != NULL) {
            databook_area_name = DbTable_GetNameInline(table, area);
            databook_area_text = DbTable_GetTextInline(table, area);
            databook_tab = 0;
            draw = databook_tab_draw;
            list.keys = databook_tab_ids;
            list.count = 3;
            list.lookup = (void *(*)(s32))Databook_GetTab;
            list.pos = -3.0f;
            list.place = DatabookProc_PlaceTab;
            list.elem_of = 0;
            list.step = 0;
            UiAnim_Set(UI_ANIM_DATABOOK, &draw, &list);
            UiAnim_SetVisible(UI_ANIM_DATABOOK, 1, 1);
            UiAnim_SetTarget(UI_ANIM_DATABOOK, 1, databook_tab);
        }
    }

    if (ev->event == MENU_EV_IDLE) {
        cur = databook_tab;
        next = cur;
        if (ev->buttons & PAD_CIRCLE) {
            UiAnim_SetVisible(UI_ANIM_DATABOOK, 0, 1);
            ev->buttons &= ~PAD_CIRCLE;
            ev->menu = databook_tab_menus[cur];
            ev->buttons = 0;
            ev->event = MENU_EV_SWITCH;
            Snd_PlaySe(SE_MENU_SWITCH, ev->se_volume);
        } else if (ev->buttons & PAD_CROSS) {
            UiAnim_SetVisible(UI_ANIM_DATABOOK, 0, 1);
            ev->menu = MENU_STATUS;
            ev->buttons = 0;
            ev->event = MENU_EV_SWITCH;
            Snd_PlaySe(SE_MENU_SWITCH, ev->se_volume);
        } else {
            if (ev->buttons & PAD_UP) {
                next = cur - 1;
            } else if (ev->buttons & PAD_DOWN) {
                next = cur + 1;
            }

            next = (next + 3) % 3;
            if (UiAnim_SetTarget(UI_ANIM_DATABOOK, 0, cur)) {
                if (next != databook_tab) {
                    Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
                }

                databook_tab = next;
            }
        }
    }
}

DbCharEntry *DbChar_Find(s32 id) {
    DbCharTable *table;
    DbCharEntry *entry;
    u32 i;

    if (!dbchar_sta) {
        return NULL;
    }

    table = *dbchar_sta;
    entry = table->entries;
    for (i = 0; i < table->hdr.count; i++, entry++) {
        if (entry->id == id) {
            return entry;
        }
    }

    return NULL;
}

char *DbTable_GetText(TextTable *table, s32 id) {
    return DbTable_GetTextInline(table, id);
}

char *DbTable_GetName(TextTable *table, s32 id) {
    return DbTable_GetNameInline(table, id);
}

TextTable *DbItem_GetTable(void) {
    if (dbitem_txm != NULL) {
        return *dbitem_txm;
    }

    return NULL;
}

TextTable *DbChar_GetTable(void) {
    return DbChar_GetTableInline();
}

TextTable *DbMap_GetTable(void) {
    return DbMap_GetTableInline();
}

char *DbChar_GetText(s32 creature) {
    return DbTable_GetTextInline(DbChar_GetTableInline(), creature);
}

char *DbChar_GetName(s32 creature) {
    return DbTable_GetNameInline(DbChar_GetTableInline(), creature);
}

s32 DbMap_GetEnemyCount(s32 area) {
    s32 i;
    DbMapStat *base = *dbmap_sta;
    DbMapStat *entry = base;

    for (i = 0; i < 24; i++, entry++) {
        if (area == entry->id) {
            return base[i].total;
        }
    }

    return -1;
}

char *DbMap_GetText(s32 area) {
    return DbTable_GetTextInline(DbMap_GetTableInline(), area);
}

char *DbMap_GetLocationName(s32 area) {
    return DbTable_GetNameInline(DbMap_GetTableInline(), area);
}

const char *Msg_GetText(s32 id) {
    return Msg_GetTextInline(id);
}

s32 ItemSort_GetEntry(s32 list, s32 *pos) {
    s32 idx = *pos;

    if (idx < 0) {
        idx = item_menu_lists[list].count - 1;
    }

    if (idx > item_menu_lists[list].count - 1) {
        idx = 0;
    }

    *pos = idx;

    return item_menu_lists[list].items[idx];
}

s32 ItemSort_GetItem(s32 idx) {
    return item_sort_order[idx];
}

void Databook_LoadRes(MemPool *pool) {
    u32 size;

    databook_pool = pool;
    if (dbmap_txm == NULL) {
        Arc_LoadFile(File_HashName("menu/dbmap.txm"), databook_pool, &dbmap_txm, &size);
    }

    if (dbchar_txm == NULL) {
        Arc_LoadFile(File_HashName("menu/dbchar.txm"), databook_pool, &dbchar_txm, &size);
    }

    if (dbitem_txm == NULL) {
        Arc_LoadFile(File_HashName("menu/dbitem.txm"), databook_pool, &dbitem_txm, &size);
    }

    if (help_txm == NULL) {
        Arc_LoadFile(File_HashName("menu/help.txm"), databook_pool, &help_txm, &size);
    }

    if (dbchar_sta == NULL) {
        Arc_LoadFile(File_HashName("menu/dbchar.sta"), databook_pool, &dbchar_sta, &size);
    }

    if (dbmap_sta == NULL) {
        Arc_LoadFile(File_HashName("menu/dbmap.sta"), databook_pool, &dbmap_sta, &size);
    }

    if (itemsort_tbl == NULL) {
        Arc_LoadFile(File_HashName("menu/itemsort.tbl"), databook_pool, &itemsort_tbl, &size);
        item_sort_order = *itemsort_tbl;
    }

    if (itemmenu_tbl == NULL) {
        Arc_LoadFile(File_HashName("menu/itemmenu.tbl"), databook_pool, &itemmenu_tbl, &size);
        item_menu_lists = *itemmenu_tbl;
    }
}

static void DatabookProc_PlaceTab(s32 row, UiAnimDraw *draw, UiAnimList *list) {
    UiAnim *anim;
    f32 t;

    UiAnim_Get(UI_ANIM_DATABOOK, &anim);
    if (row >= databook_tab - 3 && row <= databook_tab + 3) {
        t = list->pos - (f32)row;
        databook_tab_pos[row] = t;
        draw->t = t;

        return;
    }

    databook_tab_pos[row] = -5.0f;
    draw->t = -5.0f;
}

u8 databook_tab_menus[] = { MENU_DB_MAP, MENU_DB_CHAR, MENU_DB_ITEM, 0 };
f32 *databook_tab_pos = (f32 *)menu_list_pos_buf;
char *databook_area_name = (char *)db_empty_text;
char *databook_area_text = (char *)db_empty_text;
f32 databook_angle = -2.99f;
