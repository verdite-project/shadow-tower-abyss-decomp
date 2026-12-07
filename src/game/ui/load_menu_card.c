#include "game/save.h"
#include "game/ui.h"
#include "game/sound.h"
#include "sdk/string.h"
#include "game/input_port.h"

static inline s32 LoadMenu_CheckRemovedInline(MenuEvent *ev, s32 status) {
    if (status == SAVE_CARD_ABSENT) {
        MenuDialog_Init(
                &load_card_dialog, MSG_CARD_REMOVED, MENU_PROMPT_OK, LoadMenu_CloseNotice, 0, 1.0f);
        MenuDialog_Open(&load_card_dialog);
        ev->dialog = MENU_DIALOG_OPEN;
        ev->modal = 1;
        load_card_menu.unk_4 = 0;
        load_card_menu.step = 0;

        return 1;
    }

    return 0;
}

void LoadMenu_ScanCard(MenuEvent *ev) {
    s32 status = 0;
    CardFiles files = { 0 };
    s32 port;
    s32 kind;

    port = SaveSys_GetPort();
    kind = SaveSys_GetCurCardKind();
    LoadMenu_UpdatePortFlags(0, &load_card_menu.card[0].flags);
    LoadMenu_UpdatePortFlags(1, &load_card_menu.card[1].flags);
    if (LoadMenu_CheckRemovedInline(ev, kind)) {
        return;
    }

    switch (load_card_menu.step) {
    case 0:
        if (SaveSys_StartScan(0, 0) == 0) {
            Save_BuildOptions(&card_options[port]);
            memset(Save_GetSlotInfo(0), 0, 8);
            load_card_menu.step++;
        }

        break;
    case 1:
        SaveSys_GetRequest(&status);
        if (status == 0) {
            load_card_menu.step++;
        }

        LoadMenu_CheckRemovedInline(ev, status);
        break;
    case 2:
        SaveSys_GetFileStates(&files);
        if ((files.slots[0] == SAVE_FILE_PRESENT) | (files.slots[1] == SAVE_FILE_PRESENT) |
                (files.slots[2] == SAVE_FILE_PRESENT) | (files.slots[3] == SAVE_FILE_PRESENT) |
                (files.slots[4] == SAVE_FILE_PRESENT) | (files.slots[5] == SAVE_FILE_PRESENT) |
                (files.slots[6] == SAVE_FILE_PRESENT)) {
            if (files.sys[3] == SAVE_FILE_PRESENT) {
                if (SaveSys_StartReadFile(-1, &card_options[port], sizeof(SaveOptions)) != -1) {
                    load_card_menu.step++;
                }
            } else {
                load_card_menu.unk_4 = 0;
                load_card_menu.step = 0;
                load_card_menu.alpha = 128.0f;
                MenuStack_Push(MENU_LOAD_CARD);
                ev->menu = MENU_LOAD_SLOTS;
                ev->buttons = 0;
                ev->event = MENU_EV_LEAVE;
                ev->dialog = MENU_DIALOG_CLOSING;
            }
        } else {
            MenuDialog_Init(&load_card_dialog, MSG_NO_SAVE_DATA, MENU_PROMPT_OK,
                    LoadMenu_CloseNoticeCheckCard, 0, 1.0f);
            MenuDialog_Open(&load_card_dialog);
            load_card_menu.unk_4 = 0;
            load_card_menu.step = 0;
        }

        break;
    case 3:
        do {
            SaveSys_Update();
            SaveSys_GetRequest(&status);
        } while (status == 2);

        if (status == 0) {
            load_card_menu.step++;
        }

        LoadMenu_CheckRemovedInline(ev, status);
        break;
    case 4:
        SaveSys_GetFileStates(&files);
        if (files.slots[7] == SAVE_FILE_PRESENT) {
            if (SaveSys_StartReadFile(7, Save_GetSlotInfo(0), 0xF0) != -1) {
                load_card_menu.step++;
            } else {
                load_card_menu.step = 0;
            }
        } else {
            load_card_menu.step++;
            load_card_menu.step++;
        }

        break;
    case 5:
        do {
            SaveSys_Update();
            SaveSys_GetRequest(&status);
        } while (status == 2);

        if (status == 0) {
            load_card_menu.step++;
        }

        LoadMenu_CheckRemovedInline(ev, status);
        break;
    case 6:
        load_card_menu.step++;
        load_card_menu.alpha = 128.0f;
        load_card_menu.unk_4 = 0;
        MenuStack_Push(MENU_LOAD_CARD);
        ev->menu = MENU_LOAD_SLOTS;
        ev->buttons = 0;
        ev->event = MENU_EV_LEAVE;
        ev->dialog = MENU_DIALOG_CLOSING;
        break;
    case 7:
        if (ev->event == MENU_EV_LEFT) {
            load_card_menu.step = 0;
        }

        break;
    }
}

void LoadMenu_CloseNoticeCheckCard(MenuEvent *ev) {
    s32 kind;

    LoadMenu_UpdatePortFlags(0, &load_card_menu.card[0].flags);
    LoadMenu_UpdatePortFlags(1, &load_card_menu.card[1].flags);
    kind = SaveSys_GetCurCardKind();
    LoadMenu_UpdatePortFlags(0, &load_card_menu.card[0].flags);
    LoadMenu_UpdatePortFlags(1, &load_card_menu.card[1].flags);
    if (!LoadMenu_CheckRemovedInline(ev, kind) && (ev->buttons & PAD_CIRCLE)) {
        ev->dialog = MENU_DIALOG_CLOSING;
    }
}

void LoadMenu_CloseNotice(MenuEvent *ev) {
    LoadMenu_UpdatePortFlags(0, &load_card_menu.card[0].flags);
    LoadMenu_UpdatePortFlags(1, &load_card_menu.card[1].flags);
    if (ev->buttons & PAD_CIRCLE) {
        ev->dialog = MENU_DIALOG_CLOSING;
        Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
    }
}

void LoadMenu_UpdatePortFlags(s32 port, Flags8 *flags) {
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
