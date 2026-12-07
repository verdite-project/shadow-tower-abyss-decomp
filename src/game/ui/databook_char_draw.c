#include "game/ui.h"
#include "game/save.h"
#include "sdk/string.h"
#include "sdk/math.h"

static void DbChar_DrawStats(f32 angle);
static void DbChar_DrawRing(s32 creature, f32 angle);

void DbChar_Draw(MenuEvent *ev) {
    UiColor color;
    char *text;
    s32 creature;

    creature = dbchar_ids[dbchar_cursor[0]];
    Menu_ShowSwingLists(MENU_SWING_TOP_RIGHT | MENU_SWING_BOTTOM_RIGHT | MENU_SWING_LEFT);
    if (ev->menu == MENU_DB_CHAR) {
        dbchar_angle = Approachf(dbchar_angle, -0.02f, 3.5f);
    } else {
        dbchar_angle = Approachf(dbchar_angle, -2.99f, 3.5f);
    }

    UiAnim_UpdateAll();
    if (!(dbchar_angle <= -2.99f)) {
        DbChar_DrawRing(creature, dbchar_angle);
        DbChar_DrawStats(dbchar_angle);
    }

    text = (char *)DbChar_GetText(creature);
    color.w = 0x80FFFFFF;
    if (Bestiary_WasKilled(creature)) {
        Text_Draw(622.0f, 17.0f, text, TEXT_ALIGN_RIGHT, color, 1.0f);
    }
}

static void DbChar_DrawStats(f32 angle) {
    u16 stats[8];
    u16 damage[8];
    u16 stats_diff[8];
    u16 damage_diff[8];
    DbCharEntry *entry;
    s32 creature;

    creature = dbchar_ids[dbchar_cursor[0]];
    entry = DbChar_Find(creature);
    DbChar_CalcStatBars(stats, damage, stats_diff, damage_diff, entry);
    if (Bestiary_WasKilled(creature)) {
        Menu_DrawStatRing(angle, stats, damage, stats_diff, damage_diff);
        dbchar_hp = entry->hp;
    } else {
        memset(stats, -1, sizeof(stats));
        memset(damage, -1, sizeof(damage));
        Menu_DrawStatRing(angle, stats, damage, 0, 0);
        dbchar_hp = 0;
    }

    Menu_DrawFrame(angle, 1, dbchar_count, dbchar_cursor[0]);
}

static void DbChar_DrawRing(s32 creature, f32 angle) {
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;
    UiElem elem;
    Vec2 pos;
    f32 dist, rot, dir, dx, dy;

    list = MenuLayout_Get(LAYOUT_MAIN)->lists[9];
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
                dir = Vec2_Angle((f32 *)(&pos), (f32 *)(&center));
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
                dir = Vec2_Angle((f32 *)(&pos), (f32 *)(&center));
                rot = dir + angle;
                elem.x = 735.0f + dist * sinf(rot);
                elem.y = 129.0f + dist * cosf(rot);
            }
        }
        Ui_DrawList(&elem, &groups[list->elems[i].group], DbCharProc_DrawInfo, creature);
    }
}

f32 dbchar_angle = -2.99f;
