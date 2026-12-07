#include "game/sound.h"
#include "game/ui.h"
#include "game/gfx.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/math.h"
#include "game/input_port.h"

#ifdef __clang__
/* Retail formats a %d with no argument. */
#pragma clang diagnostic ignored "-Wformat-insufficient-args"
#endif

void Menu_RestoreOptions(void) {
    Option_Load(&option_edit);
}

void Menu_SaveOptions(void) {
    Option_Store(&option_edit);
}

void Option_SetFirstSetup(s32 first_setup) {
    option_first_setup = first_setup != 0;
}

static void Option_UpdateQuitDialog(MenuEvent *ev);
static void Option_UpdateControllerPage(MenuEvent *ev);
static void Option_UpdateScreenPage(MenuEvent *ev);
static void Option_UpdateSoundPage(MenuEvent *ev);
static void Option_UpdateMainMenu(MenuEvent *ev);
static void Option_HandleEvent(MenuEvent *ev);
static void Option_SetupControllerPage(void);
static void Option_SetupScreenPage(void);
static s32 Option_ScreenRowElem(s32 row);
static s32 Option_SoundRowElem(s32 row);
static const char *Option_GetControllerLabel(s32 row);
static const char *Option_GetScreenLabel(s32 row);
static const char *Option_GetSoundLabel(s32 row);
static const char *Option_GetMainLabel(s32 row);
static void OptionProc_DrawKeyAssign(UiSpriteDraw *spr, s32 unused, u32 mode, s8 *data);
static void Option_DrawSliderValue(UiSpriteDraw *spr, u32 mode, s32 value);

UiAnimKey option_main_keys[] = { { -2.0f, 4000 }, { -1.0f, 4001 }, { 0.0f, 4002 }, { 1.0f, 4003 },
    { 2.0f, 4004 }, { 0.0f, 0 } };

UiAnimKey option_page_keys[] = { { -4.0f, 4000 }, { -3.0f, 4001 }, { -2.0f, 4002 }, { -1.0f, 4003 },
    { 0.0f, 4004 }, { 1.0f, 4005 }, { 1.5f, 4006 }, { 2.0f, 4007 } };

f32 option_key_assign_keys[] = { 0.0f, 5.745e-42f, 0.33f, 5.747e-42f, 0.67f, 5.748e-42f, 1.0f,
    5.75e-42f };

f32 option_screen_panel_keys[] = { 1.0f, 5.745e-42f, 1.33f, 5.747e-42f, 1.67f, 5.748e-42f, 2.0f,
    5.75e-42f };

s32 option_close_done;
s32 option_back_done;
OptionRows option_rows;
OptionMenu option_menu;
ArrowSwing option_arrow_swing;
f32 option_list_pos[4];
MenuDialog option_dialog;
GameOptions option_edit;
CardMenuState load_card_menu;
s32 option_first_setup;
UiColor option_setup_dim_color;
s32 option_list_mode;

void Option_Draw(MenuEvent *ev) {
    if (option_menu.page != OPTION_PAGE_MAIN) {
        option_frame_slide += 0.25f * (-1.0f - option_frame_slide);
    } else {
        option_frame_slide += 0.25f * -option_frame_slide;
    }

    if (!(option_frame_slide <= 0.0f)) {
        option_frame_slide = 0.0f;
    }

    Menu_ShowSwingLists(MENU_SWING_BOTTOM_RIGHT);
    if (option_menu.page == OPTION_PAGE_SOUND || option_menu.page == OPTION_PAGE_SCREEN ||
            option_menu.page == OPTION_PAGE_CONTROLLER) {
        Menu_ShowSwingLists(MENU_SWING_LEFT);
    }

    UiAnim_UpdateAll();
    switch (option_menu.page) {
    case OPTION_PAGE_MAIN:
        Ui_DrawScrollFrame(0, 1, 3, option_rows.sound_row);
        Ui_DrawScrollFrame(0, 1, 3, option_rows.screen_row);
        Ui_DrawScrollFrame(0, 1, 2, option_rows.controller_row);
        if (option_menu.page != OPTION_PAGE_CLOSING) {
            UiColor color;

            *(u32 *)&color = 0x80FFFFFF;
            Text_Draw(622.0f, 17.0f, Msg_GetText(option_menu.cursor + MSG_OPTION_HELP),
                    TEXT_ALIGN_RIGHT, color, 1.0f);
        }

        break;
    case OPTION_PAGE_SOUND: {
        u32 i;
        UiList *list;
        UiSpriteGroup *groups;

        Ui_DrawScrollFrame(1, 1, 3, option_rows.sound_row);
        list = MenuLayout_Get(LAYOUT_OPTION)->lists[1];
        groups = MenuLayout_GetGroups(LAYOUT_OPTION);
        for (i = 0; i < list->count; i++) {
            if (list->elems) {
                UiElem *elem = &list->elems[i];

                if (elem->id == 0x1005) {
                    Ui_DrawElem(elem, &groups[elem->group]);
                }
            }
        }

        if (option_menu.page != OPTION_PAGE_CLOSING) {
            UiColor color;

            *(u32 *)&color = 0x80FFFFFF;
            Text_Draw(622.0f, 17.0f, Msg_GetText(option_rows.sound_row + MSG_SOUND_HELP),
                    TEXT_ALIGN_RIGHT, color, 1.0f);
        }

        break;
    }
    case OPTION_PAGE_SCREEN: {
        u32 i;
        UiList *list;
        UiSpriteGroup *groups;

        Ui_DrawScrollFrame(1, 1, 3, option_rows.screen_row);
        list = MenuLayout_Get(LAYOUT_OPTION)->lists[3];
        groups = MenuLayout_GetGroups(LAYOUT_OPTION);
        for (i = 0; i < list->count; i++) {
            if (list->elems) {
                UiElem *elem = &list->elems[i];

                if (elem->id == 0x1068) {
                    Ui_DrawElem(elem, &groups[elem->group]);
                }
            }
        }

        if (option_menu.page != OPTION_PAGE_CLOSING) {
            UiColor color;

            *(u32 *)&color = 0x80FFFFFF;
            Text_Draw(622.0f, 17.0f, Msg_GetText(option_rows.screen_row + MSG_SCREEN_HELP),
                    TEXT_ALIGN_RIGHT, color, 1.0f);
        }

        break;
    }
    case OPTION_PAGE_CONTROLLER: {
        u32 i;
        UiList *list;
        UiSpriteGroup *groups;

        Ui_DrawScrollFrame(1, 1, 2, option_rows.controller_row);
        list = MenuLayout_Get(LAYOUT_OPTION)->lists[2];
        groups = MenuLayout_GetGroups(LAYOUT_OPTION);
        for (i = 0; i < list->count; i++) {
            if (list->elems) {
                UiElem *elem = &list->elems[i];

                if (elem->id == 0x1068) {
                    Ui_DrawElem(elem, &groups[elem->group]);
                }
            }
        }

        if (option_menu.page != OPTION_PAGE_CLOSING) {
            UiColor color;

            *(u32 *)&color = 0x80FFFFFF;
            Text_Draw(622.0f, 17.0f, Msg_GetText(option_rows.controller_row + MSG_CONTROLLER_HELP),
                    TEXT_ALIGN_RIGHT, color, 1.0f);
        }

        break;
    }
    case OPTION_PAGE_CLOSING:
        Ui_DrawScrollFrame(0, 1, 3, option_rows.sound_row);
        Ui_DrawScrollFrame(0, 1, 3, option_rows.screen_row);
        Ui_DrawScrollFrame(0, 1, 2, option_rows.controller_row);
        break;
    }

    Menu_DrawFrame(option_frame_slide, 1, 4 - option_first_setup, option_menu.cursor);
    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
}

void Option_DrawSetupBackground(MenuEvent *ev) {
    Qword rect;
    Qword uv;
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;

    rect = option_dim_rect[0];
    uv = option_dim_uv[0];
    if (option_first_setup != 0) {
        list = MenuLayout_Get(LAYOUT_TITLE)->lists[1];
        groups = MenuLayout_GetGroups(LAYOUT_TITLE);
        for (i = 0; i < list->count; i++) {
            Ui_DrawList(&list->elems[i], &groups[list->elems[i].group],
                    (UiDrawProc *)PressStartProc_DrawBg, (s32)(0));
        }

        Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
        if (ev->menu == MENU_TITLE) {
            if (option_setup_dim_color.c.a < 0xC) {
                option_setup_dim_color.c.a = 0;
            } else {
                option_setup_dim_color.c.a -= 0xC;
            }
        } else {
            option_setup_dim_color.c.a += 0xC;
            if (option_setup_dim_color.c.a > 0x60) {
                option_setup_dim_color.c.a = 0x60;
            }
        }

        Ui_DrawSpriteRotated(0, rect.f, uv.f, &option_setup_dim_color, 0.0f, 0);
        Ui_FlushSprites();
    }
}

const char *option_menu_labels[] = { "SOUND SETTING", "SCREEN SETTING",
    "CONTROLLER\012          SETTING", "QUIT GAME" };

const char *option_output_names[] = { "MONO", "STEREO", "Dolby ProLogic II", 0 };
const char *option_sound_labels[] = { "SOUND", "BGM VOLUME", "SE VOLUME", 0 };
const char *option_screen_labels[] = { "MOVE EFFECT", "SCREEN RATIO", "BRIGHTNESS", 0 };
const char *option_ratio_names[] = { "4:3", "16:9", "16:9(LB)", 0 };
const char *option_controller_labels[] = { "VIBRATION", "KEY ASSIGN" };

const char *option_control_type_names[] = { "\203^\203C\203v\202P", "\203^\203C\203v\202Q",
    "\203^\203C\203v\202R", "\203^\203C\203v\202R\201E\203\212\203o\201[\203X",
    "\203^\203C\203v\202S", "\203^\203C\203v\202S\201E\203\212\203o\201[\203X", 0, 0 };

const char *option_key_names[] = { "\210\332\223\256", "\210\332\223\256\201E\220\371\211\361",
    "\210\332\223\256\201E\216\213\223_", "\220\371\211\361",
    "\215\266\225\275\215s\210\332\223\256", "\211E\225\275\215s\210\332\223\256",
    "\216\213\223_\217\343", "\216\213\223_\211\272", "\226\202\226@",
    "\225\220\212\355\225\317\215X", "\203C\203x\203\223\203g", "\203\201\203j\203\205\201[",
    "\203V\203\207\201[\203g\203J\203b\203g", "\203|\201[\203Y", "", "\215U\214\202",
    "\215U\214\202\201E\012\217e\211\360\217\234", "\215U\214\202\201E\224\255\216\313",
    "\215U\214\202", "\220\371\211\361\201E\216\213\223_", "\215\266\220\371\211\361",
    "\211E\220\371\211\361", 0, 0 };

const char *option_on_off[] = { "ON", "OFF" };

/* the label each key-assign element (ids 200..212) shows, per control type */
const s8 option_key_map[][13] = { { 4, 6, 5, 7, 8, 9, 10, 11, 1, 1, 13, 12, 15 },
    { 20, 6, 21, 7, 8, 9, 10, 11, 0, 0, 13, 12, 15 },
    { 16, 18, 17, 18, 8, 9, 10, 11, 1, 1, 13, 12, 2 },
    { 16, 18, 17, 18, 8, 9, 10, 11, 1, 1, 13, 12, 2 },
    { 16, 18, 17, 18, 8, 9, 10, 11, 0, 0, 13, 12, 19 },
    { 16, 18, 17, 18, 8, 9, 10, 11, 0, 0, 13, 12, 19 } };

void Option_Update(MenuEvent *ev) {
    Option_HandleEvent(ev);
    if (ev->event == MENU_EV_IDLE) {
        switch (option_menu.page) {
        case OPTION_PAGE_MAIN:
            if (option_first_setup != 0) {
                ev->help = 4;
            } else {
                ev->help = 0;
            }

            Option_UpdateMainMenu(ev);
            break;
        case OPTION_PAGE_SOUND:
            ev->help = 1;
            Option_UpdateSoundPage(ev);
            break;
        case OPTION_PAGE_SCREEN:
            ev->help = 2;
            Option_UpdateScreenPage(ev);
            break;
        case OPTION_PAGE_CONTROLLER:
            ev->help = 3;
            Option_UpdateControllerPage(ev);
            break;
        case OPTION_PAGE_QUIT:
            Option_UpdateQuitDialog(ev);
            break;
        case OPTION_PAGE_CLOSING:
            if (!(option_menu.time <= 12.0f)) {
                if (option_menu.flags.f.b1) {
                    ev->flags.f.exit_to_title = 1;
                } else {
                    ev->menu = MenuStack_Pop();
                    ev->buttons = 0;
                    ev->event = MENU_EV_LEAVE;
                }

                UiAnim_SetVisible(UI_ANIM_OPTION_MAIN, 0, 0);
            }

            break;
        }
    }
}

static void Option_UpdateQuitDialog(MenuEvent *ev) {
    s32 buttons;
    s32 volume;

    UiAnim_SetTarget(UI_ANIM_OPTION_MAIN, 0, option_menu.cursor);
    if (option_menu.time <= 10.0f) {
        return;
    }

    buttons = ev->buttons;
    if (buttons & PAD_CIRCLE) {
        Snd_StopAll();
        Snd_PlaySe(SE_MENU_SWITCH, ev->se_volume);
        ev->dialog = MENU_DIALOG_CLOSING;
        ev->modal = 0;
        option_menu.page = OPTION_PAGE_CLOSING;
        option_menu.time = 0;
        option_menu.flags.f.b1 = 1;
        if (option_menu.flags.f.b4) {
            volume = option_edit.se_level * 2;
            if (volume > 0x7F) {
                volume = 0x7F;
            }

            Snd_SetSeVolume(volume);
            Snd_QueuePortVolume();
        } else {
            Snd_SetSeVolume(SE_VOLUME_MAX);
        }
    } else if (buttons & PAD_CROSS) {
        Snd_PlaySe(SE_MENU_DECIDE, ev->se_volume);
        ev->dialog = MENU_DIALOG_CLOSING;
        ev->modal = 0;
        option_list_mode = 2;
        option_menu.page = OPTION_PAGE_MAIN;
    }

    UiAnim_SetTarget(UI_ANIM_OPTION_MAIN, 0, option_menu.cursor);
}

static void Option_UpdateControllerPage(MenuEvent *ev) {
    s32 cur;
    u32 prev;
    s32 buttons;

    cur = option_rows.controller_row;
    prev = cur;
    UiAnim_SetTarget(UI_ANIM_OPTION_MAIN, 0, option_menu.cursor);
    if (option_menu.time > 20.0f) {
        UiAnim_SetVisible(UI_ANIM_OPTION_ROWS, 1, 0);
        UiAnim_SetVisible(UI_ANIM_OPTION_VALUES, 1, 0);
    } else {
        return;
    }

    if (UiAnim_IsDone(UI_ANIM_OPTION_ROWS)) {
        buttons = ev->buttons;
        switch (option_rows.controller_row) {
        case 0:
            if (buttons & PAD_RIGHT) {
                option_edit.vibration = !option_edit.vibration;
                Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
            }

            if (ev->buttons & PAD_LEFT) {
                option_edit.vibration = !option_edit.vibration;
                Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
            }

            break;
        case 1:
            if (buttons & PAD_RIGHT) {
                if (option_edit.control_type < CONTROL_TYPE_COUNT - 1) {
                    option_edit.control_type++;
                } else {
                    option_edit.control_type = CONTROL_TYPE_1;
                }

                Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
            }

            if (ev->buttons & PAD_LEFT) {
                if (option_edit.control_type > CONTROL_TYPE_1) {
                    option_edit.control_type--;
                } else {
                    option_edit.control_type = CONTROL_TYPE_4_REVERSE;
                }

                Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
            }

            break;
        }
    }

    if (ev->buttons & PAD_CROSS) {
        if (UiAnim_SetTarget(UI_ANIM_OPTION_ROWS, 1, -4.0f) &&
                UiAnim_SetTarget(UI_ANIM_OPTION_VALUES, 1, 0.0f)) {
            Snd_PlaySe(SE_MENU_DECIDE, ev->se_volume);
            option_menu.page = OPTION_PAGE_MAIN;
            option_list_mode = 2;

            return;
        }
    }

    buttons = ev->buttons;
    if (buttons & PAD_UP) {
        option_arrow_swing.angle = 0;
        cur--;
        option_arrow_swing.dx_neg = 0;
        option_arrow_swing.dx = 0;
        ev->buttons &= ~PAD_UP;
    } else if (buttons & PAD_DOWN) {
        option_arrow_swing.angle = 0;
        cur++;
        option_arrow_swing.dx_neg = 0;
        option_arrow_swing.dx = 0;
        ev->buttons &= ~PAD_DOWN;
    }

    if (!UiAnim_SetTarget(UI_ANIM_OPTION_ROWS, 0, option_rows.controller_row)) {
        option_rows.controller_row = prev;

        return;
    }

    if (option_rows.controller_row != cur) {
        Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
    }

    option_rows.controller_row = (cur + 2) % 2;
    UiAnim_SetTarget(UI_ANIM_OPTION_VALUES, 0, option_rows.controller_row);
}

static void Option_UpdateScreenPage(MenuEvent *ev) {
    s32 cur;
    u32 prev;
    s32 buttons;

    cur = option_rows.screen_row;
    prev = cur;
    UiAnim_SetTarget(UI_ANIM_OPTION_MAIN, 0, option_menu.cursor);
    if (option_menu.time > 20.0f) {
        UiAnim_SetVisible(UI_ANIM_OPTION_ROWS, 1, 0);
        UiAnim_SetVisible(UI_ANIM_OPTION_VALUES, 1, 0);
    } else {
        return;
    }

    if (UiAnim_IsDone(UI_ANIM_OPTION_ROWS)) {
        switch (option_rows.screen_row) {
        case 0:
            if (ev->buttons & PAD_RIGHT) {
                option_edit.move_effect = !option_edit.move_effect;
                Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
            }

            if (ev->buttons & PAD_LEFT) {
                option_edit.move_effect = !option_edit.move_effect;
                Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
            }

            break;
        case 1:
            if (ev->buttons & PAD_RIGHT) {
                if (option_edit.screen_ratio < 2) {
                    option_edit.screen_ratio++;
                } else {
                    option_edit.screen_ratio = 0;
                }

                Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
            }

            if (ev->buttons & PAD_LEFT) {
                if (option_edit.screen_ratio > 0) {
                    option_edit.screen_ratio--;
                } else {
                    option_edit.screen_ratio = 2;
                }

                Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
            }

            break;
        case 2:
            if ((ev->buttons & PAD_RIGHT) && option_edit.brightness < 0x40) {
                Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
                option_edit.brightness++;
            }

            if ((ev->buttons & PAD_LEFT) && option_edit.brightness > 0) {
                Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
                option_edit.brightness--;
            }

            break;
        }
    }

    if (ev->buttons & PAD_CROSS) {
        if (UiAnim_SetTarget(UI_ANIM_OPTION_ROWS, 1, -4.0f) &&
                UiAnim_SetTarget(UI_ANIM_OPTION_VALUES, 1, 1.0f)) {
            Snd_PlaySe(SE_MENU_DECIDE, ev->se_volume);
            option_menu.page = OPTION_PAGE_MAIN;
            option_list_mode = 2;

            return;
        }
    }

    buttons = ev->buttons;
    if (buttons & PAD_UP) {
        option_arrow_swing.angle = 0;
        cur--;
        option_arrow_swing.dx_neg = 0;
        option_arrow_swing.dx = 0;
        ev->buttons &= ~PAD_UP;
    } else if (buttons & PAD_DOWN) {
        option_arrow_swing.angle = 0;
        cur++;
        option_arrow_swing.dx_neg = 0;
        option_arrow_swing.dx = 0;
        ev->buttons &= ~PAD_DOWN;
    }

    if (!UiAnim_SetTarget(UI_ANIM_OPTION_ROWS, 0, option_rows.screen_row)) {
        option_rows.screen_row = prev;

        return;
    }

    if (option_rows.screen_row != cur) {
        Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
    }

    option_rows.screen_row = (cur + 3) % 3;
    UiAnim_SetTarget(UI_ANIM_OPTION_VALUES, 0, option_rows.screen_row);
}

static void Option_UpdateSoundPage(MenuEvent *ev) {
    s32 cur;
    u32 prev;
    s32 buttons;
    s32 volume;

    cur = option_rows.sound_row;
    prev = cur;
    UiAnim_SetTarget(UI_ANIM_OPTION_MAIN, 0, option_menu.cursor);
    if (option_menu.time <= 20.0f) {
        return;
    }

    if (option_menu.flags.f.b5) {
        if (Snd_CountActiveVoices()) {
            UiAnim_SetVisible(UI_ANIM_OPTION_ROWS, 1, 0);
            UiAnim_SetTarget(UI_ANIM_OPTION_ROWS, 0, option_rows.sound_row);

            return;
        }

        option_menu.flags.f.b5 = 0;
    }

    if (UiAnim_IsDone(UI_ANIM_OPTION_ROWS)) {
        switch (option_rows.sound_row) {
        case 0:
            if (ev->buttons & PAD_RIGHT) {
                option_edit.output_mode++;
                Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
            }

            if (ev->buttons & PAD_LEFT) {
                if (option_edit.output_mode > SND_OUTPUT_MONO) {
                    option_edit.output_mode--;
                } else {
                    option_edit.output_mode = SND_OUTPUT_DOLBY;
                }

                Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
            }

            option_edit.output_mode = option_edit.output_mode % 3u;
            switch (option_edit.output_mode) {
            case SND_OUTPUT_MONO:
                Snd_SetOutputMode(SND_OUTPUT_MONO);
                break;
            case SND_OUTPUT_STEREO:
                Snd_SetOutputMode(SND_OUTPUT_STEREO);
                break;
            case SND_OUTPUT_DOLBY:
                Snd_SetOutputMode(SND_OUTPUT_DOLBY);
                break;
            }

            break;
        case 1:
            if ((ev->buttons & PAD_RIGHT) && option_edit.bgm_level < 0x40) {
                Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
                option_edit.bgm_level++;
            }

            if ((ev->buttons & PAD_LEFT) && option_edit.bgm_level > 0) {
                Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
                option_edit.bgm_level--;
            }

            volume = option_edit.bgm_level * 2;
            if (volume > 0x7F) {
                volume = 0x7F;
            }

            Snd_SetBgmVolume(volume);
            break;
        case 2:
            if ((ev->buttons & PAD_RIGHT) && option_edit.se_level < 0x40) {
                Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
                option_edit.se_level++;
            }

            if ((ev->buttons & PAD_LEFT) && option_edit.se_level > 0) {
                Snd_PlaySe(SE_MENU_CHANGE, ev->se_volume);
                option_edit.se_level--;
            }

            volume = option_edit.se_level * 2;
            if (volume > 0x7F) {
                volume = 0x7F;
            }

            Snd_SetSeVolume(volume);
            break;
        }
    }

    if (ev->buttons & PAD_CROSS) {
        if (UiAnim_SetTarget(UI_ANIM_OPTION_ROWS, 1, -4.0f)) {
            Snd_PlaySe(SE_MENU_DECIDE, ev->se_volume);
            option_menu.page = OPTION_PAGE_MAIN;
            option_list_mode = 2;

            return;
        }
    }

    buttons = ev->buttons;
    if (buttons & PAD_UP) {
        option_arrow_swing.angle = 0;
        cur--;
        option_arrow_swing.dx_neg = 0;
        option_arrow_swing.dx = 0;
        ev->buttons &= ~PAD_UP;
    } else if (buttons & PAD_DOWN) {
        option_arrow_swing.angle = 0;
        cur++;
        option_arrow_swing.dx_neg = 0;
        option_arrow_swing.dx = 0;
        ev->buttons &= ~PAD_DOWN;
    }

    if (!UiAnim_SetTarget(UI_ANIM_OPTION_ROWS, 0, option_rows.sound_row)) {
        option_rows.sound_row = prev;

        return;
    }

    if (cur != option_rows.sound_row) {
        Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
    }

    option_rows.sound_row = (cur + 3) % 3;
}

static inline void Option_SaveListPosInline(void) {
    UiAnim *anim;
    s32 i;
    s32 count;

    UiAnim_Get(UI_ANIM_OPTION_MAIN, &anim);
    count = anim->draw.key_count;
    for (i = 0; i < count; i++) {
        option_list_pos[i] = anim->list.pos - i;
    }
}

static void Option_UpdateMainMenu(MenuEvent *ev) {
    s32 cur;
    s32 next;
    s32 buttons;
    s32 v;
    UiAnimDraw draw;
    UiAnimList list;

    option_dialog.on_ready = 0;
    option_dialog.msg = MSG_QUIT_GAME;
    option_dialog.prompt = MENU_PROMPT_OK_CANCEL;
    option_dialog.scale = 1.0f;
    option_dialog.on_draw = 0;
    cur = option_menu.cursor;
    next = cur;
    if (!option_menu.flags.f.b3) {
        buttons = ev->buttons;
        if (buttons & PAD_CIRCLE) {
            Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
            switch (option_menu.cursor) {
            case 0:
                option_menu.page = OPTION_PAGE_SOUND;
                option_rows.sound_row = 0;
                draw = option_sound_draw;
                list.keys = option_sound_ids;
                list.count = 3;
                list.lookup = (void *(*)(s32))Option_GetSoundLabel;
                list.elem_of = Option_SoundRowElem;
                list.step = 0;
                list.place = 0;
                list.pos = option_page_keys[0].t;
                UiAnim_Set(UI_ANIM_OPTION_ROWS, &draw, &list);
                UiAnim_SetTarget(UI_ANIM_OPTION_ROWS, 0, 0.0f);
                UiAnim_SetVisible(UI_ANIM_OPTION_ROWS, 0, 0);
                option_menu.flags.f.b4 = 1;
                option_menu.flags.f.b5 = 1;
                v = option_edit.se_level * 2;
                if (v > 0x7F) {
                    v = 0x7F;
                }

                Snd_SetAllPortVolume(0x7F);
                Snd_SetSeVolume(v);
                break;
            case 1:
                option_menu.page = OPTION_PAGE_SCREEN;
                option_rows.screen_row = 0;
                Option_SetupScreenPage();
                break;
            case 2:
                option_menu.page = OPTION_PAGE_CONTROLLER;
                option_rows.controller_row = 0;
                Option_SetupControllerPage();
                break;
            case 3:
                option_menu.page = OPTION_PAGE_QUIT;
                MenuDialog_Open(&option_dialog);
                ev->dialog = MENU_DIALOG_OPEN;
                break;
            }

            option_menu.time = 0.0f;
            if (option_list_mode == 0) {
                Option_SaveListPosInline();
            }

            option_list_mode = 1;

            return;
        } else if (buttons & PAD_CROSS) {
            Snd_PlaySe(SE_MENU_SWITCH, ev->se_volume);
            option_menu.time = 0.0f;
            option_menu.page = OPTION_PAGE_CLOSING;
            if (option_list_mode == 0) {
                Option_SaveListPosInline();
            }

            option_list_mode = 3;
            UiAnim_SetVisible(UI_ANIM_OPTION_MAIN, 0, 1);
            Strm_SetFadeStep(-0x666);
            if (option_menu.flags.f.b4) {
                v = option_edit.se_level * 2;
                if (v > 0x7F) {
                    v = 0x7F;
                }

                Snd_SetSeVolume(v);
                Snd_QueuePortVolume();
            } else {
                Snd_SetSeVolume(SE_VOLUME_MAX);
            }

            return;
        } else if (buttons & PAD_UP) {
            if (option_list_mode == 0) {
                next = cur - 1;
                ev->buttons = buttons & ~PAD_UP;
            }
        } else if (buttons & PAD_DOWN) {
            if (option_list_mode == 0) {
                next = cur + 1;
                ev->buttons = buttons & ~PAD_DOWN;
            }
        }
    }

    if (!UiAnim_SetTarget(UI_ANIM_OPTION_MAIN, 0, option_menu.cursor)) {
        option_menu.cursor = cur;

        return;
    }

    if (next != option_menu.cursor) {
        Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
    }

    v = 4 - option_first_setup;
    option_menu.cursor = (next + v) % v;
}

static void Option_HandleEvent(MenuEvent *ev) {
    UiAnimDraw draw;
    UiAnimList list;

    switch (ev->event) {
    case MENU_EV_ENTER:
        option_menu.time = 0.0f;
        option_menu.page = OPTION_PAGE_MAIN;
        option_menu.cursor = 1;
        option_arrow_swing.angle = 0;
        option_arrow_swing.dx_neg = 0.0f;
        option_arrow_swing.dx = 0.0f;
        option_menu.flags.f.b2 = 0;
        option_menu.flags.f.b1 = 0;
        option_menu.flags.f.b4 = 0;
        option_menu.flags.f.b5 = 1;
        option_list_mode = 0;
        draw = option_main_draw;
        draw.t = option_main_keys[0].t;
        list.keys = option_main_ids;
        list.count = 4 - option_first_setup;
        list.lookup = (void *(*)(s32))Option_GetMainLabel;
        list.pos = option_main_keys[0].t;
        list.elem_of = 0;
        list.step = 0;
        list.place = Option_LerpLayout;
        UiAnim_Set(UI_ANIM_OPTION_MAIN, &draw, &list);
        UiAnim_SetTarget(UI_ANIM_OPTION_MAIN, 0, 0.0f);
        UiAnim_SetVisible(UI_ANIM_OPTION_MAIN, 0, 1);
        if (option_first_setup) {
            MenuDialog_Init(&option_dialog, MSG_OPTION_SETUP, MENU_PROMPT_OK,
                    Option_CloseSetupNotice, 0, 1.0f);
            MenuDialog_Open(&option_dialog);
            option_menu.flags.f.b3 = 1;
            ev->dialog = MENU_DIALOG_OPEN;
        }

        if (option_first_setup) {
            ev->help = 4;
        } else {
            ev->help = 0;
        }

        break;
    case MENU_EV_ENTERING:
        break;
    case MENU_EV_READY:
        UiAnim_SetVisible(UI_ANIM_OPTION_MAIN, 1, 1);
        break;
    case MENU_EV_IDLE:
        break;
    case MENU_EV_LEAVE:
        break;
    case MENU_EV_LEAVING:
        break;
    case MENU_EV_LEFT:
        Strm_Stop();
        break;
    }

    option_menu.time += 1.0f;
    option_arrow_swing.angle += 5;
    option_arrow_swing.angle %= 180;
    option_arrow_swing.dx = 10.0f * sinf(PI * option_arrow_swing.angle / 180.0f);
    option_arrow_swing.dx_neg = -10.0f * sinf(PI * option_arrow_swing.angle / 180.0f);
}

static void Option_SetupControllerPage(void) {
    UiAnimDraw draw;
    UiAnimList list;

    draw = option_controller_draw;
    list.keys = option_controller_ids;
    list.count = 2;
    list.lookup = (void *(*)(s32))Option_GetControllerLabel;
    list.pos = option_page_keys[0].t;
    list.elem_of = 0;
    list.step = 0;
    list.place = 0;
    UiAnim_Set(UI_ANIM_OPTION_ROWS, &draw, &list);
    UiAnim_SetTarget(UI_ANIM_OPTION_ROWS, 0, 0.0f);
    UiAnim_SetVisible(UI_ANIM_OPTION_ROWS, 0, 0);
    draw.t = 0;
    draw.proc = (UiDrawProc *)OptionProc_DrawKeyAssign;
    draw.elem = 8;
    draw.keys = (UiAnimKey *)option_key_assign_keys;
    draw.key_count = 4;
    list.keys = &option_key_assign_id;
    list.count = 1;
    list.lookup = 0;
    list.pos = option_key_assign_keys[0];
    list.elem_of = 0;
    UiAnim_Set(UI_ANIM_OPTION_VALUES, &draw, &list);
    UiAnim_SetTarget(UI_ANIM_OPTION_VALUES, 0, 1.0f);
    UiAnim_SetVisible(UI_ANIM_OPTION_VALUES, 0, 0);
}

static void Option_SetupScreenPage(void) {
    UiAnimDraw draw;
    UiAnimList list;

    draw = option_screen_draw;
    list.keys = option_screen_ids;
    list.count = 3;
    list.lookup = (void *(*)(s32))Option_GetScreenLabel;
    list.pos = option_page_keys[0].t;
    list.elem_of = Option_ScreenRowElem;
    list.step = 0;
    list.place = 0;
    UiAnim_Set(UI_ANIM_OPTION_ROWS, &draw, &list);
    UiAnim_SetTarget(UI_ANIM_OPTION_ROWS, 0, 0.0f);
    UiAnim_SetVisible(UI_ANIM_OPTION_ROWS, 0, 0);
    draw.elem = 8;
    draw.t = 1.0f;
    draw.keys = (UiAnimKey *)option_screen_panel_keys;
    draw.key_count = 4;
    list.keys = &option_screen_panel_id;
    list.count = 1;
    list.lookup = 0;
    list.pos = option_screen_panel_keys[0];
    list.elem_of = 0;
    UiAnim_Set(UI_ANIM_OPTION_VALUES, &draw, &list);
    UiAnim_SetTarget(UI_ANIM_OPTION_VALUES, 0, 1.0f);
    UiAnim_SetVisible(UI_ANIM_OPTION_VALUES, 0, 0);
}

static s32 Option_ScreenRowElem(s32 row) {
    switch (row) {
    case 0:
    case 1:
        return 4;
    case 2:
        return 0;
    }

    return 0;
}

static s32 Option_SoundRowElem(s32 row) {
    switch (row) {
    case 0:
        return 0;
    case 1:
    case 2:
        return 8;
    }

    return 0;
}

static const char *Option_GetControllerLabel(s32 row) {
    switch (row) {
    case 0:
    case 1:
        return option_controller_labels[row];
    }

    return 0;
}

static const char *Option_GetScreenLabel(s32 row) {
    switch (row) {
    case 0:
    case 1:
    case 2:
        return option_screen_labels[row];
    }

    return 0;
}

static const char *Option_GetSoundLabel(s32 row) {
    switch (row) {
    case 0:
    case 1:
    case 2:
        return option_sound_labels[row];
    }

    return 0;
}

static const char *Option_GetMainLabel(s32 row) {
    switch (row) {
    case 0:
    case 1:
    case 2:
    case 3:
        return option_menu_labels[row];
    }

    return 0;
}

static void OptionProc_DrawKeyAssign(UiSpriteDraw *spr, s32 unused, u32 mode, s8 *data) {
    Mtx2 xform;
    UiColor color;
    s32 label;
    s32 spacing;
    const char **str;
    f32 scale;
    s32 on;

    on = *(s32 *)(data + 8);
    xform = option_key_assign_identity;
    if (on != 0) {
        if (mode < 200) {
            xform.x = spr->x;
            xform.y = spr->y;
            Ui_DrawSprite(spr->tex, spr->rect.f, spr->uv.v, &spr->color, &xform, 0);
        } else if (mode == 301) {
            if (option_edit.control_type == CONTROL_TYPE_1 ||
                    option_edit.control_type == CONTROL_TYPE_2) {
                xform.x = spr->x;
                xform.y = spr->y;
                Ui_DrawSprite(spr->tex, spr->rect.f, spr->uv.v, &spr->color, &xform, 0);
            }
        } else if (mode == 300) {
            if ((u32)(option_edit.control_type - CONTROL_TYPE_3) <= 2 ||
                    option_edit.control_type == CONTROL_TYPE_4_REVERSE) {
                xform.x = spr->x;
                xform.y = spr->y;
                Ui_DrawSprite(spr->tex, spr->rect.f, spr->uv.v, &spr->color, &xform, 0);
            }
        } else {
            label = option_key_map[option_edit.control_type][mode - 200];
            spacing = -2;
            if (label == 16) {
                scale = 0.95f;
            } else {
                scale = 1.0f;
            }

            color.w = 0x80808080;
            color.b[3] = spr->color.b[3] * 2;
            spr->top += 1.0f;
            str = &option_key_names[label];
            if (strlen(*str) > 8) {
                if (label == 1) {
                    spacing = -3;
                }

                if (label == 4 || label == 5) {
                    spacing = -7;
                }

                Text_DrawSpaced(
                        spr->left, spr->top, spacing, *str, TEXT_ALIGN_CENTER, color, scale);
            } else {
                Text_Draw(spr->left, spr->top, *str, TEXT_ALIGN_CENTER, color, 1.0f);
            }
        }
    }
}

static void OptionProc_DrawControllerRow(
        UiSpriteDraw *spr, s32 unused, u32 mode, UiAnimEntry *entry) {
    UiColor color;
    Mtx2 xform;
    char *label;
    s32 settled;
    UiSprite *sprite;

    label = entry->data;
    xform = option_controller_identity;
    color.c.r = color.c.g = color.c.b = 0x80;
    color.c.a = 0x40;
    if (label != 0) {
        if (mode < 0xC8) {
            xform.x = spr->x;
            xform.y = spr->y;
            color = spr->color;
            Ui_DrawSprite(spr->tex, spr->rect.f, spr->uv.v, &color, &xform, 0);

            return;
        }

        settled = UiAnim_IsDone(UI_ANIM_OPTION_ROWS);
        switch (mode) {
        case 0xC8:
            if (entry->id == 0xFA4) {
                sprite = MenuLayout_GetGroups(LAYOUT_RES)[18].sprites;
                xform.x = spr->left;
                xform.y = spr->top;
                Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &spr->color, &xform, 0);
            }

            break;
        case 0xC9:
            color.w = 0x80808080;
            color.c.a = spr->color.c.a * 2;
            Text_Draw(spr->left, spr->top, label, TEXT_ALIGN_LEFT, color, 0.83333331f);
            break;
        case 0xCA:
            color.w = 0x80808080;
            color.c.a = spr->color.c.a * 2;
            if (entry->key == 0) {
                Text_Draw(spr->left, spr->top, option_on_off[!option_edit.vibration],
                        TEXT_ALIGN_CENTER, color, 0.83333331f);
            } else if (entry->key == 1) {
                Text_Draw(spr->left, spr->top, option_control_type_names[option_edit.control_type],
                        TEXT_ALIGN_CENTER, color, 0.83333331f);
            }

            break;
        case 0xCB:
            if (settled != 0 && entry->id == 0xFA4) {
                sprite = &MenuLayout_GetGroups(LAYOUT_RES)[16].sprites[1];
                xform.x = spr->left + option_arrow_swing.dx_neg;
                xform.y = spr->top;
                Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &color, &xform, 1);
            }

            break;
        case 0xCC:
            if (settled != 0 && entry->id == 0xFA4) {
                sprite = MenuLayout_GetGroups(LAYOUT_RES)[16].sprites;
                xform.x = spr->left + option_arrow_swing.dx;
                xform.y = spr->top;
                Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &color, &xform, 1);
            }

            break;
        case 0x190:
            xform.x = spr->x;
            xform.y = spr->y;
            Ui_DrawSprite(spr->tex, spr->rect.f, spr->uv.v, &spr->color, &xform, 0);
            break;
        }
    }
}

static void OptionProc_DrawScreenRow(UiSpriteDraw *spr, s32 unused, u32 mode, UiAnimEntry *entry) {
    UiColor color;
    Mtx2 xform;
    char *label;
    s32 value;
    s32 settled;
    UiSprite *sprite;

    label = entry->data;
    xform = option_screen_identity;
    value = 0x40;
    color.c.r = color.c.g = color.c.b = 0x80;
    color.c.a = value;
    if (label != 0) {
        if (mode < 0xC8) {
            xform.x = spr->x;
            xform.y = spr->y;
            Ui_DrawSprite(spr->tex, spr->rect.f, spr->uv.v, &spr->color, &xform, 0);

            return;
        }

        if (entry->key == 2) {
            value = option_edit.brightness;
        }

        settled = UiAnim_IsDone(UI_ANIM_OPTION_ROWS);
        switch (mode) {
        case 0xC8:
            if (entry->id == 0xFA4) {
                sprite = MenuLayout_GetGroups(LAYOUT_RES)[18].sprites;
                xform.x = spr->left;
                xform.y = spr->top;
                Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &spr->color, &xform, 0);
            }

            break;
        case 0xC9:
            color.w = 0x80808080;
            color.c.a = spr->color.c.a * 2;
            Text_Draw(spr->left, spr->top, label, TEXT_ALIGN_LEFT, color, 0.83333331f);
            break;
        case 0xCA:
            color.w = 0x80808080;
            color.c.a = spr->color.c.a * 2;
            if (entry->key == 0) {
                Text_Draw(spr->left, spr->top, option_on_off[!option_edit.move_effect],
                        TEXT_ALIGN_CENTER, color, 0.83333331f);
            } else if (entry->key == 1) {
                Text_Draw(spr->left, spr->top, option_ratio_names[option_edit.screen_ratio],
                        TEXT_ALIGN_CENTER, color, 0.83333331f);
            }

            break;
        case 0xCB:
            if (settled != 0 && entry->id == 0xFA4) {
                sprite = &MenuLayout_GetGroups(LAYOUT_RES)[16].sprites[1];
                xform.x = spr->left + option_arrow_swing.dx_neg;
                xform.y = spr->top;
                Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &color, &xform, 1);
            }

            break;
        case 0xCC:
            if (settled != 0 && entry->id == 0xFA4) {
                sprite = MenuLayout_GetGroups(LAYOUT_RES)[16].sprites;
                xform.x = spr->left + option_arrow_swing.dx;
                xform.y = spr->top;
                Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &color, &xform, 1);
            }

            break;
        }

        Option_DrawSliderValue(spr, mode, value);
    }
}

static void OptionProc_DrawSoundRow(UiSpriteDraw *spr, s32 unused, u32 mode, UiAnimEntry *entry) {
    UiColor color;
    Mtx2 xform;
    char *label;
    s32 value;
    s32 settled;
    UiSprite *sprite;

    label = entry->data;
    xform = option_sound_identity;
    value = 0x40;
    color.c.r = color.c.g = color.c.b = 0x80;
    color.c.a = value;
    if (label != 0) {
        if (mode < 0xC8) {
            xform.x = spr->x;
            xform.y = spr->y;
            Ui_DrawSprite(spr->tex, spr->rect.f, spr->uv.v, &spr->color, &xform, 0);

            return;
        }

        if (entry->key == 1) {
            value = option_edit.bgm_level;
        }

        if (entry->key == 2) {
            value = option_edit.se_level;
        }

        settled = UiAnim_IsDone(UI_ANIM_OPTION_ROWS);
        switch (mode) {
        case 0xC8:
            if (entry->id == 0xFA4) {
                sprite = MenuLayout_GetGroups(LAYOUT_RES)[18].sprites;
                xform.x = spr->left;
                xform.y = spr->top;
                Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &spr->color, &xform, 0);
            }

            break;
        case 0xC9:
            color.w = 0x80808080;
            color.c.a = spr->color.c.a * 2;
            Text_Draw(spr->left, spr->top, label, TEXT_ALIGN_LEFT, color, 0.83333331f);
            break;
        case 0xCA:
            color.w = 0x80808080;
            color.c.a = spr->color.c.a * 2;
            Text_Draw(spr->left, spr->top, option_output_names[option_edit.output_mode],
                    TEXT_ALIGN_CENTER, color, 0.83333331f);
            break;
        case 0xCB:
            if (settled != 0 && entry->id == 0xFA4) {
                sprite = &MenuLayout_GetGroups(LAYOUT_RES)[16].sprites[1];
                xform.x = spr->left + option_arrow_swing.dx_neg;
                xform.y = spr->top;
                Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &color, &xform, 1);
            }

            break;
        case 0xCC:
            if (settled != 0 && entry->id == 0xFA4) {
                sprite = MenuLayout_GetGroups(LAYOUT_RES)[16].sprites;
                xform.x = spr->left + option_arrow_swing.dx;
                xform.y = spr->top;
                Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &color, &xform, 1);
            }

            break;
        }

        Option_DrawSliderValue(spr, mode, value);
    }
}

static void OptionProc_DrawMainRow(UiSpriteDraw *spr, s32 unused, u32 mode, UiAnimEntry *entry) {
    Mtx2 xform;
    UiColor color;
    char *label;

    label = entry->data;
    xform = option_main_identity;
    if (label == 0) {
        return;
    }

    if (mode < 200) {
        xform.x = spr->x;
        xform.y = spr->y;
        color = spr->color;
        if (option_menu.page != OPTION_PAGE_MAIN && entry->id == 0xFA2) {
            color.c.r = color.c.g = color.c.b = 0x40;
        }

        Ui_DrawSprite(spr->tex, spr->rect.f, spr->uv.v, &color, &xform, mode);

        return;
    }

    switch (mode) {
    case 200:
        color.w = 0x80808080;
        color.c.a = spr->color.c.a * 2;
        spr->top += 4.0f;
        if (strlen((void *)label) < 16) {
            spr->top += 9.0f;
        }

        Text_Draw(spr->left, spr->top, label, TEXT_ALIGN_LEFT, color, 0.83333331f);
        break;
    }
}

static void Option_DrawSliderValue(UiSpriteDraw *spr, u32 mode, s32 value) {
    UiColor color;
    Mtx2 xform;
    Float4 saved_uv;
    Float4 saved_rect;
    char buf[1024];
    f32 fill;

    xform = option_slider_identity;
    switch (mode) {
    case 0xCD:
        color.c.b = 0x40;
        color.c.r = 0x40;
        color.c.a = 0x40;
        fill = 0.015625f * value;
        color.c.g = 0x60;
        Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
        Ui_FlushSprites();
        GsPkt_BeginAD();
        GsPkt_SetReg(0x42, 0x48);
        GsPkt_Flush();
        xform.x = spr->x;
        xform.y = spr->y;
        saved_uv = spr->uv;
        saved_rect = spr->rect.f4;
        spr->uv.v[2] = spr->uv.v[2] * fill;
        spr->rect.f[2] = saved_rect.v[0] + fill * (saved_rect.v[2] - saved_rect.v[0]);
        Ui_DrawSprite(spr->tex, spr->rect.f, spr->uv.v, &color, &xform, 0);
        spr->uv = saved_uv;
        spr->rect.f4 = saved_rect;
        Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
        Ui_FlushSprites();
        GsPkt_BeginAD();
        GsPkt_SetReg(0x42, 0x44);
        GsPkt_Flush();
        break;
    case 0xCE:
        xform.x = spr->x;
        xform.y = spr->y;
        Ui_DrawSprite(spr->tex, spr->rect.f, spr->uv.v, &spr->color, &xform, 0);
        break;
    case 0xCF:
        color.c.r = 0x80 - value;
        color.c.g = value + 0x80;
        color.c.b = value + 0x80;
        color.c.a = spr->color.c.a * 2;
        if (value < 0x40) {
            sprintf(buf, "%d");
        } else {
            sprintf(buf, "MAX");
        }

        Text_DrawSpaced(spr->left, spr->top, -1, buf, TEXT_ALIGN_LEFT, color, 0.83333331f);
        Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
        break;
    }
}

Mtx2 option_slider_identity = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
Mtx2 option_main_identity = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
Mtx2 option_sound_identity = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
Mtx2 option_screen_identity = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
Mtx2 option_controller_identity = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
Mtx2 option_key_assign_identity = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
s32 option_main_ids[] = { 0, 1, 2, 3 };

UiAnimDraw option_main_draw = { 5, 0, 0, option_main_keys, 5, 0.0f, 0,
    (UiDrawProc *)OptionProc_DrawMainRow };

s32 option_sound_ids[] = { 0, 1, 2, 0 };

UiAnimDraw option_sound_draw = { 5, 1, 0, option_page_keys, 8, 0.0f, 0,
    (UiDrawProc *)OptionProc_DrawSoundRow };

s32 option_screen_ids[] = { 0, 1, 2, 0 };

UiAnimDraw option_screen_draw = { 5, 3, 0, option_page_keys, 8, 0.0f, 0,
    (UiDrawProc *)OptionProc_DrawScreenRow };

UiAnimDraw option_controller_draw = { 5, 2, 0, option_page_keys, 8, 0.0f, 0,
    (UiDrawProc *)OptionProc_DrawControllerRow };

Qword option_dim_rect[] = { { .f = { 0.0f, 0.0f, 640.0f, 480.0f } } };
Qword option_dim_uv[] = { { .f = { 0.0f, 0.0f, 128.0f, 128.0f } } };
s32 option_screen_panel_id = 2;
s32 option_controller_ids[] = { 0, 1 };
s32 option_key_assign_id = 1;
f32 option_frame_slide = -1.0f;

void Option_LerpLayout(s32 row, UiAnimDraw *draw, UiAnimList *list) {
    UiAnim *anim;
    f32 diff;
    f32 half;
    f32 home;

    UiAnim_Get(UI_ANIM_OPTION_MAIN, &anim);
    if (option_list_mode == 1) {
        if (row < option_menu.cursor) {
            diff = draw->keys[draw->key_count - 1].t - option_list_pos[row];
            half = 0.5f * diff;
            if (!(fabsf(diff) <= 0.01f)) {
                option_list_pos[row] = draw->t = half + option_list_pos[row];
            } else {
                draw->t = option_list_pos[row];
            }
        } else if (row > option_menu.cursor) {
            diff = draw->keys[0].t - option_list_pos[row];
            half = 0.5f * diff;
            if (!(fabsf(diff) <= 0.01f)) {
                option_list_pos[row] = draw->t = half + option_list_pos[row];
            } else {
                draw->t = option_list_pos[row];
            }
        } else {
            anim->delta = 0.5f * (anim->target - list->pos);
            if (!(fabsf(anim->target - list->pos) <= 0.01f)) {
                list->pos = list->pos + anim->delta;
            }

            option_list_pos[row] = draw->t = list->pos - (f32)row;
        }
    } else if (option_list_mode == 2) {
        if (row == 0) {
            option_back_done = 1;
        }

        if (row != option_menu.cursor) {
            if (option_menu.cursor - row + 2 >= 0) {
                diff = (list->pos - (f32)row) - option_list_pos[row];
                half = 0.5f * diff;
                if (!(fabsf(diff) <= 0.01f)) {
                    option_list_pos[row] = draw->t = half + option_list_pos[row];
                    option_back_done = 0;
                } else {
                    draw->t = option_list_pos[row];
                }
            }
        } else {
            draw->t = option_list_pos[row];
        }

        if (row == list->count - 1 && option_back_done) {
            option_list_mode = 0;
        }
    } else if (option_list_mode == 3) {
        home = draw->keys[0].t;
        if (row == 0) {
            option_close_done = 1;
        }

        if (option_list_pos[row] < 1.99f && !(option_list_pos[row] <= home + 0.01f)) {
            diff = home - option_list_pos[row];
            half = 0.5f * diff;
            if (!(fabsf(diff) <= 0.01f)) {
                option_list_pos[row] = draw->t = half + option_list_pos[row];
                option_close_done = 0;
            } else {
                draw->t = option_list_pos[row];
            }
        } else {
            draw->t = option_list_pos[row];
        }

        if (row == list->count - 1 && option_close_done) {
            option_list_mode = 0;
            list->pos = home;
            anim->target = home;
        }
    } else {
        draw->t = list->pos - (f32)row;
    }
}

void Option_CloseSetupNotice(MenuEvent *ev) {
    if (ev->buttons & PAD_CIRCLE) {
        option_menu.flags.f.b3 = 0;
        ev->dialog = MENU_DIALOG_CLOSING;
        ev->event = MENU_EV_IDLE;
        ev->buttons = 0;
        Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
    }
}
