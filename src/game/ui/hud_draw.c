#include "game/core.h"
#include "game/mdl.h"
#include "game/ui_types.h"
#include "game/item.h"
#include "game/player.h"
#include "game/sound.h"
#include "game/ui.h"
#include "game/math.h"
#include "sdk/stdio.h"
#include "game/gfx.h"
#include "game/item_id.h"
/* Layout element ids of the HUD's equipment slots (frontend.mnu, list 0; Hud_DrawEquipSlot
   matches them against the elements it draws). Each is one sprite of the HUD texture; the
   two-letter suffixes are the hand a sprite belongs to, the plain names the weapon slot's
   icon. */
typedef enum HudIcon {
    HUD_ICON_BOW = 0x2710,
    HUD_ICON_LEGS_HOLSTER = 0x2711, /* legs, with the pistol holster */
    HUD_ICON_CROSSBOW = 0x2712,
    HUD_ICON_ARM_BOW_L = 0x2713, /* the off hand on a bow */
    HUD_ICON_LEGS = 0x2714,
    HUD_ICON_HEAD = 0x2715,
    HUD_ICON_BODY = 0x2716,
    HUD_ICON_ARM_MELEE_L = 0x2717, /* the off hand on a one-handed melee weapon */
    HUD_ICON_AXE = 0x2718,
    HUD_ICON_AXE_L = 0x2719,
    HUD_ICON_SWORD = 0x271A,
    HUD_ICON_ARM_EMPTY_R = 0x271B,
    HUD_ICON_LONG_GUN = 0x271C,
    HUD_ICON_GREATSWORD = 0x271D,
    HUD_ICON_WAR_HAMMER = 0x271E,
    HUD_ICON_ARM_EMPTY_L = 0x271F,
    HUD_ICON_ARM_GUN_R = 0x2721, /* the weapon hand of the guns and the bow */
    HUD_ICON_GREAT_AXE = 0x2722,
    HUD_ICON_HANDGUN = 0x2723,
    HUD_ICON_MACE = 0x2724,
    HUD_ICON_ARM_LONG_GUN_R = 0x2725,
    HUD_ICON_ARM_GUN_L = 0x2726, /* the off hand of a handgun or a second sword */
    HUD_ICON_ARM_GREAT_AXE_L = 0x2727,
    HUD_ICON_MACE_L = 0x2728,
    HUD_ICON_SWORD_L = 0x2729,
    HUD_ICON_ARM_TWO_HANDED_L = 0x272B,
    HUD_ICON_HANDGUN_L = 0x272C,
    HUD_ICON_RING = 0x272D,
    HUD_ICON_SWORD_L_DUAL = 0x272E, /* the second sword's off hand */
    HUD_ICON_ARM_MELEE_R = 0x272F,
    HUD_ICON_ARM_SMG_R = 0x2730,
    HUD_ICON_PANZERFAUST = 0x2731,
    HUD_ICON_PANZERFAUST_TIP = 0x2732,
    HUD_ICON_PANZERFAUST_L = 0x2733,
    HUD_ICON_SMG = 0x2734,
    HUD_ICON_SMG_B = 0x2735
} HudIcon;

const s16 hud_equip_slot_ids[] = { 2, 3, 6, 5, 4, 1, 0 };

static void Hud_DrawStatus(UiList *list, UiSpriteGroup *groups);
static void Hud_HandleInput(MenuEvent *ev);
static void Hud_UpdateGauges(void);
static void Hud_DrawEquipSlot(UiElem *elem, UiSpriteGroup *group, s32 id);
static void Hud_UpdateEquipSprites(void);
static void Hud_UpdateEquipWear(void);

HudEquipSlot hud_equip_slots[7];
HudFade hud_attack_pips[64];
HudFade hud_magic_pips[64];
s32 hud_shown_mp;
s32 hud_shown_hp;
s32 hud_draw_unused;
f32 hud_hand_change_timer;
s32 hud_reset_pending;
f32 hud_mp_bar;
f32 hud_hp_bar;
s32 hud_world_active;

s32 Hud_IsWorldActive(void) {
    s32 active = hud_world_active;

    if (active) {
        hud_reset_pending = 0;
    }

    if (hud_reset_pending) {
        return Menu_GetId() == MENU_HUD;
    }

    return active;
}

void Hud_Reset(MenuEvent *ev) {
    hud_shown_hp = -1;
    hud_shown_mp = -1;
    hud_reset_pending = 1;
    hud_hp_bar = 0;
    hud_mp_bar = 0;
    hud_hp_gauge.flags.b0 = 1;
    hud_mp_gauge.flags.b0 = 1;
}

void Hud_ClearPipFades(void) {
    s32 i;

    for (i = 63; i >= 0; i--) {
        hud_attack_pips[i].alpha = 0;
        hud_magic_pips[i].alpha = 0;
    }
}

void Hud_DrawMain(MenuEvent *ev) {
    UiList *list = MenuLayout_Get(LAYOUT_FRONTEND)->lists[0];
    UiSpriteGroup *groups = MenuLayout_GetGroups(LAYOUT_FRONTEND);

    Msg_Draw();
    Ui_FlushSprites();
    Hud_DrawStatus(list, groups);
    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
    Ui_FlushSprites();
}

static void Hud_DrawStatus(UiList *list, UiSpriteGroup *groups) {
    f32 o = 0.0f;
    PlayerData *pd;
    ActorCtl *ctl;
    u32 i;
    s32 id;
    u8 j;
    UiElem *unused;
    UiColor col;
    char hp_text[256];
    char mp_text[256];

    pd = PlayerData_Get();
    Hud_UpdateGauges();
    if (Player_Exists()) {
        ctl = &player_actor->body->ctl;
    } else {
        return;
    }

    for (i = 0; i < list->count; i++) {
        id = list->elems[i].id;
        if (id == 5000) {
            for (j = 0; j < ctl->attack_gauge_max; j++) {
                list->elems[i].zoom_x = 1.2f;
                list->elems[i].zoom_y = 1.2f;
                list->elems[i].x = 28 + j * 13;
                list->elems[i].y = 16 + (j % 2) * 2;
                list->elems[i].color.w = 0x80FFFFFF;
                Ui_DrawElem(&list->elems[i], (&groups[j % 3 + 8]));
            }

            for (j = 0; j < ctl->attack_gauge; j++) {
                list->elems[i].zoom_x = 1.2f;
                list->elems[i].zoom_y = 1.2f;
                list->elems[i].x = 28 + j * 13;
                list->elems[i].y = 16 + (j % 2) * 2;
                list->elems[i].color.w = 0x80FFFFFF;
                hud_attack_pips[j].alpha += 16.0f;
                if (hud_attack_pips[j].alpha > 128.0f) {
                    hud_attack_pips[j].alpha = 128.0f;
                }

                list->elems[i].color.c.a = (s32)hud_attack_pips[j].alpha;
                Ui_DrawElem(&list->elems[i], (&groups[j % 3 + 5]));
            }

            for (; j < ctl->attack_gauge_max; j++) {
                list->elems[i].zoom_x = 1.2f;
                list->elems[i].zoom_y = 1.2f;
                list->elems[i].x = 28 + j * 13;
                list->elems[i].y = 16 + (j % 2) * 2;
                list->elems[i].color.w = 0x80FFFFFF;
                hud_attack_pips[j].alpha -= 16.0f;
                if (hud_attack_pips[j].alpha < 0.0f) {
                    hud_attack_pips[j].alpha = 0.0f;
                }

                list->elems[i].color.c.a = (s32)hud_attack_pips[j].alpha;
                Ui_DrawElem(&list->elems[i], (&groups[j % 3 + 5]));
            }
        }

        if (id == 6000) {
            for (j = 0; j < ctl->magic_gauge_max; j++) {
                list->elems[i].zoom_x = 1.2f;
                list->elems[i].zoom_y = 1.2f;
                list->elems[i].x = 28 + j * 13;
                list->elems[i].y = 69 - (j % 2) * 2;
                list->elems[i].color.w = 0x80FFFFFF;
                Ui_DrawElem(&list->elems[i], (&groups[j % 3 + 14]));
            }

            for (j = 0; j < ctl->magic_gauge; j++) {
                list->elems[i].zoom_x = 1.2f;
                list->elems[i].zoom_y = 1.2f;
                list->elems[i].x = 28 + j * 13;
                list->elems[i].y = 69 - (j % 2) * 2;
                list->elems[i].color.w = 0x80FFFFFF;
                hud_magic_pips[j].alpha += 16.0f;
                if (hud_magic_pips[j].alpha > 128.0f) {
                    hud_magic_pips[j].alpha = 128.0f;
                }

                list->elems[i].color.c.a = (s32)hud_magic_pips[j].alpha;
                Ui_DrawElem(&list->elems[i], (&groups[j % 3 + 11]));
            }

            for (; j < ctl->magic_gauge_max; j++) {
                list->elems[i].zoom_x = 1.2f;
                list->elems[i].zoom_y = 1.2f;
                list->elems[i].x = 28 + j * 13;
                list->elems[i].y = 69 - (j % 2) * 2;
                list->elems[i].color.w = 0x80FFFFFF;
                hud_magic_pips[j].alpha -= 16.0f;
                if (hud_magic_pips[j].alpha < 0.0f) {
                    hud_magic_pips[j].alpha = 0.0f;
                }

                list->elems[i].color.c.a = (s32)hud_magic_pips[j].alpha;
                Ui_DrawElem(&list->elems[i], (&groups[j % 3 + 11]));
            }
        }

        if (id == 3000) {
            list->elems[i].x = 33.0f;
            col = list->elems[i].color;
            col.b[3] = (s32)hud_hp_gauge.alpha;
            Text_Draw(o + list->elems[i].x, o + list->elems[i].y, "HP", TEXT_ALIGN_LEFT, col, 1.0f);
        }

        if (id == 3010) {
            sprintf(hp_text, "%4d/", hud_shown_hp);
            col = list->elems[i].color;
            col.b[3] = (s32)hud_hp_gauge.alpha;
            Text_DrawFixedPitch(o + (list->elems[i].x - 120.0f), o + list->elems[i].y, hp_text,
                    TEXT_ALIGN_LEFT, 16, col, 1.0f);
            sprintf(hp_text, "%d", pd->summary.hp_max);
            Text_DrawFixedPitch(o + (list->elems[i].x - 36.0f), o + list->elems[i].y, hp_text,
                    TEXT_ALIGN_LEFT, 16, col, 1.0f);
        }

        if (id == 4000) {
            list->elems[i].x = 28.0f;
            col = list->elems[i].color;
            col.b[3] = (s32)hud_mp_gauge.alpha;
            Text_Draw(list->elems[i].x, list->elems[i].y, "MP", TEXT_ALIGN_LEFT, col, 1.0f);
        }

        if (id == 4010) {
            sprintf(mp_text, "%4d/", hud_shown_mp);
            col = list->elems[i].color;
            col.b[3] = (s32)hud_mp_gauge.alpha;
            Text_DrawFixedPitch(list->elems[i].x - 120.0f, list->elems[i].y, mp_text,
                    TEXT_ALIGN_LEFT, 16, col, 1.0f);
            sprintf(mp_text, "%d", pd->summary.mp_max);
            Text_DrawFixedPitch(list->elems[i].x - 36.0f, list->elems[i].y, mp_text,
                    TEXT_ALIGN_LEFT, 16, col, 1.0f);
        }

        if (id == 1010) {
            hud_hp_bar = Approachf(hud_hp_bar, (f32)pd->summary.hp / (f32)pd->summary.hp_max, 4.0f);
            list->elems[i].color.w = 0x80A0A0A0;
            list->elems[i].zoom_x = hud_hp_bar;
            groups[list->elems[i].group].sprites->uv.v[2] = 170.0f * hud_hp_bar;
            Ui_DrawElem(&list->elems[i], (&groups[list->elems[i].group]));
        }

        if (id == 2010) {
            hud_mp_bar = Approachf(hud_mp_bar, (f32)pd->summary.mp / (f32)pd->summary.mp_max, 4.0f);
            list->elems[i].color.w = 0x80A0A0A0;
            list->elems[i].zoom_x = hud_mp_bar;
            groups[list->elems[i].group].sprites->uv.v[2] = 170.0f * hud_mp_bar;
            Ui_DrawElem(&list->elems[i], (&groups[list->elems[i].group]));
        }

        if (id == 1000) {
            list->elems[i].color.w = 0x80A0A0A0;
            Ui_DrawElem(&list->elems[i], (&groups[list->elems[i].group]));
        }

        if (id == 2000) {
            list->elems[i].color.w = 0x80A0A0A0;
            Ui_DrawElem(&list->elems[i], (&groups[list->elems[i].group]));
        }

        if (id == 0) {
            Ui_DrawElem(&list->elems[i], (&groups[list->elems[i].group]));
        }

        Hud_DrawEquipSlot(&list->elems[i], &groups[list->elems[i].group], id);
    }
}

void Hud_Update(MenuEvent *ev) {
    Hud_HandleInput(ev);
    Hud_UpdateEquipWear();
    Hud_UpdateEquipSprites();
}

static void Hud_HandleInput(MenuEvent *ev) {
    PlayerData *pd;

    pd = PlayerData_Get();
    if (ev->event == MENU_EV_ENTER) {
        SndEmit_SetEnabled(1);
        SndCh_ResumePaused();
    }

    if (ev->event == MENU_EV_READY) {
        Ui_SetScrollSpeed(90.0f);
        hud_shown_hp = pd->summary.hp;
        hud_shown_mp = pd->summary.mp;
    }

    hud_world_active = 0;
    if (ev->event == MENU_EV_IDLE) {
        hud_world_active = 1;
        if (ev->request) {
            SndEmit_StopAllA();
            SndEmit_SetEnabled(0);
            SndCh_PauseAll();
            SndCh_StopAllUnlooped();
        }

        switch (ev->request) {
        case MENU_MERCHANT:
            ev->menu = ev->request;
            ev->request = MENU_NONE;
            hud_world_active = 0;
            ev->buttons = 0;
            ev->event = MENU_EV_SWITCH;
            Snd_PlaySe(SE_HUD_MENU_B, ev->se_volume);
            break;
        case MENU_GAME_OVER:
            ev->menu = ev->request;
            ev->request = MENU_NONE;
            hud_world_active = 0;
            ev->buttons = 0;
            ev->event = MENU_EV_SWITCH;
            break;
        case MENU_SAVE_CARD:
            ev->menu = ev->request;
            ev->request = MENU_NONE;
            hud_world_active = 0;
            SaveMenu_SetClearData(0);
            MenuStack_Push(MENU_HUD);
            ev->buttons = 0;
            ev->event = MENU_EV_SWITCH;
            Snd_PlaySe(SE_HUD_MENU_A, ev->se_volume);
            break;
        case MENU_STATUS:
            ev->menu = ev->request;
            ev->request = MENU_NONE;
            hud_world_active = 0;
            ev->buttons = 0;
            ev->event = MENU_EV_SWITCH;
            Snd_PlaySe(SE_MENU_OPEN, ev->se_volume);
            break;
        case MENU_REQ_HEAL:
            ev->request = MENU_NONE;
            hud_world_active = 0;
            ev->menu_arg = 0;
            shop_screen.page = SHOP_PAGE_HEALING;
            ev->menu = MENU_SHOP;
            MenuStack_Push(MENU_HUD);
            ev->buttons = 0;
            ev->event = MENU_EV_SWITCH;
            Snd_PlaySe(SE_HUD_MENU_B, ev->se_volume);
            break;
        case MENU_REQ_REPAIR:
            ev->request = MENU_NONE;
            hud_world_active = 0;
            ev->menu_arg = 0;
            shop_screen.page = SHOP_PAGE_REPAIR;
            ev->menu = MENU_SHOP;
            MenuStack_Push(MENU_HUD);
            ev->buttons = 0;
            ev->event = MENU_EV_SWITCH;
            Snd_PlaySe(SE_HUD_MENU_B, ev->se_volume);
            break;
        case MENU_ENDING:
            ev->request = MENU_NONE;
            hud_world_active = 0;
            ev->menu_arg = 0;
            ev->menu = MENU_ENDING;
            MenuStack_Push(MENU_CARD_CHECK);
            ev->buttons = 0;
            ev->event = MENU_EV_LEAVE;
            break;
        case MENU_PAUSE:
            ev->request = MENU_NONE;
            hud_world_active = 0;
            ev->menu_arg = 0;
            ev->menu = MENU_PAUSE;
            ev->buttons = 0;
            ev->event = MENU_EV_SWITCH;
            break;
        case MENU_MAP_SHEET:
            ev->request = MENU_NONE;
            hud_world_active = 0;
            ev->menu_arg = 0;
            ev->menu = MENU_MAP_SHEET;
            ev->buttons = 0;
            ev->event = MENU_EV_SWITCH;
            break;
        case MENU_DEMO_END:
            ev->request = MENU_NONE;
            hud_world_active = 0;
            ev->menu_arg = 0;
            ev->menu = MENU_DEMO_END;
            ev->buttons = 0;
            ev->event = MENU_EV_SWITCH;
            break;
        case MENU_DEMO_NOTICE:
            ev->request = MENU_NONE;
            hud_world_active = 0;
            ev->menu_arg = 0;
            ev->menu = MENU_DEMO_NOTICE;
            ev->buttons = 0;
            ev->event = MENU_EV_SWITCH;
            break;
        }
    }
}

static inline void Hud_UpdateGaugeInline(HudGauge *gauge, s32 *shown, s16 *value) {
    if (gauge->flags.b0) {
        if (*shown != *value) {
            gauge->time = 0.0f;
            *shown = *value;
            gauge->flags.b0 = 0;
            gauge->alpha = 0.0f;
        }

        return;
    }

    if (*shown != *value) {
        *shown = *value;
        gauge->time = 0.0f;
    }

    if (gauge->time < 20.0f) {
        gauge->alpha += 8.0f;
        if (gauge->alpha > 128.0f) {
            gauge->alpha = 128.0f;
        }
    }

    if (gauge->time > 120.0f) {
        gauge->alpha -= 8.0f;
        if (gauge->alpha < 0.0f) {
            gauge->alpha = 0.0f;
        }
    }

    if (gauge->time > 160.0f) {
        gauge->flags.b0 = 1;
    }

    gauge->time += 1.0f;
}

static void Hud_UpdateGauges(void) {
    PlayerData *pd = PlayerData_Get();

    Hud_UpdateGaugeInline(&hud_hp_gauge, &hud_shown_hp, &pd->summary.hp);
    Hud_UpdateGaugeInline(&hud_mp_gauge, &hud_shown_mp, &pd->summary.mp);
}

static inline s32 Hud_WeaponHandsInline(s32 item, ItemDefinition *def) {
    if (item < 0) {
        return -1;
    }

    Item_GetCategory(item);
    switch (def->type) {
    case WEAPON_SWORD:
    case WEAPON_MACE:
    case WEAPON_AXE:
    case WEAPON_REVOLVER:
    case WEAPON_DERRINGER:
    case WEAPON_PISTOL:
    case WEAPON_FLINTLOCK:
        return 1;
    case WEAPON_GREATSWORD:
    case WEAPON_WAR_HAMMER:
    case WEAPON_GREAT_AXE:
    case WEAPON_BOW:
    case WEAPON_SHOTGUN:
    case WEAPON_SNIPER_RIFLE:
    case WEAPON_GRENADE_LAUNCHER:
    case WEAPON_SMG:
    case WEAPON_MACHINE_GUN:
    case WEAPON_RIFLE:
    case WEAPON_PANZERFAUST:
    case WEAPON_CROSSBOW:
        return 2;
    }

    return -1;
}

static void Hud_DrawEquipSlot(UiElem *elem, UiSpriteGroup *group, s32 id) {
    u32 slot;
    PlayerData *pd;
    s32 item;
    HudEquipSlot *entry;
    ItemDefinition *def;
    UiElem copy;

    pd = PlayerData_Get();
    /* flags.f.left_hand read as the byte's bit 0: the bitfield read compiles to other code. */
    if (hud_last_hand != (pd->flags.b & 1) ||
            hud_last_right_weapon != (s16)Equip_GetSlotItem(EQUIP_WEAPON_R)) {
        hud_last_hand = pd->flags.b & 1;
        hud_last_right_weapon = (s16)Equip_GetSlotItem(EQUIP_WEAPON_R);
        hud_hand_change_timer = 150.0f;
    }

    slot = 0;
    entry = hud_equip_slots;
    do {
        if (id == entry->id[0] || id == entry->id[1]) {
            copy = *elem;
            if (entry->mode == 2) {
                copy.color.b[3] = copy.color.b[3] * 48 / 128;
            } else if (entry->mode == 1) {
                copy.color.w = 0x80101080;
                Color_Pulse(ui_clock, copy.color.b);
            }

            item = (s16)Equip_GetSlotItem(EQUIP_WEAPON_R);
            def = &Item_GetTable()[item];
            switch (Hud_WeaponHandsInline(item, def)) {
            case 0:
                break;
            case 1:
                if (slot == 6 && !(pd->flags.b & 1)) {
                    Color_Double(ui_clock, copy.color.b);
                    if (!(hud_hand_change_timer <= 0.0f)) {
                        hud_hand_change_timer -= 1.0f;
                    }
                }

                if (slot == 5 && (pd->flags.b & 1) == 1) {
                    if (!(hud_hand_change_timer <= 0.0f)) {
                        hud_hand_change_timer -= 1.0f;
                    }
                }

                break;
            case 2:
                if (slot == 6 || slot == 5) {
                    Color_Double(ui_clock, copy.color.b);
                    if (!(hud_hand_change_timer <= 0.0f)) {
                        hud_hand_change_timer -= 1.0f;
                    }
                }

                break;
            }

            item = (s16)Equip_GetSlotItem(EQUIP_WEAPON_L);
            def = &Item_GetTable()[item];
            switch (Hud_WeaponHandsInline(item, def)) {
            case 1:
                if (slot == 5 && (pd->flags.b & 1) == 1) {
                    Color_Double(ui_clock, copy.color.b);
                    if (!(hud_hand_change_timer <= 0.0f)) {
                        hud_hand_change_timer -= 1.0f;
                    }
                }

                break;
            }

            Ui_DrawElem(&copy, group);
        }

        slot++;
        entry++;
    } while (slot < 7);
}

/* Needs mwcps2-3.0b38 (config/game_cflags.txt): b52 emits addiu at the switch range check. */
static inline void Hud_SetArmsSpriteInline(ItemDefinition *right) {
    switch (right->type) {
    case WEAPON_AXE:
        hud_equip_slots[4].id[1] = HUD_ICON_ARM_MELEE_L;
        break;
    case WEAPON_GREAT_AXE:
        hud_equip_slots[4].id[1] = HUD_ICON_ARM_GREAT_AXE_L;
        break;
    case WEAPON_REVOLVER:
    case WEAPON_DERRINGER:
    case WEAPON_PISTOL:
    case WEAPON_FLINTLOCK:
        break;
    case WEAPON_BOW:
        hud_equip_slots[4].id[1] = HUD_ICON_ARM_BOW_L;
        break;
    case WEAPON_SHOTGUN:
    case WEAPON_SNIPER_RIFLE:
    case WEAPON_GRENADE_LAUNCHER:
    case WEAPON_SMG:
    case WEAPON_MACHINE_GUN:
    case WEAPON_RIFLE:
    case WEAPON_PANZERFAUST:
    case WEAPON_CROSSBOW:
        hud_equip_slots[4].id[1] = -1;
        break;
    }
}

static void Hud_UpdateEquipSprites(void) {
    s32 right_item;
    InventoryEntry *right_entry;
    InventoryEntry *left_entry;
    ItemDefinition *left;
    s32 left_item;
    ItemDefinition *right;

    hud_equip_slots[0].id[0] = HUD_ICON_HEAD;
    hud_equip_slots[1].id[0] = HUD_ICON_BODY;
    hud_equip_slots[2].id[0] = HUD_ICON_RING;
    left_item = (s16)Equip_GetSlotItem(hud_equip_slot_ids[5]);
    left_entry = Equip_GetSlotEntry(hud_equip_slot_ids[5]);
    if (left_item != -1) {
        left = &Item_GetTable()[left_item];
    } else {
        left = 0;
    }

    right_item = (s16)Equip_GetSlotItem(hud_equip_slot_ids[6]);
    right_entry = Equip_GetSlotEntry(hud_equip_slot_ids[6]);
    if (right_item != -1) {
        right = &Item_GetTable()[right_item];
    } else {
        right = 0;
    }

    if (left_entry == 0 && right_entry == 0) {
        hud_equip_slots[6].id[0] = -1;
        hud_equip_slots[5].id[0] = -1;
        hud_equip_slots[6].id[1] = -1;
        hud_equip_slots[5].id[1] = -1;
        hud_equip_slots[4].id[0] = HUD_ICON_ARM_EMPTY_R;
        hud_equip_slots[4].id[1] = HUD_ICON_ARM_EMPTY_L;
        hud_equip_slots[3].id[0] = HUD_ICON_LEGS_HOLSTER;

        return;
    }

    hud_equip_slots[3].id[0] = HUD_ICON_LEGS;
    if (right != 0 && right->type == WEAPON_PISTOL) {
        hud_equip_slots[3].id[0] = HUD_ICON_LEGS_HOLSTER;
    }

    hud_equip_slots[4].id[0] = HUD_ICON_ARM_EMPTY_R;
    if (right != 0) {
        switch (right->type) {
        case WEAPON_REVOLVER:
        case WEAPON_DERRINGER:
        case WEAPON_BOW:
        case WEAPON_PISTOL:
        case WEAPON_FLINTLOCK:
            hud_equip_slots[4].id[0] = HUD_ICON_ARM_GUN_R;
            break;
        case WEAPON_SWORD:
        case WEAPON_GREATSWORD:
        case WEAPON_MACE:
        case WEAPON_WAR_HAMMER:
        case WEAPON_AXE:
        case WEAPON_GREAT_AXE:
            hud_equip_slots[4].id[0] = HUD_ICON_ARM_MELEE_R;
            break;
        case WEAPON_SHOTGUN:
        case WEAPON_SNIPER_RIFLE:
        case WEAPON_GRENADE_LAUNCHER:
        case WEAPON_MACHINE_GUN:
        case WEAPON_RIFLE:
        case WEAPON_PANZERFAUST:
        case WEAPON_CROSSBOW:
            hud_equip_slots[4].id[0] = HUD_ICON_ARM_LONG_GUN_R;
            break;
        case WEAPON_SMG:
            hud_equip_slots[4].id[0] = HUD_ICON_ARM_SMG_R;
            break;
        default:
            hud_equip_slots[4].id[0] = HUD_ICON_ARM_EMPTY_R;
            break;
        }
    }

    hud_equip_slots[4].id[1] = HUD_ICON_ARM_EMPTY_L;
    if (left != 0) {
        switch (left->type) {
        case WEAPON_SWORD:
            if (right != 0) {
                if (right->type == WEAPON_SWORD) {
                    hud_equip_slots[4].id[1] = HUD_ICON_ARM_GUN_L;
                } else {
                    hud_equip_slots[4].id[1] = HUD_ICON_ARM_MELEE_L;
                }
            } else {
                hud_equip_slots[4].id[1] = HUD_ICON_ARM_MELEE_L;
            }

            break;
        case WEAPON_FLINTLOCK:
        case WEAPON_REVOLVER:
        case WEAPON_DERRINGER:
        case WEAPON_PISTOL:
            hud_equip_slots[4].id[1] = HUD_ICON_ARM_GUN_L;
            break;
        case WEAPON_MACE:
        case WEAPON_AXE:
            hud_equip_slots[4].id[1] = HUD_ICON_ARM_MELEE_L;
            break;
        case WEAPON_GREATSWORD:
        case WEAPON_WAR_HAMMER:
            hud_equip_slots[4].id[1] = HUD_ICON_ARM_TWO_HANDED_L;
            break;
        default:
            hud_equip_slots[4].id[1] = HUD_ICON_ARM_EMPTY_L;
            if (right != 0) {
                Hud_SetArmsSpriteInline(right);
            }

            break;
        }
    }

    hud_equip_slots[6].id[0] = -1;
    hud_equip_slots[6].id[1] = -1;
    if (right != 0) {
        switch (right->type) {
        case WEAPON_NONE:
            break;
        case WEAPON_REVOLVER:
        case WEAPON_DERRINGER:
        case WEAPON_PISTOL:
        case WEAPON_FLINTLOCK:
            hud_equip_slots[6].id[0] = HUD_ICON_HANDGUN;
            break;
        case WEAPON_BOW:
            hud_equip_slots[6].id[0] = HUD_ICON_BOW;
            break;
        case WEAPON_SWORD:
            hud_equip_slots[6].id[0] = HUD_ICON_SWORD;
            break;
        case WEAPON_GREATSWORD:
            hud_equip_slots[6].id[0] = HUD_ICON_GREATSWORD;
            break;
        case WEAPON_MACE:
            hud_equip_slots[6].id[0] = HUD_ICON_MACE;
            break;
        case WEAPON_WAR_HAMMER:
            hud_equip_slots[6].id[0] = HUD_ICON_WAR_HAMMER;
            break;
        case WEAPON_AXE:
            hud_equip_slots[6].id[0] = HUD_ICON_AXE;
            break;
        case WEAPON_GREAT_AXE:
            hud_equip_slots[6].id[0] = HUD_ICON_GREAT_AXE;
            break;
        case WEAPON_CROSSBOW:
            hud_equip_slots[6].id[0] = HUD_ICON_CROSSBOW;
            break;
        case WEAPON_SHOTGUN:
        case WEAPON_SNIPER_RIFLE:
        case WEAPON_GRENADE_LAUNCHER:
        case WEAPON_MACHINE_GUN:
        case WEAPON_RIFLE:
            hud_equip_slots[6].id[0] = HUD_ICON_LONG_GUN;
            break;
        case WEAPON_SMG:
            hud_equip_slots[6].id[0] = HUD_ICON_SMG;
            hud_equip_slots[6].id[1] = HUD_ICON_SMG_B;
            break;
        case WEAPON_PANZERFAUST:
            hud_equip_slots[6].id[0] = HUD_ICON_PANZERFAUST;
            hud_equip_slots[6].id[1] = HUD_ICON_PANZERFAUST_TIP;
            break;
        }
    }

    hud_equip_slots[5].id[0] = -1;
    hud_equip_slots[5].id[1] = -1;
    if (left != 0) {
        switch (left->type) {
        case WEAPON_FLINTLOCK:
        case WEAPON_REVOLVER:
        case WEAPON_DERRINGER:
        case WEAPON_PISTOL:
            hud_equip_slots[5].id[0] = HUD_ICON_HANDGUN_L;
            break;
        case WEAPON_SWORD:
            hud_equip_slots[5].id[0] = HUD_ICON_SWORD_L;
            if (hud_equip_slots[6].id[0] == HUD_ICON_SWORD) {
                hud_equip_slots[5].id[0] = HUD_ICON_SWORD_L_DUAL;
            }

            break;
        case WEAPON_MACE:
            hud_equip_slots[5].id[0] = HUD_ICON_MACE_L;
            break;
        case WEAPON_AXE:
            hud_equip_slots[5].id[0] = HUD_ICON_AXE_L;
            break;
        case WEAPON_PANZERFAUST:
            hud_equip_slots[5].id[0] = HUD_ICON_PANZERFAUST_L;
            break;
        }
    }
}

static void Hud_UpdateEquipWear(void) {
    s32 i;
    s32 item;
    s32 max;
    InventoryEntry *inv;
    const s16 *slot;
    HudEquipSlot *entry;
    ItemDefinition *def;
    u8 durability;

    i = 0;
    max = 0;
    slot = hud_equip_slot_ids;
    entry = hud_equip_slots;
    do {
        item = (s16)Equip_GetSlotItem(*slot);
        inv = Equip_GetSlotEntry(*slot);
        def = &Item_GetTable()[item];
        switch (def->category) {
        case ITEM_CATEGORY_ARMOUR:
            max = def->max_durability;
            break;
        case ITEM_CATEGORY_WEAPON:
            max = def->max_durability;
            break;
        }

        if (inv != NULL) {
            durability = inv->durability;
            if ((s32)(100.0f * ((f32)durability / (f32)max)) < 20 || (durability & 0xFF) < 5) {
                entry->mode = 1;
            } else {
                entry->mode = 0;
            }
        } else {
            entry->mode = 2;
        }

        i++;
        slot++;
        entry++;
    } while (i < 7);
}

HudGauge hud_hp_gauge = { 0.0f, 10.0f };
HudGauge hud_mp_gauge = { 0.0f, 10.0f };
s32 hud_last_right_weapon = -1;
s32 hud_last_hand = -1;
