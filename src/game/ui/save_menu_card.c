#include "game/save.h"
#include "game/ui.h"
#include "sdk/string.h"
#include "game/sound.h"
#include "game/input_port.h"

static void SaveMenu_CloseNoticeCheckCard(MenuEvent *ev);

void SaveMenu_ScanCard(MenuEvent *ev) {
    s32 status = 0;
    CardFiles files = { 0 };
    s32 port;
    s32 kind;
    s32 removed;

    port = SaveSys_GetPort();
    kind = SaveSys_GetCurCardKind();
    SaveMenu_UpdatePortFlags(0, &save_card_menu.card[0].flags);
    SaveMenu_UpdatePortFlags(1, &save_card_menu.card[1].flags);
    if (kind == SAVE_CARD_ABSENT) {
        MenuDialog_Init(
                &save_card_dialog, MSG_CARD_REMOVED, MENU_PROMPT_OK, SaveMenu_CloseNotice, 0, 1.0f);
        MenuDialog_Open(&save_card_dialog);
        ev->dialog = MENU_DIALOG_OPEN;
        ev->modal = 1;
        save_card_menu.unk_4 = 0;
        save_card_menu.step = 0;
        removed = 1;
    } else {
        removed = 0;
    }

    if (removed) {
        return;
    }

    switch (save_card_menu.step) {
    case 0:
        if (SaveSys_StartScan(0, 0) == 0) {
            Save_BuildOptions(&card_options[port]);
            memset(Save_GetSlotInfo(0), 0, 8);
            save_card_menu.step++;
        }

        break;
    case 1:
        SaveSys_GetRequest(&status);
        if (status == 0) {
            save_card_menu.step++;
        }

        if (status == 1) {
            MenuDialog_Init(&save_card_dialog, MSG_CARD_REMOVED, MENU_PROMPT_OK,
                    SaveMenu_CloseNotice, 0, 1.0f);
            MenuDialog_Open(&save_card_dialog);
            ev->dialog = MENU_DIALOG_OPEN;
            ev->modal = 1;
            save_card_menu.unk_4 = 0;
            save_card_menu.step = 0;
        }

        break;
    case 2:
        SaveSys_GetFileStates(&files);
        if (!((files.sys[0] != SAVE_FILE_NONE) | (files.sys[1] != SAVE_FILE_NONE) |
                    (files.sys[2] != SAVE_FILE_NONE) | (files.sys[3] != SAVE_FILE_NONE) |
                    (files.slots[0] != SAVE_FILE_NONE) | (files.slots[1] != SAVE_FILE_NONE) |
                    (files.slots[2] != SAVE_FILE_NONE) | (files.slots[3] != SAVE_FILE_NONE) |
                    (files.slots[4] != SAVE_FILE_NONE) | (files.slots[5] != SAVE_FILE_NONE) |
                    (files.slots[6] != SAVE_FILE_NONE)) &&
                SaveSys_GetCurFreeClusters() < 0x6F) {
            MenuDialog_Init(&save_card_dialog, port + 0x85, MENU_PROMPT_OK,
                    SaveMenu_CloseNoticeCheckCard, 0, 0.9f);
            save_card_dialog.y = -20.0f;
            MenuDialog_Open(&save_card_dialog);
            save_card_menu.unk_4 = 0;
            save_card_menu.step = 0;
        } else if (files.sys[3] == SAVE_FILE_PRESENT) {
            if (SaveSys_StartReadFile(-1, &card_options[port], sizeof(SaveOptions)) != -1) {
                save_card_menu.step++;
            } else {
                save_card_menu.step = 0;
            }
        } else {
            save_card_menu.unk_4 = 0;
            save_card_menu.step = 0;
            save_card_menu.alpha = 128.0f;
            MenuStack_Push(MENU_SAVE_CARD);
            ev->menu = MENU_SAVE_SLOTS;
            ev->buttons = 0;
            ev->event = MENU_EV_LEAVE;
            ev->dialog = MENU_DIALOG_CLOSING;
        }

        break;
    case 3:
        do {
            SaveSys_Update();
            SaveSys_GetRequest(&status);
        } while (status == 2);

        if (status == 0) {
            save_card_menu.step++;
        }

        if (status == 1) {
            MenuDialog_Init(&save_card_dialog, MSG_CARD_REMOVED, MENU_PROMPT_OK,
                    SaveMenu_CloseNotice, 0, 1.0f);
            MenuDialog_Open(&save_card_dialog);
            ev->dialog = MENU_DIALOG_OPEN;
            ev->modal = 1;
            save_card_menu.unk_4 = 0;
            save_card_menu.step = 0;
        }

        break;
    case 4:
        SaveSys_GetFileStates(&files);
        if (files.slots[7] == SAVE_FILE_PRESENT) {
            if (SaveSys_StartReadFile(7, Save_GetSlotInfo(0), 8) != -1) {
                save_card_menu.step++;
            } else {
                save_card_menu.step = 0;
            }
        } else {
            save_card_menu.step++;
            save_card_menu.step++;
        }

        break;
    case 5:
        do {
            SaveSys_Update();
            SaveSys_GetRequest(&status);
        } while (status == 2);

        if (status == 0) {
            save_card_menu.step++;
        }

        if (status == 1) {
            MenuDialog_Init(&save_card_dialog, MSG_CARD_REMOVED, MENU_PROMPT_OK,
                    SaveMenu_CloseNotice, 0, 1.0f);
            MenuDialog_Open(&save_card_dialog);
            ev->dialog = MENU_DIALOG_OPEN;
            ev->modal = 1;
            save_card_menu.unk_4 = 0;
            save_card_menu.step = 0;
        }

        break;
    case 6:
        save_card_menu.step++;
        save_card_menu.alpha = 128.0f;
        save_card_menu.unk_4 = 0;
        MenuStack_Push(MENU_SAVE_CARD);
        ev->menu = MENU_SAVE_SLOTS;
        ev->buttons = 0;
        ev->event = MENU_EV_LEAVE;
        ev->dialog = MENU_DIALOG_CLOSING;
        break;
    case 7:
        if (ev->event == MENU_EV_LEFT) {
            save_card_menu.step = 0;
        }

        break;
    }
}

void SaveMenu_ConfirmQuit(MenuEvent *ev) {
    s32 buttons = ev->buttons;

    if (buttons & PAD_CIRCLE) {
        ev->menu = MenuStack_Pop();
        ev->buttons = 0;
        ev->event = MENU_EV_LEAVE;
        save_card_menu.alpha = 128.0f;
        ev->dialog = MENU_DIALOG_CLOSING;
        Snd_PlaySe(SE_MENU_SWITCH, ev->se_volume);
    } else if (buttons & PAD_CROSS) {
        ev->dialog = MENU_DIALOG_CLOSING;
        Snd_PlaySe(SE_MENU_DECIDE, ev->se_volume);
    }
}

static void SaveMenu_CloseNoticeCheckCard(MenuEvent *ev) {
    s32 kind;
    s32 removed;

    SaveMenu_UpdatePortFlags(0, &save_card_menu.card[0].flags);
    SaveMenu_UpdatePortFlags(1, &save_card_menu.card[1].flags);
    kind = SaveSys_GetCurCardKind();
    SaveMenu_UpdatePortFlags(0, &save_card_menu.card[0].flags);
    SaveMenu_UpdatePortFlags(1, &save_card_menu.card[1].flags);
    if (kind == SAVE_CARD_ABSENT) {
        MenuDialog_Init(
                &save_card_dialog, MSG_CARD_REMOVED, MENU_PROMPT_OK, SaveMenu_CloseNotice, 0, 1.0f);
        MenuDialog_Open(&save_card_dialog);
        removed = 1;
        ev->dialog = MENU_DIALOG_OPEN;
        ev->modal = 1;
        save_card_menu.unk_4 = 0;
        save_card_menu.step = 0;
    } else {
        removed = 0;
    }

    if (removed == 0 && (ev->buttons & PAD_CIRCLE)) {
        ev->dialog = MENU_DIALOG_CLOSING;
    }
}

void SaveMenu_CloseNotice(MenuEvent *ev) {
    SaveMenu_UpdatePortFlags(0, &save_card_menu.card[0].flags);
    SaveMenu_UpdatePortFlags(1, &save_card_menu.card[1].flags);
    if (ev->buttons & PAD_CIRCLE) {
        ev->dialog = MENU_DIALOG_CLOSING;
        Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
    }
}

void SaveMenu_UpdatePortFlags(s32 port, Flags8 *flags) {
    switch (SaveSys_GetCardKind(port)) {
    case SAVE_CARD_FORMATTED:
        flags->f.b0 = 1;
        flags->f.b1 = 1;
        flags->f.b2 = 1;
        break;
    case SAVE_CARD_ABSENT:
        flags->f.b0 = 0;
        flags->f.b1 = 0;
        flags->f.b2 = 0;
        break;
    case SAVE_CARD_UNFORMATTED:
        flags->f.b0 = 1;
        flags->f.b1 = 0;
        flags->f.b2 = 0;
        break;
    case 3:
        break;
    }
}
