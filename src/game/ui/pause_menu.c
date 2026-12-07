#include "game/ui.h"
#include "game/sound.h"
#include "game/player.h"
#include "game/input_port.h"

void PauseMenu_Reset(MenuEvent *ev) {
    pause_menu_state.cursor = 0;
}

static void Status_DrawStats(f32 angle, MenuEvent *ev);

void Status_Draw(MenuEvent *ev) {
    UiColor col;

    Menu_ShowSwingLists(MENU_SWING_BOTTOM_RIGHT | MENU_SWING_LEFT);
    if (!(status_angle <= -2.49f)) {
        Status_DrawStats(status_angle, ev);
    }

    if (ev->menu == MENU_STATUS) {
        status_angle = Approachf(status_angle, -0.02f, 3.5f);
        col.w = 0x80FFFFFF;
        if (pause_menu_state.cursor >= 0) {
            Text_Draw(622.0f, 17.0f, Msg_GetText(pause_menu_state.cursor + MSG_PAUSE_HELP),
                    TEXT_ALIGN_RIGHT, col, 1.0f);
        }
    } else {
        status_angle = Approachf(status_angle, -2.99f, 3.5f);
    }
}

static void Status_DrawStats(f32 angle, MenuEvent *ev) {
    s32 weight;
    s32 hp_max;
    s32 mp_max;
    PlayerSummary summary;
    StatSet stats;
    StatSet attack;
    StatSet stats_diff;
    StatSet attack_diff;
    ActorCtl *ctl;
    s32 i;

    PlayerData_Get();
    ctl = Player_GetCtl();
    summary = PlayerData_Get()->summary;
    if (Player_Exists()) {
        stats_diff = *(StatSet *)ctl->stats;
        *(Float4 *)&attack_diff = *(Float4 *)ctl->attack;
        Player_CalcStats(stats.v, attack.v, &weight, &hp_max, &mp_max, -1, 0, 0);
    } else {
        return;
    }

    for (i = 0; i < 8; i++) {
        stats_diff.v[7 - i] -= stats.v[7 - i];
        attack_diff.v[7 - i] -= attack.v[7 - i];
    }

    Menu_DrawStatRing(
            angle, (u16 *)&stats, (u16 *)&attack, (u16 *)&stats_diff, (u16 *)&attack_diff);
    Menu_SetHpMpDiff(0, 0);
    Menu_DrawHpMpRing(angle, (s16 *)&summary);
    Menu_DrawWeightRing(angle, ctl);
    UiAnim_UpdateAll();
    Menu_DrawFrame(angle, 1, 5, pause_menu_state.cursor);
}

f32 status_angle = -2.99f;
PauseMenuState pause_menu_state;
s32 pause_menu_list_mode;
s32 pause_menu_leave_flag;

void PauseMenu_Update(MenuEvent *ev) {
    UiAnimDraw draw;
    UiAnimList list;

    switch (ev->event) {
    case MENU_EV_ENTER:
        pause_menu_state.cursor = 0;
        pause_menu_list_mode = 0;
        draw = pause_menu_draw;
        list.keys = pause_menu_ids;
        list.count = 5;
        list.lookup = (void *(*)(s32))PauseMenu_GetEntry;
        list.pos = -3.0f;
        list.elem_of = 0;
        list.step = 0;
        list.place = 0;
        UiAnim_Set(UI_ANIM_LIST, &draw, &list);
        UiAnim_SetVisible(UI_ANIM_LIST, 1, 1);
        UiAnim_SetTarget(UI_ANIM_LIST, 1, pause_menu_state.cursor);
        break;
    case MENU_EV_IDLE:
        if (!(pause_menu_state.delay <= 0.0f)) {
            pause_menu_state.delay -= 1.0f;
        } else {
            PauseMenu_HandleInput(ev);
        }

        break;
    }
}

void PauseMenu_HandleInput(MenuEvent *ev) {
    UiAnim *anim;
    s32 i;
    s32 n;
    s32 next = pause_menu_state.cursor;

    if (ev->buttons & PAD_CIRCLE) {
        Snd_PlaySe(SE_MENU_SWITCH, ev->se_volume);
        switch (pause_menu_state.cursor) {
        case 0:
            ev->menu = MENU_ITEMS;
            break;
        case 1:
            ev->menu = MENU_EQUIP;
            break;
        case 2:
            ev->menu = MENU_DATABOOK;
            break;
        case 3:
            ev->menu = MENU_LOAD_CARD;
            MenuStack_Push(MENU_STATUS);
            Option_SetFirstSetup(0);
            break;
        case 4:
            ev->menu = MENU_OPTION;
            MenuStack_Push(MENU_STATUS);
            Option_SetFirstSetup(0);
            break;
        }

        pause_menu_state.delay = 0.0f;
        if (pause_menu_list_mode == 0) {
            UiAnim_Get(UI_ANIM_LIST, &anim);
            n = anim->draw.key_count;
            for (i = 0; i < n; i++) {
                pause_menu_state.pos[i] = anim->list.pos - (f32)i;
            }
        }

        pause_menu_list_mode = 1;
        ev->buttons = 0;
        ev->event = MENU_EV_LEAVE;
        UiAnim_SetVisible(UI_ANIM_LIST, 0, 0);
        pause_menu_leave_flag = 0;

        return;
    }

    if (ev->buttons & PAD_CROSS) {
        ev->menu = MENU_HUD;
        ev->buttons = 0;
        ev->event = MENU_EV_LEAVE;
        UiAnim_SetVisible(UI_ANIM_LIST, 0, 0);
        pause_menu_leave_flag = 0;
        pause_menu_list_mode = 3;
        Snd_PlaySe(SE_MENU_CLOSE, ev->se_volume);
        SndEmit_SetEnabled(1);
        SndCh_ResumePaused();

        return;
    }

    if (ev->buttons & PAD_UP) {
        next = pause_menu_state.cursor - 1;
    } else if (ev->buttons & PAD_DOWN) {
        next = pause_menu_state.cursor + 1;
    }

    if (UiAnim_SetTarget(UI_ANIM_LIST, 0, pause_menu_state.cursor) != 0) {
        if (pause_menu_state.cursor != next) {
            Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
        }

        pause_menu_list_mode = 0;
        pause_menu_state.cursor = (next + 5) % 5;
    }
}

const char *pause_menu_labels[8] = { "ITEM", "EQUIPMENT", "DATABOOK", "LOAD GAME", "OPTION" };

const char *PauseMenu_GetEntry(s32 entry) {
    if (entry < 0 || entry > 5) {
        return 0;
    }

    return pause_menu_labels[entry];
}

void Pause_DrawText(MenuEvent *ev) {
    UiColor color;

    *(u32 *)&color = 0x80808080;
    Text_Draw(320.0f, 200.0f, "\202o\202`\202t\202r\202d", TEXT_ALIGN_CENTER, color,
            1.0f); /* ＰＡＵＳＥ */
}

void Pause_HandleEvent(MenuEvent *ev) {
    if (ev->event == MENU_EV_ENTER) {
        PlayTime_Pause();
    }

    if (ev->event == MENU_EV_IDLE && ((ev->buttons & PAD_SELECT) || (ev->buttons & PAD_CROSS))) {
        Snd_PlaySe(SE_MENU_CLOSE, ev->se_volume);
        ev->menu = MENU_HUD;
        ev->buttons = 0;
        ev->event = MENU_EV_SWITCH;
        PlayTime_Resume();
    }
}

s32 pause_menu_ids[] = { 0, 1, 2, 3, 4, 0, 0, 0 };

UiAnimKey pause_menu_keys[] = { { -3.0f, 4006 }, { -2.0f, 4005 }, { -1.0f, 4004 }, { 0.0f, 4003 },
    { 1.0f, 4002 }, { 2.0f, 4001 }, { 3.0f, 4000 }, { 0.0f, 0 } };

UiAnimDraw pause_menu_draw = { 0, 5, 0, pause_menu_keys, 7, -3.0f, 0, 0 };
