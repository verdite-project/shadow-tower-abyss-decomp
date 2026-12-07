#include "game/save.h"
#include "game/ui.h"
#include "game/sound.h"
#include "game/gfx.h"
#include "game/input_port.h"

void Title_DrawCardCheck(MenuEvent *ev) {}

static void Title_ConfirmStartAnyway(MenuEvent *ev);
static void Title_StepLogo(MenuEvent *ev);
static void Title_Reset(void);
static void TitleMenu_Select(MenuEvent *ev);
static void TitleMenu_Open(MenuEvent *ev);
static s32 Title_CheckSaveData(void);

TitleExit title_exit;
TitleMenu title_menu;
MenuDialog title_card_dialog;
s32 title_prologue_pending;
s32 title_save_check_step;
s32 title_save_check_port;
f32 title_logo_time;
s32 title_card_retry;
s32 title_card_start_anyway;
s32 title_dialog_fade_step;
s32 title_dialog_unk;
s32 title_dialog_timer;
s32 title_card1_has_options;
s32 title_card0_has_options;
s32 title_card1_has_saves;
s32 title_card0_has_saves;
s32 title_card_check_step;

static inline void Title_SelectOptionsPortInline(void) {
    title_card_check_step = 0x1E;
    if (title_card1_has_options) {
        SaveSys_SetPort(1);

        return;
    }

    if (title_card0_has_options) {
        SaveSys_SetPort(0);

        return;
    }

    title_card_check_step = 0x63;
}

void Title_UpdateCardCheck(MenuEvent *ev) {
    s32 status;
    s32 cards;

    if (ev->event == MENU_EV_ENTER) {
        title_dialog_timer = 0;
        title_dialog_fade_step = 5;
        title_dialog_unk = 0;
        title_card_check_delay = 30.0f;
        title_card_check_step = 0;
        title_card_retry = 0;
        title_card_start_anyway = 0;
    }

    switch (title_card_check_step) {
    case 0:
        title_card_check_step = 1;
        title_card1_has_options = 0;
        title_card_check_delay = 30.0f;
        title_card0_has_options = 0;
        title_card1_has_saves = 0;
        title_card0_has_saves = 0;
        break;
    case 1:
        cards = Title_GetCardKinds();
        if (title_card_check_delay < 0.0f) {
            if (cards == 0) {
                title_card_check_step = 10;
            } else {
                title_card_check_step = 2;
            }
        } else {
            title_card_check_delay -= 1.0f;
        }

        break;
    case 2:
        if ((Title_GetCardKinds() & 0xF) == 3) {
            title_card_check_step = 3;
        } else {
            title_card_check_step = 4;
        }

        break;
    case 3:
        cards = Title_ScanCard(0);
        if (cards > 0) {
            title_card_check_step = 4;
            title_card0_has_saves = (cards & 2) != 0;
            title_card0_has_options = (cards & 4) != 0;
        }

        break;
    case 4:
        if ((Title_GetCardKinds() & 0xF0) == 0x30) {
            title_card_check_step = 5;
        } else {
            title_card_check_step = 6;
        }

        break;
    case 5:
        cards = Title_ScanCard(1);
        if (cards > 0) {
            title_card_check_step = 6;
            title_card1_has_saves = (cards & 2) != 0;
            title_card1_has_options = (cards & 4) != 0;
        }

        break;
    case 6:
        cards = Title_GetCardKinds();
        if ((cards & 0xF) == 1 || (cards & 0xF0) == 0x10) {
            Title_SelectOptionsPortInline();
        } else if (title_card0_has_saves || title_card1_has_saves) {
            Title_SelectOptionsPortInline();
        } else if ((!SaveSys_GetCardKind(0) && SaveSys_GetFreeClusters(0) > 0x6E) ||
                   (!SaveSys_GetCardKind(1) && SaveSys_GetFreeClusters(1) > 0x6E)) {
            Title_SelectOptionsPortInline();
        } else {
            title_card_msg = 0x7D;
            title_card_msg_y = -20.0f;
            if (!SaveSys_GetCardKind(1) && SaveSys_GetFreeClusters(1) < 0x6F) {
                title_card_msg = 0x84;
            }

            if (!SaveSys_GetCardKind(0) && SaveSys_GetFreeClusters(0) < 0x6F) {
                if (title_card_msg == 0x84) {
                    title_card_msg = 0x87;
                    title_card_msg_y = -35.0f;
                } else {
                    title_card_msg = 0x83;
                }
            }

            title_card_check_step = 0x14;
        }

        break;
    case 10:
        title_card_dialog.on_draw = 0;
        title_card_dialog.x = 0;
        title_card_dialog.msg = 0x7D;
        title_card_dialog.prompt = MENU_PROMPT_OK_RETRY;
        title_card_dialog.on_ready = Title_ConfirmStartAnyway;
        title_card_dialog.scale = 0.7916667f;
        title_card_dialog.y = -20.0f;
        MenuDialog_Open(&title_card_dialog);
        ev->modal = 1;
        ev->dialog = MENU_DIALOG_OPEN;
        title_dialog_fade_step = 5;
        break;
    case 0x14:
        title_card_dialog.on_draw = 0;
        title_card_dialog.x = 0;
        title_card_dialog.prompt = MENU_PROMPT_OK_RETRY;
        title_card_dialog.msg = title_card_msg;
        title_card_dialog.on_ready = Title_ConfirmStartAnyway;
        title_card_dialog.scale = 0.8f;
        title_card_dialog.y = title_card_msg_y;
        MenuDialog_Open(&title_card_dialog);
        ev->modal = 1;
        ev->dialog = MENU_DIALOG_OPEN;
        title_dialog_fade_step = 5;
        break;
    case 0x1E:
        title_card_check_step = 0x63;
        break;
    case 0x1F:
        SaveSys_GetRequest(&status);
        if (status == 0) {
            Save_ParseOptions(Menu_GetStateBuf(1));
            title_card_check_step = 0x63;
        }

        Menu_SaveOptions();
        if (status == 1) {
            title_card_check_step = 0x63;
        }

        break;
    default:
    case 0x63:
        ev->menu = MENU_LOGO;
        ev->buttons = 0;
        ev->event = MENU_EV_SWITCH;
        break;
    }
}

static void Title_ConfirmStartAnyway(MenuEvent *ev) {
    if (ev->buttons & PAD_CIRCLE) {
        title_dialog_timer = 0;
        title_card_start_anyway = 1;
        title_dialog_fade_step = -5;
        title_card_check_step = 99;
        ev->dialog = MENU_DIALOG_CLOSING;
        Snd_PlaySe(SE_MENU_SWITCH, ev->se_volume);
    } else if (ev->buttons & PAD_CROSS) {
        Snd_PlaySe(SE_MENU_DECIDE, ev->se_volume);
        title_dialog_timer = 0;
        title_card_retry = 1;
        title_dialog_fade_step = -5;
        ev->dialog = MENU_DIALOG_CLOSING;
        title_card_check_step = 0;
    }

    ev->buttons = 0;
}

void Title_PlayOpening(MenuEvent *ev) {
    if (ev->event == MENU_EV_READY) {
        GsPkt_EndLayer();
        Movie_Play("cdrom0:\\TARGET\\OPENING.PSS;1");
        GsPkt_SetLayer(5, 0);
        ev->flags.f.skip_overlays = 1;
    }
}

void Title_UpdateOpening(MenuEvent *ev) {
    if (ev->event == MENU_EV_IDLE) {
        Title_Reset();
        ev->menu = MENU_PRESS_START;
        ev->buttons = 0;
        ev->event = MENU_EV_SWITCH;
    }
}

void Title_DrawLogo(MenuEvent *ev) {
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;
    f32 fade;

    list = MenuLayout_Get(LAYOUT_TITLE)->lists[2];
    groups = MenuLayout_GetGroups(LAYOUT_TITLE);
    {
        Vec rect = title_logo_rect;
        Vec uv = { 0 };
        UiColor color;

        color.b[0] = color.b[1] = color.b[2] = 2;
        color.b[3] = 0xFF;
        Ui_DrawSpriteRotated(0, &rect.x, &uv.x, &color, 0.0f, 0);
    }
    for (i = 0; i < list->count; i++) {
        list->elems[i].color.b[2] = 0xFF;
        list->elems[i].color.b[1] = 0xFF;
        list->elems[i].color.b[0] = 0xFF;
        fade = 30.0f;
        if (title_logo_time < fade) {
            list->elems[i].color.b[3] = (s32)(127.0f - 127.0f * (fade - title_logo_time) / fade);
        } else if (!(title_logo_time <= 150.0f)) {
            list->elems[i].color.b[3] = 0;
        } else if (!(title_logo_time < 120.0f)) {
            list->elems[i].color.b[3] = (s32)(127.0f - 127.0f * (title_logo_time - 120.0f) / fade);
        }

        Ui_DrawElem(&list->elems[i], &groups[list->elems[i].group]);
    }
}

void Title_UpdateLogo(MenuEvent *ev) {
    Title_StepLogo(ev);
}

static void Title_StepLogo(MenuEvent *ev) {
    switch (ev->event) {
    case MENU_EV_ENTER:
        title_logo_time = 0.0f;
        break;
    case MENU_EV_ENTERING:
    case MENU_EV_READY:
        break;
    case MENU_EV_IDLE:
        if (!(title_logo_time < 150.0f)) {
            ev->menu = MENU_OPENING;
            ev->buttons = 0;
            ev->event = MENU_EV_LEAVE;
        }

        title_logo_time += 1.0f;
        break;
    case MENU_EV_LEAVE:
    case MENU_EV_LEAVING:
    case MENU_EV_LEFT:
        break;
    }

    if (ev->buttons & PAD_START) {
        ev->menu = MENU_OPENING;
        ev->buttons = 0;
        ev->event = MENU_EV_LEAVE;
    }
}

static void Title_Reset(void) {
    title_menu.cursor = 0;
    title_exit.flags.f.b2 = 1;
}

void TitleMenu_Draw(MenuEvent *ev) {
    if (title_menu.state == TITLE_MENU_LEAVING) {
        if (title_exit.next_menu == MENU_OPTION) {
            goto block_3;
        }
    } else {
block_3:
        Menu_ShowSwingLists(MENU_SWING_BOTTOM_RIGHT);
    }

    UiAnim_UpdateAll();
    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
}

void TitleMenu_Update(MenuEvent *ev) {
    TitleMenu_Open(ev);
    if (ev->event == MENU_EV_IDLE) {
        TitleMenu_Select(ev);
    }
}

static s32 *TitleMenu_GetLabel(s32 key) {
    switch (key) {
    case TITLE_ITEM_NEW_GAME:
        return ((s32 *)str_new_game);
    case TITLE_ITEM_LOAD_GAME:
        return ((s32 *)str_load_game);
    default:
        return NULL;
    }
}

static void TitleMenu_Select(MenuEvent *ev) {
    s32 cur;
    s32 old;
    s32 save_check;
    u8 next_menu;

    if (title_menu.state == TITLE_MENU_CHECK_CARD) {
        if (title_exit.flags.f.b2) {
            save_check = Title_CheckSaveData();
            if (save_check == 0) {
                return;
            }

            if (save_check >= 0 && (save_check & 2)) {
                title_menu.cursor = TITLE_ITEM_LOAD_GAME;
                title_exit.flags.f.b0 = 1;
            } else {
                title_exit.flags.f.b0 = 0;
            }

            title_menu.state = TITLE_MENU_CHOOSING;
            if (title_exit.flags.f.b0) {
                title_menu.cursor = TITLE_ITEM_LOAD_GAME;
            }

            SaveSys_SetPort(0);
            UiAnim_SetTarget(UI_ANIM_LIST, 1, 0.0f);
        } else {
            title_menu.state = TITLE_MENU_CHOOSING;
            UiAnim_SetTarget(UI_ANIM_LIST, 1, 0.0f);
        }
    }

    if (title_menu.state == TITLE_MENU_CHOOSING) {
        old = cur = title_menu.cursor;
        if (!(title_menu.time <= 30.0f) && (ev->buttons & (PAD_CIRCLE | PAD_START))) {
            switch (cur) {
            case TITLE_ITEM_NEW_GAME:
                if (UiAnim_SetTarget(UI_ANIM_LIST, 1, -3.0f)) {
                    title_exit.flags.f.b1 = 1;
                    Snd_PlaySe(SE_MENU_SWITCH, ev->se_volume);
                    title_exit.next_menu = MENU_NEW_GAME;
                    title_menu.state = TITLE_MENU_LEAVING;
                }

                break;
            case TITLE_ITEM_LOAD_GAME:
                if (UiAnim_SetTarget(UI_ANIM_LIST, 1, -3.0f)) {
                    Snd_PlaySe(SE_MENU_SWITCH, ev->se_volume);
                    title_exit.next_menu = MENU_LOAD_CARD;
                    title_menu.state = TITLE_MENU_LEAVING;
                    Option_SetFirstSetup(1);
                }

                break;
            }

            title_menu.time = 0.0f;

            return;
        }

        if (ev->buttons & PAD_UP) {
            cur--;
            ev->buttons &= ~PAD_UP;
        } else if (ev->buttons & PAD_DOWN) {
            cur++;
            ev->buttons &= ~PAD_DOWN;
        }

        if (!UiAnim_SetTarget(UI_ANIM_LIST, 0, title_menu.cursor)) {
            title_menu.cursor = old;
        } else {
            if (cur != title_menu.cursor) {
                Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
            }

            title_menu.cursor = (cur + 2) % 2;
        }
    }

    title_menu.time += 1.0f;
    if (title_menu.state == TITLE_MENU_LEAVING) {
        next_menu = title_exit.next_menu;
        if (title_menu.time < 5.0f) {
            return;
        }

        ev->menu = next_menu;
        if (title_exit.next_menu == MENU_NEW_GAME) {
            Option_SetFirstSetup(1);
            MenuStack_Push(MENU_NEW_GAME);
            ev->menu = MENU_OPTION;
        } else {
            MenuStack_Push(MENU_TITLE);
        }

        ev->buttons = 0;
        ev->event = MENU_EV_LEAVE;
    }
}

static void TitleMenu_Open(MenuEvent *ev) {
    UiAnimDraw draw;
    UiAnimList list;

    switch (ev->event) {
    case MENU_EV_ENTER:
        title_menu.time = 0;
        title_menu.state = TITLE_MENU_CHECK_CARD;
        if (ev->flags.f.early_start) {
            title_exit.unk_0 = 0;
        } else {
            title_exit.unk_0 = 0x7F;
        }

        title_exit.flags.f.b3 = 0;
        draw = title_menu_draw;
        list.keys = title_menu_ids;
        list.count = 2;
        list.lookup = (void *(*)(s32))TitleMenu_GetLabel;
        list.pos = -3.0f;
        list.elem_of = 0;
        list.step = 0;
        list.place = 0;
        UiAnim_Set(UI_ANIM_LIST, &draw, &list);
        UiAnim_SetVisible(UI_ANIM_LIST, 1, 1);
        Strm_PlayFile("\\TARGET\\STA_TI.ADX", 0, 1);
        break;
    case MENU_EV_ENTERING:
    case MENU_EV_READY:
    case MENU_EV_IDLE:
    case MENU_EV_LEAVE:
    case MENU_EV_LEAVING:
    case MENU_EV_LEFT:
        break;
    }
}

static s32 Title_CheckSaveData(void) {
    s32 result = 0;
    CardFiles files = { 0 };
    s32 status;
    s32 any, i, intact;

    switch (title_save_check_step) {
    case 0:
        title_save_check_step++;
        title_save_check_port = 0;
        break;
    case 1:
        if (SaveSys_SetPort(title_save_check_port) != 0) {
            title_save_check_step++;
        } else {
            title_save_check_step = 0;
            result = 1;
        }

        break;
    case 2:
        if (SaveSys_StartScan(0, 0) == 0) {
            title_save_check_step++;
        } else {
            title_save_check_step = 0;
            result = 1;
        }

        break;
    case 3:
        SaveSys_GetRequest(&status);
        if (status == 2) {
            result = 0;
        } else if (status == 0) {
            SaveSys_GetFileStates(&files);
            if ((files.slots[0] == SAVE_FILE_PRESENT) | (files.slots[1] == SAVE_FILE_PRESENT) |
                    (files.slots[2] == SAVE_FILE_PRESENT) | (files.slots[3] == SAVE_FILE_PRESENT) |
                    (files.slots[4] == SAVE_FILE_PRESENT) | (files.slots[5] == SAVE_FILE_PRESENT) |
                    (files.slots[6] == SAVE_FILE_PRESENT)) {
                title_save_check_step = 0;
                result = 2;
            } else {
                if (SaveSys_GetPort() == 1) {
                    title_save_check_step = 0;
                    result = 1;
                } else {
                    title_save_check_step = 1;
                    title_save_check_port = 1;
                    result = 0;
                }
            }
        } else {
            if (SaveSys_GetPort() == 1) {
                title_save_check_step = 0;
                result = 1;
            } else {
                title_save_check_step = 1;
                title_save_check_port = 1;
                result = 0;
            }
        }

        break;
    case 4:
        if (SaveSys_StartReadFile(7, Save_GetSlotInfo(0), 8) != -1) {
            title_save_check_step++;
        } else {
            result = 1;
        }

        break;
    case 5:
        SaveSys_GetRequest(&status);
        if (status == 0) {
            any = 0;
            for (i = 0; i < 7; i++) {
                intact = 0;
                if (files.slots[i] == SAVE_FILE_PRESENT && !(Save_GetSlotInfo(0)[i] != 0) != 0) {
                    intact = 1;
                }

                any |= intact;
            }

            if (any) {
                title_save_check_step = 0;
                result = 2;
            } else {
                if (SaveSys_GetPort() == 1) {
                    title_save_check_step = 0;
                    result = 1;
                } else {
                    title_save_check_step = 1;
                    title_save_check_port = 1;
                    result = 0;
                }
            }
        }

        if (status == 1) {
            result = 1;
            title_save_check_step = 0;
        }

        break;
    }

    return result;
}

void Title_PlayPrologue(MenuEvent *ev) {
    s32 event;

    event = ev->event;
    if ((event == MENU_EV_IDLE) && (title_prologue_pending != 0) && (Strm_GetVolume() <= 0) &&
            (Snd_CountActiveVoices() == 0)) {
        GsPkt_EndLayer();
        Movie_Play("cdrom0:\\TARGET\\PROLOGUE.PSS;1");
        GsPkt_SetLayer(5, 0);
        ev->flags.f.skip_overlays = 1;
        title_prologue_pending = 0;
    }
}

void Title_StartNewGame(MenuEvent *ev) {
    ev->help = 0;
    if (ev->event == MENU_EV_ENTER) {
        title_prologue_pending = 1;
    }

    if (ev->event == MENU_EV_IDLE && !title_prologue_pending) {
        ev->menu = MENU_HUD;
        ev->buttons = 0;
        ev->event = MENU_EV_SWITCH;
        Game_RequestNewGame();
    }
}

Vec title_logo_rect = { 0.0f, 0.0f, 639.0f, 447.0f };

UiAnimKey title_menu_keys[] = { { -3.0f, 4006 }, { -2.0f, 4005 }, { -1.0f, 4004 }, { 0.0f, 4003 },
    { 1.0f, 4002 }, { 2.0f, 4001 }, { 3.0f, 4000 }, { 0.0f, 0 } };

UiAnimDraw title_menu_draw = { 0, 5, 0, title_menu_keys, 7, -3.0f, 0, 0 };
char str_new_game[16] = "NEW GAME";
char str_load_game[16] = "LOAD GAME";
s32 title_card_msg = -1;
f32 title_card_msg_y = -20.0f;
f32 title_card_check_delay = 30.0f;
s32 title_menu_ids[] = { 0, 1 };
