#include "game/item.h"
#include "game/player.h"
#include "sdk/string.h"
#include "game/sound.h"
#include "game/input_port.h"
#include "game/item_id.h"

typedef struct {
    s16 v[10];
} Ids;

UiAnimKey equip_list_keys[] = { { -3.0f, 4006 }, { -2.0f, 4005 }, { -1.0f, 4004 }, { 0.0f, 4003 },
    { 1.0f, 4002 }, { 2.0f, 4001 }, { 3.0f, 4000 }, { 0.0f, 0 } };

UiAnimDraw equip_list_draw = { 0, 5, 0, equip_list_keys, 7, -3.0f, 0, 0 };

static void Equip_DrawStatus(MenuEvent *ev, f32 fade);
static void Equip_Update(MenuEvent *ev);
static void Equip_BuildList(s32 slot);
static void EquipProc_Place(s32 i, UiAnimDraw *draw, UiAnimList *list);

EquipMenuState equip_menu;
s32 equip_worn_items[ITEM_MAX]; /* by item id: 1 when its durability is low */
f32 equip_menu_frame_timer;
f32 equip_menu_frame_offset;
s32 equip_menu_item_count;
s32 equip_menu_slot_pos;
s32 equip_menu_place_mode;

void Equip_Reset(MenuEvent *ev) {
    equip_menu.cursor = 0;
    equip_menu_slot_pos = 0;
    equip_menu_slot = 6;
}

void Equip_Draw(MenuEvent *ev) {
    Menu_ShowSwingLists(-1);
    if (ev->menu == MENU_EQUIP) {
        equip_menu_fade = Approachf(equip_menu_fade, -0.02f, 3.5f);
    } else {
        equip_menu_fade = Approachf(equip_menu_fade, -2.99f, 3.5f);
    }

    if (!equip_menu.list_open) {
        UiAnim_UpdateAll();
    }

    if (!(equip_menu_fade <= -2.99f)) {
        Equip_DrawStatus(ev, equip_menu_fade);
    }
}

static void Equip_DrawStatus(MenuEvent *ev, f32 fade) {
    s32 weight;
    s32 hp_max;
    s32 mp_max;
    s32 new_hp_max;
    s32 new_mp_max;
    StatSet stats;
    StatSet attack;
    StatSet bonus;
    StatSet damage;
    StatSet stats_diff;
    StatSet attack_diff;
    PlayerData *pd;
    PlayerData *pd2;
    ActorCtl *ctl;
    s32 item_id;
    s32 i;

    pd = PlayerData_Get();
    pd2 = PlayerData_Get();
    ctl = Player_GetCtl();
    item_id = equip_menu_items[equip_menu.cursor];
    if (equip_menu_item_count <= 0) {
        item_id = -1;
    }

    if (ev->menu == MENU_EQUIP) {
        if (equip_menu.list_open) {
            equip_menu_list_fade = Approachf(equip_menu_list_fade, -0.02f, 3.5f);
            equip_menu_slots_fade = Approachf(equip_menu_slots_fade, -2.99f, 3.5f);
        } else {
            equip_menu_list_fade = Approachf(equip_menu_list_fade, -2.99f, 3.5f);
            equip_menu_slots_fade = Approachf(equip_menu_slots_fade, -0.02f, 3.5f);
        }
    } else {
        equip_menu_list_fade -= (equip_menu_list_fade - -2.99f) / 3.5f;
        equip_menu_slots_fade -= (equip_menu_slots_fade - -2.99f) / 3.5f;
    }

    ShopMenu_DrawItemInfoRing(item_id, -1, equip_menu_list_fade);
    Menu_DrawItemDesc(equip_menu.list_open, item_id);
    Menu_DrawSlotCursorRing(equip_menu_slot, -equip_menu_slots_fade / 2.0f);
    Menu_DrawItemStatsRing(item_id, equip_menu_slots_fade);
    Menu_DrawItemImageRing((s8 *)pd->equip, -equip_menu_slots_fade / 2.0f);
    if (equip_menu.show_stats) {
        Equip_CalcStatBars(bonus.v, damage.v, stats_diff.v, attack_diff.v, item_id);
        Menu_DrawStatRing(
                fade, (u16 *)&bonus, (u16 *)&damage, (u16 *)&stats_diff, (u16 *)&attack_diff);
        Menu_SetHpMpDiff(0, 0);
    } else {
        if (Player_Exists()) {
            Player_CalcStats(stats.v, attack.v, &weight, &hp_max, &mp_max, -1, -1, 0);
        }

        if (equip_menu_item_count <= 0) {
            Player_CalcStats(
                    stats_diff.v, attack_diff.v, &weight, &new_hp_max, &new_mp_max, -1, -1, 0);
        } else {
            Player_CalcStats(stats_diff.v, attack_diff.v, &weight, &new_hp_max, &new_mp_max,
                    equip_menu_slot, item_id, 0);
        }

        for (i = 0; i < 8; i++) {
            stats_diff.v[7 - i] -= stats.v[7 - i];
            attack_diff.v[7 - i] -= attack.v[7 - i];
        }

        if (item_id == (s16)Equip_GetSlotItem(equip_menu_slot)) {
            Menu_SetHpMpDiff(0, 0);
            Menu_DrawStatRing(fade, (u16 *)&stats, (u16 *)&attack, 0, 0);
        } else {
            Menu_SetHpMpDiff(new_hp_max - hp_max, new_mp_max - mp_max);
            Menu_DrawStatRing(
                    fade, (u16 *)&stats, (u16 *)&attack, (u16 *)&stats_diff, (u16 *)&attack_diff);
        }
    }

    Menu_DrawHpMpRing(fade, (s16 *)pd2);
    Menu_DrawWeightRing(fade, ctl);
    if (equip_menu.slot_change == 1) {
        equip_menu_frame_timer = 10.0f;
    }

    if (!(equip_menu_frame_timer <= 0.0f)) {
        equip_menu_frame_timer -= 1.0f;
        equip_menu_frame_offset = Approachf(equip_menu_frame_offset, -2.99f, 3.5f);
    } else {
        equip_menu_frame_offset = Approachf(equip_menu_frame_offset, -0.02f, 3.5f);
    }

    Menu_DrawFrame(fade + equip_menu_frame_offset, 1, equip_menu_item_count, equip_menu.cursor);
    Menu_DrawSlotLabel(fade + equip_menu_frame_offset, equip_menu_slot);
}

static inline void Equip_OpenListInline(void) {
    UiAnimDraw draw;
    UiAnimList list;

    draw = equip_list_draw;
    list.lookup = (void *(*)(s32))DbItem_GetName;
    list.pos = -3.0f;
    list.place = EquipProc_Place;
    list.elem_of = 0;
    list.step = 0;
    list.keys = (s32 *)((s32 **)equip_menu_items);
    list.count = equip_menu_item_count;
    UiAnim_Set(equip_menu_slot, &draw, &list);
    UiAnim_SetVisible(equip_menu_slot, 1, 1);
    equip_menu_place_mode = 2;
    UiAnim_SetTarget(equip_menu_slot, 1, equip_menu.cursor);
}

void Equip_Open(MenuEvent *ev) {
    s32 item_id;
    s32 i;

    item_id = equip_menu_items[equip_menu.cursor];
    if (equip_menu.input_delay > 0.0f) {
        equip_menu.input_delay -= 1.0f;
        equip_menu.accept_input = 0;
    } else {
        switch (equip_menu.slot_change) {
        case 1:
            UiAnim_SetVisible(equip_menu_slot, 0, 1);
            equip_menu.cursor = 0;
            equip_menu_slot = equip_menu.next_slot;
            Equip_BuildList(equip_menu_slot);
            Equip_OpenListInline();
        }

        equip_menu.slot_change = 0;
        equip_menu.next_slot = 0;
        equip_menu.accept_input = 1;
    }

    Ui_LoadItemImage(item_id);
    for (i = 0; i < EQUIP_SLOT_COUNT; i++) {
        Ui_LoadItemImageSmall((s16)Equip_GetSlotItem(i), i);
    }

    switch (ev->event) {
    case MENU_EV_ENTER:
        equip_menu.cursor = 0;
        equip_menu.flags = 0;
        Equip_BuildList(equip_menu_slot);
        Player_RecalcStats(STATS_HAND_RIGHT | STATS_HAND_LEFT);
        for (i = 0; i < EQUIP_SLOT_COUNT; i++) {
            Ui_LoadItemImageSmall((s16)Equip_GetSlotItem(i), i);
        }

        Equip_OpenListInline();
        Menu_ResetItemDescFade();
        equip_menu.accept_input = 1;
        Equip_MarkWornItems(0);
        break;
    case MENU_EV_IDLE:
        if (equip_menu.accept_input) {
            Equip_Update(ev);
        }

        break;
    }
}

static inline void Equip_ToggleList(MenuEvent *ev, s32 visible) {
    UiAnim_SetVisible(equip_menu_slot, visible, 1);
    if (equip_menu.list_open) {
        UiAnimDraw draw;
        UiAnimList list;

        draw = equip_list_draw;
        list.lookup = (void *(*)(s32))DbItem_GetName;
        list.pos = -3.0f;
        list.place = EquipProc_Place;
        list.elem_of = 0;
        list.step = 0;
        list.keys = (s32 *)equip_menu_items;
        list.count = equip_menu_item_count;
        UiAnim_Set(equip_menu_slot, &draw, &list);
        UiAnim_SetVisible(equip_menu_slot, 1, 1);
        equip_menu_place_mode = 2;
        UiAnim_SetTarget(equip_menu_slot, 1, equip_menu.cursor);
    }

    equip_menu.list_open = !equip_menu.list_open;
    ev->help = equip_menu.list_open;
    equip_menu_place_mode = 2;
    equip_menu.input_delay = 15.0f;
    Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
}

static void Equip_Update(MenuEvent *ev) {
    s32 cursor;
    s32 item_id;
    s32 buttons;
    u8 open;

    cursor = equip_menu.cursor;
    item_id = (s32)equip_menu_items[cursor];
    UiProc_SetMarkedKeys((s16)Equip_GetSlotItem(equip_menu_slot), -2);
    buttons = ev->buttons;
    if (buttons & PAD_UP) {
        cursor--;
        if (cursor < 0) {
            cursor = equip_menu_item_count - 1;
            if (cursor < 0) {
                cursor = 0;
            }
        }

        ev->buttons = 0;
    } else if (buttons & PAD_DOWN) {
        cursor++;
        if (!(cursor < equip_menu_item_count)) {
            cursor = 0;
        }

        ev->buttons = 0;
    } else if (buttons & (PAD_LEFT | PAD_L1)) {
        UiAnim_SetVisible(equip_menu_slot, 0, 1);
        equip_menu_slot_pos--;
        equip_menu.slot_change = 1;
        equip_menu.next_slot = ItemSort_GetEntry(0, &equip_menu_slot_pos);
        equip_menu_place_mode = 2;
        Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
        Menu_ResetItemDescFade();
        ev->buttons = 0;

        return;
    } else if (buttons & (PAD_RIGHT | PAD_R1)) {
        UiAnim_SetVisible(equip_menu_slot, 0, 1);
        equip_menu_slot_pos++;
        equip_menu.slot_change = 1;
        equip_menu.next_slot = ItemSort_GetEntry(0, &equip_menu_slot_pos);
        equip_menu_place_mode = 2;
        Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
        Menu_ResetItemDescFade();
        ev->buttons = 0;

        return;
    } else if (buttons & PAD_CIRCLE) {
        if (item_id > 0 && equip_menu_item_count > 0) {
            if (!Item_GetCategory(item_id)) {
                Equip_SetSlot(equip_menu_slot, (s16)item_id);
                Player_SetupGauges(1);
                Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
            } else if (Inventory_GetEntry(item_id)->durability > 0) {
                Equip_SetSlot(equip_menu_slot, (s16)item_id);
                Player_SetupGauges(1);
                Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
            } else {
                Snd_PlaySe(SE_MENU_ERROR, ev->se_volume);
            }

            Inventory_Recount();
            Player_RecalcStats(STATS_HAND_RIGHT | STATS_HAND_LEFT);
        }

        ev->buttons = 0;
    } else if (buttons & PAD_TRIANGLE) {
        Equip_ToggleList(ev, equip_menu.list_open);
        ev->buttons = 0;
    } else if (buttons & PAD_SQUARE) {
        equip_menu.show_stats = !equip_menu.show_stats;
        Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
        ev->buttons = 0;
    } else if (buttons & PAD_CROSS) {
        open = equip_menu.list_open;
        if (open) {
            Equip_ToggleList(ev, open);
            ev->buttons = 0;
        } else {
            ev->menu = MENU_STATUS;
            ev->buttons = 0;
            ev->event = MENU_EV_LEAVE;
            UiAnim_SetVisible(equip_menu_slot, 0, 1);
            UiProc_SetMarkedKeys(-2, -2);
            UiProc_SetRedTable(0, 0);
            Snd_PlaySe(SE_MENU_SWITCH, ev->se_volume);
            ev->buttons = 0;
        }
    }

    if (UiAnim_SetTarget(equip_menu_slot, 0, equip_menu.cursor) || equip_menu.list_open) {
        if (equip_menu.cursor != cursor) {
            Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
        }

        equip_menu.cursor = cursor;
        equip_menu_place_mode = 0;
    }
}

void Equip_MarkWornItems(s32 in_stock) {
    s32 i;

    for (i = 99; i >= 0; i--) {
        equip_worn_items[i] = 0;
    }

    for (i = 100; i < ITEM_MAX; i++) {
        Item_GetTable();
        equip_worn_items[i] = 0;
        if (DbItem_GetName(i) && Item_IsDurabilityLow(i, in_stock)) {
            equip_worn_items[i] = 1;
        }
    }

    UiProc_SetRedTable((sptr)equip_worn_items, 0);
}

static void Equip_BuildList(s32 slot) {
    s32 i;
    ItemDefinition *items;
    InventoryEntry *entry;
    ItemDefinition *item;
    s32 item_id;

    items = Item_GetTable();
    equip_menu_item_count = 0;
    memset(equip_menu_items, -1, 0x1000);
    for (i = 0; i < ITEM_MAX; i++) {
        entry = Inventory_GetEntry(ItemSort_GetItem(i));
        if (!(entry->count > 0)) {
            if (ItemMenu_IsAmmo(ItemSort_GetItem(i)) == 0) {
                continue;
            }

            if (!(entry->rounds > 0)) {
                continue;
            }
        }

        item = &items[ItemSort_GetItem(i)];
        if (slot < EQUIP_HEAD && item->category != ITEM_CATEGORY_WEAPON) {
            continue;
        }

        if (!(slot < EQUIP_HEAD) && slot < EQUIP_SHORTCUT) {
            if (item->category != ITEM_CATEGORY_ARMOUR) {
                continue;
            }

            if (item->type != slot - EQUIP_HEAD) {
                continue;
            }
        }

        if (slot == EQUIP_SHORTCUT) {
            if (item->category != ITEM_CATEGORY_CONSUMABLE) {
                continue;
            }

            if (ItemSort_GetItem(i) == 0) {
                continue;
            }
        }

        item_id = ItemSort_GetItem(i);
        equip_menu_items[equip_menu_item_count] = item_id;
        if (item_id == (s16)Equip_GetSlotItem(slot)) {
            equip_menu.cursor = equip_menu_item_count;
        }

        equip_menu_item_count++;
    }
}

void Equip_CalcStatBars(u16 *bonus, u16 *damage, u16 *bonus_diff, u16 *damage_diff, s32 item_id) {
    ItemDefinition *item = &Item_GetTable()[item_id];

    memset(damage, 0, 0x10);
    memset(bonus, 0, 0x10);
    memset(damage_diff, 0, 0x10);
    memset(bonus_diff, 0, 0x10);
    if (item_id >= 0) {
        switch (Item_GetCategory(item_id)) {
        case ITEM_CATEGORY_ARMOUR:
            bonus[0] = item->armour.stat_bonus[0];
            bonus[1] = item->armour.stat_bonus[1];
            bonus[2] = item->armour.stat_bonus[2];
            bonus[3] = item->armour.stat_bonus[3];
            bonus[4] = item->armour.stat_bonus[4];
            bonus[5] = item->armour.stat_bonus[5];
            bonus[6] = item->armour.stat_bonus[6];
            bonus[7] = item->armour.stat_bonus[7];
            damage[0] = item->armour_ex.defense[0];
            damage[1] = item->armour_ex.defense[1];
            damage[2] = item->armour_ex.defense[2];
            damage[3] = item->armour_ex.defense[3];
            damage[4] = item->armour_ex.defense[4];
            damage[5] = item->armour_ex.defense[5];
            break;
        case ITEM_CATEGORY_WEAPON:
            damage[0] = item->weapon.attack[0];
            damage[1] = item->weapon.attack[1];
            damage[2] = item->weapon.attack[2];
            damage[3] = item->weapon.attack[3];
            damage[4] = item->weapon.attack[4];
            damage[5] = item->weapon.attack[5];
            break;
        }
    }
}

void Player_CalcStats(u16 *stats, u16 *attack, s32 *weight, s32 *hp_max, s32 *mp_max, s32 slot,
        s32 item_id, s32 from_stock) {
    PlayerData *pd;
    s32 i;
    Ids equip;
    InventoryEntry entries[10];

    pd = PlayerData_Get();
    equip = *(Ids *)pd->equip;
    memset(entries, 0, sizeof(entries));
    if (slot >= 0) {
        Equip_Assign(equip.v, slot, item_id);
    }

    for (i = 0; i < EQUIP_SLOT_COUNT; i++) {
        if (equip.v[i] != -1) {
            entries[i] = pd->inventory[equip.v[i]];
            if (i == slot && from_stock != 0) {
                entries[i].durability = Inventory_GetSlot(equip.v[i])->durability;
            }
        }
    }

    Player_CalcStatsFor(stats, NULL, attack, NULL, equip.v, entries, 3);
    *weight = Stats_CalcWeight();
    *hp_max = Stats_CalcMaxHp(stats);
    *mp_max = Stats_CalcMaxMp(stats);
}

static void EquipProc_Place(s32 i, UiAnimDraw *draw, UiAnimList *list) {
    UiAnim *anim;

    UiAnim_Get(equip_menu_slot, &anim);
    switch (equip_menu_place_mode) {
    case 0:
        draw->t = list->pos - (f32)i;
        break;
    case 2:
        if (i >= equip_menu.cursor - 3 && i <= equip_menu.cursor + 3) {
            draw->t = equip_menu_item_pos[i] = list->pos - (f32)i;
        } else {
            draw->t = equip_menu_item_pos[i] = -5.0f;
        }

        break;
    }
}

s32 equip_menu_slot = 6;
s32 *equip_menu_items = (s32 *)menu_list_items_buf;
f32 *equip_menu_item_pos = (f32 *)menu_list_pos_buf;
f32 equip_menu_list_fade = -2.99f;
f32 equip_menu_slots_fade = -2.99f;
f32 equip_menu_fade = -2.99f;
