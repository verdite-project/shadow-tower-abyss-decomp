#include "game/core.h"
#include "game/mdl.h"
#include "game/ui_types.h"
#include "game/save.h"
#include "game/ui.h"
#include "game/math.h"
#include "sdk/stdio.h"
#include "game/sound.h"
#include "game/input_port.h"

/* The save slot each row of the slot list shows (-1: none). */
typedef struct {
    s32 slot[8];
} SlotRows;

/* Defined at the end of this unit, after its users; its type is this unit's own. */
extern SlotRows load_slot_rows_init;

static void LoadMenu_DrawSlotText(UiSpriteDraw *spr, s32 unused, u32 kind, s32 slot);
static void LoadMenu_LerpSlotRow(f32 *out_x, f32 *out_y, u8 *out_rgba, f32 pos);
static void LoadMenu_HandleSlotInput(MenuEvent *ev);
static void LoadMenu_ConfirmLoad(MenuEvent *ev);
static void LoadMenu_ReadSlot(MenuEvent *ev);

SlotMenuState load_slot_menu;
MenuDialog load_slot_dialog;
s32 menu_cursors[2];
f32 load_slot_scroll;

void LoadMenu_DrawSlotList(MenuEvent *ev) {
    f32 x;
    f32 y;
    UiColor color;
    SlotRows rows;
    UiElem elem;
    UiList *list;
    UiSpriteGroup *groups;
    s32 off;
    u32 row;
    s32 i;
    s32 pos;
    s32 *out;
    s32 slot;
    u32 unused;

    rows = load_slot_rows_init;
    list = MenuLayout_Get(LAYOUT_SAVELOAD)->lists[1];
    groups = MenuLayout_GetGroups(LAYOUT_SAVELOAD);
    Menu_ShowSwingLists(MENU_SWING_LEFT);
    Ui_FlushSprites();
    if (ev->event == MENU_EV_IDLE) {
        load_slot_menu.alpha += 8.0f;
    }

    Ui_SetAlphaClamped((s32)load_slot_menu.alpha);
    switch (load_slot_menu.scroll) {
    case 1:
        load_slot_scroll = Approachf(load_slot_scroll, 2.0f, 2.0f);
        if (load_slot_menu.scroll_time < 0.0f) {
            load_slot_menu.scroll_time = 10.0f;
            load_slot_menu.scroll = 10;
            load_slot_menu.slot = 6;
            load_slot_scroll = 15.0f;
        } else {
            load_slot_menu.scroll_time -= 1.0f;
        }

        break;
    case 3:
        load_slot_scroll = Approachf(load_slot_scroll, 13.0f, 2.0f);
        if (load_slot_menu.scroll_time < 0.0f) {
            load_slot_menu.scroll_time = 10.0f;
            load_slot_scroll = 0.0f;
            load_slot_menu.scroll = 10;
            load_slot_menu.slot = 0;
        } else {
            load_slot_menu.scroll_time -= 1.0f;
        }

        break;
    case 10:
        load_slot_scroll = Approachf(load_slot_scroll, load_slot_menu.slot + 4, 5.0f);
        if (load_slot_menu.scroll_time < 0.0f) {
            load_slot_menu.scroll = 0;
            load_slot_menu.flags.f.b0 = 1;
        } else {
            load_slot_menu.scroll_time -= 1.0f;
        }

        break;
    default:
        load_slot_scroll =
                load_slot_scroll - (load_slot_scroll - (f32)(load_slot_menu.slot + 4)) / 4.0f;
        break;
    }

    i = 0;
    pos = (s32)load_slot_scroll;
    out = rows.slot;
    for (; i < 5; i++) {
        if (pos - 5 >= 0 && pos - 5 < 7) {
            *out = pos - 5;
        } else {
            *out = -1;
        }

        pos++;
        out++;
    }

    row = 0;
    if (row < list->count) {
        off = 0;
        do {
            elem = *(UiElem *)((s8 *)list->elems + off);
            LoadMenu_LerpSlotRow(&x, &y, color.b, load_slot_scroll + (f32)(s32)row);
            elem.x = x;
            elem.y = y;
            elem.color = color;
            slot = rows.slot[((s32)load_slot_scroll + row) % list->count];
            if (slot != -1) {
                Ui_DrawList(&elem, &groups[elem.group], LoadMenu_DrawSlotText, slot);
            }

            off += 0x40;
            row++;
        } while (row < list->count);
    }

    Ui_DrawScrollFrameEx(
            ev->menu == MENU_LOAD_SLOTS, load_slot_menu.flags.f.b1, 1, 7, load_slot_menu.slot);
    Ui_FlushSprites();
    Ui_SetAlphaClamped(0x80);
}

/* Needs mwcps2-3.0b38 (config/game_cflags.txt): b52 emits addiu at the switch range check. */

static void LoadMenu_DrawSlotText(UiSpriteDraw *spr, s32 unused, u32 kind, s32 slot) {
    Mtx2 xform = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
    PlayerSummary *summary = &card_options[SaveSys_GetPort()].slots[slot];
    s32 interrupted = Save_GetSlotInfo(0)[slot];
    char buf[256] = { 0 };
    CardFiles files = { 0 };
    UiColor color;
    u8 location;

    color.w = 0x80808080;
    color.c.a = spr->color.b[3] * 2;
    SaveSys_GetFileStates(&files);
    if (kind < 2000) {
        xform.x = spr->x;
        xform.y = spr->y;
        Ui_DrawSprite(spr->tex, spr->rect.f, spr->uv.v, &spr->color, &xform, kind);

        return;
    }

    if ((location = summary->location) != 0 && interrupted == 0) {
        switch (kind) {
        case 2001:
            break;
        case 2002:
            if (summary->new_game_plus) {
                color.c.r = 0x20;
                color.c.g = 0x20;
            }

            sprintf(buf, "SAVEDATA %d", slot + 1);
            Text_Draw(spr->left, spr->top, buf, TEXT_ALIGN_LEFT, color, 1.0f);
            break;
        case 2003:
            sprintf(buf, "HP %4d/%4d", summary->hp, summary->hp_max);
            Text_Draw(spr->left, spr->top, buf, TEXT_ALIGN_LEFT, color, 0.9f);
            break;
        case 2004:
            sprintf(buf, "MP %4d/%4d", summary->mp, summary->mp_max);
            Text_Draw(spr->left, spr->top, buf, TEXT_ALIGN_LEFT, color, 0.9f);
            break;
        case 2005:
            Text_Draw(spr->left, spr->top, "LOCATION", TEXT_ALIGN_LEFT, color, 0.9f);
            break;
        case 2006:
            sprintf(buf, "TIME %2d:%2d:%2d", summary->time_h, summary->time_m, summary->time_s);
            Text_Draw(spr->left, spr->top, buf, TEXT_ALIGN_LEFT, color, 0.9f);
            break;
        case 2007:
            Text_Draw(spr->left, spr->top, DbMap_GetLocationName(location / 10), TEXT_ALIGN_LEFT,
                    color, 0.9f);
            break;
        }
    } else {
        switch (kind) {
        case 2001:
            break;
        case 2002:
            if (files.slots[slot] == SAVE_FILE_DAMAGED || files.sys[3] == SAVE_FILE_DAMAGED ||
                    interrupted != 0) {
                color.w = 0x80404080;
                color.c.a = spr->color.b[3] * 2;
                Text_Draw(spr->left, spr->top, Msg_GetText(MSG_CORRUPT_FILE), TEXT_ALIGN_LEFT,
                        color, 1.0f);
            } else {
                Text_Draw(spr->left, spr->top, " EMPTY ", TEXT_ALIGN_LEFT, color, 1.0f);
            }

            break;
        case 2005:
            Text_Draw(spr->left, spr->top, "LOCATION", TEXT_ALIGN_LEFT, color, 0.9f);
            break;
        case 2003:
        case 2004:
        case 2006:
        case 2007:
            Text_Draw(spr->left, spr->top, "----", TEXT_ALIGN_LEFT, color, 0.9f);
            break;
        }
    }
}

static void LoadMenu_LerpSlotRow(f32 *out_x, f32 *out_y, u8 *out_rgba, f32 pos) {
    s32 row;
    UiList *list;
    UiElem row_a;
    UiElem row_b;
    f32 frac;
    f32 inv;

    row = pos;
    list = MenuLayout_Get(LAYOUT_SAVELOAD)->lists[1];
    row_a = list->elems[row % list->count];
    row_b = list->elems[(row + 1) % list->count];
    frac = pos - row;
    inv = 1.0f - frac;
    *out_x = row_a.x * frac + row_b.x * inv;
    *out_y = row_a.y * frac + row_b.y * inv;
    out_rgba[0] = (s32)((f32)(u32)row_a.color.b[0] * frac + (f32)(u32)row_b.color.b[0] * inv);
    out_rgba[1] = (s32)((f32)(u32)row_a.color.b[1] * frac + (f32)(u32)row_b.color.b[1] * inv);
    out_rgba[2] = (s32)((f32)(u32)row_a.color.b[2] * frac + (f32)(u32)row_b.color.b[2] * inv);
    out_rgba[3] = (s32)((f32)(u32)row_a.color.b[3] * frac + (f32)(u32)row_b.color.b[3] * inv);
    if (out_rgba[0] == 0x7F) {
        out_rgba[0] = 0x80;
    }

    if (out_rgba[1] == 0x7F) {
        out_rgba[1] = 0x80;
    }

    if (out_rgba[2] == 0x7F) {
        out_rgba[2] = 0x80;
    }

    if (out_rgba[3] == 0x7F) {
        out_rgba[3] = 0x80;
    }
}

void LoadMenu_UpdateSlotList(MenuEvent *ev) {
    switch (ev->event) {
    case MENU_EV_ENTER:
        load_slot_scroll = 0.0f;
        load_slot_menu.slot = menu_cursors[SaveSys_GetPort()];
        load_slot_menu.flags.f.b0 = 1;
        load_slot_menu.alpha = 0;
        load_slot_scroll = load_slot_menu.slot + 1;
        break;
    case MENU_EV_IDLE:
        if (load_slot_menu.flags.f.b0) {
            LoadMenu_HandleSlotInput(ev);
            ev->buttons = 0;
        }

        break;
    }
}

static void LoadMenu_HandleSlotInput(MenuEvent *ev) {
    CardFiles files = { 0 };
    s32 slot;
    s32 buttons;

    if (SaveSys_GetCurCardKind() != SAVE_CARD_FORMATTED) {
        MenuDialog_Init(
                &load_slot_dialog, MSG_CARD_REMOVED, MENU_PROMPT_OK, LoadMenu_LeaveOnOk, 0, 1.0f);
        MenuDialog_Open(&load_slot_dialog);
        ev->dialog = MENU_DIALOG_OPEN;
        load_slot_menu.unk_4 = 0;
        load_slot_menu.unk_10 = 0;
        load_slot_menu.flags.f.b0 = 0;
    }

    load_slot_menu.flags.f.b1 = 1;
    buttons = ev->buttons;
    if (buttons & PAD_UP) {
        load_slot_menu.slot--;
        Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
        if (load_slot_menu.slot < 0) {
            load_slot_menu.scroll_time = 10.0f;
            load_slot_menu.scroll = 1;
            load_slot_menu.flags.f.b0 = 0;
        }
    } else if (buttons & PAD_DOWN) {
        load_slot_menu.slot++;
        Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
        if (load_slot_menu.slot > 6) {
            load_slot_menu.scroll_time = 10.0f;
            load_slot_menu.scroll = 3;
            load_slot_menu.flags.f.b0 = 0;
        }
    } else if (buttons & PAD_CIRCLE) {
        SaveSys_GetFileStates(&files);
        slot = load_slot_menu.slot;
        if (files.slots[slot] != SAVE_FILE_PRESENT ||
                card_options[SaveSys_GetPort()].slots[slot].location == 0 ||
                Save_GetSlotInfo(0)[load_slot_menu.slot] != 0) {
            Snd_PlaySe(SE_MENU_ERROR, ev->se_volume);
        } else {
            Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
            MenuDialog_Init(&load_slot_dialog, MSG_CONFIRM_LOAD, MENU_PROMPT_OK_CANCEL,
                    LoadMenu_ConfirmLoad, 0, 1.0f);
            MenuDialog_Open(&load_slot_dialog);
            ev->dialog = MENU_DIALOG_OPEN;
            load_slot_menu.flags.f.b0 = 0;
        }
    } else if (buttons & PAD_CROSS) {
        ev->menu = MenuStack_Pop();
        ev->buttons = 0;
        ev->event = MENU_EV_LEAVE;
        Snd_PlaySe(SE_MENU_SWITCH, ev->se_volume);
    }
}

static void LoadMenu_ConfirmLoad(MenuEvent *ev) {
    if (SaveSys_GetCurCardKind() != SAVE_CARD_FORMATTED) {
        MenuDialog_Init(
                &load_slot_dialog, MSG_CARD_REMOVED, MENU_PROMPT_OK, LoadMenu_LeaveOnOk, 0, 1.0f);
        MenuDialog_Open(&load_slot_dialog);
        ev->dialog = MENU_DIALOG_OPEN;
        load_slot_menu.unk_4 = 0;
        load_slot_menu.unk_10 = 0;
        load_slot_menu.flags.f.b0 = 0;
    }

    if (ev->buttons & PAD_CIRCLE) {
        MenuDialog_Init(
                &load_slot_dialog, MSG_LOADING, MENU_PROMPT_NONE, LoadMenu_ReadSlot, 0, 1.0f);
        MenuDialog_Open(&load_slot_dialog);
        ev->dialog = MENU_DIALOG_OPEN;
        load_slot_menu.unk_4 = 0;
        load_slot_menu.step = 0;
        load_slot_menu.unk_10 = 0;
        load_slot_menu.flags.f.b0 = 0;
        Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
    }

    if (ev->buttons & PAD_CROSS) {
        load_slot_menu.flags.f.b0 = 1;
        ev->dialog = MENU_DIALOG_CLOSING;
        Snd_PlaySe(SE_MENU_DECIDE, ev->se_volume);
    }
}

static inline s32 LoadMenu_SummaryDiffers(PlayerSummary *listed, PlayerSummary *saved) {
    if (listed->hp != saved->hp || listed->mp != saved->mp || listed->hp_max != saved->hp_max ||
            listed->mp_max != saved->mp_max || listed->new_game_plus != saved->new_game_plus ||
            listed->cunes != saved->cunes || listed->location != saved->location) {
        return 1;
    }

    return 0;
}

static void LoadMenu_ReadSlot(MenuEvent *ev) {
    CardFiles files = { 0 };
    SaveData *save;
    SaveOptions *opts;
    s32 status;

    SaveSys_GetPort();
    save = Menu_GetStateBuf(0);
    opts = Menu_GetStateBuf(1);
    if (SaveSys_GetCurCardKind() != SAVE_CARD_FORMATTED) {
        MenuDialog_Init(
                &load_slot_dialog, MSG_CARD_REMOVED, MENU_PROMPT_OK, LoadMenu_LeaveOnOk, 0, 1.0f);
        MenuDialog_Open(&load_slot_dialog);
        ev->dialog = MENU_DIALOG_OPEN;
        load_slot_menu.unk_4 = 0;
        load_slot_menu.unk_10 = 0;
        load_slot_menu.flags.f.b0 = 0;
    }

    load_slot_menu.flags.f.b1 = 0;
    switch (load_slot_menu.step) {
    case 0:
        if (!SaveSys_StartScan(0, 0)) {
            load_slot_menu.step++;
        }

        break;
    case 1:
        SaveSys_GetRequest(&status);
        if (status == 0) {
            load_slot_menu.step++;
        }

        if (status == 1) {
            MenuDialog_Init(&load_slot_dialog, MSG_CARD_REMOVED, MENU_PROMPT_OK, LoadMenu_LeaveOnOk,
                    0, 1.0f);
            MenuDialog_Open(&load_slot_dialog);
            ev->dialog = MENU_DIALOG_OPEN;
            load_slot_menu.unk_4 = 0;
            load_slot_menu.unk_10 = 0;
            load_slot_menu.flags.f.b0 = 0;
        }

        break;
    case 2:
        SaveSys_GetFileStates(&files);
        switch (files.slots[load_slot_menu.slot]) {
        case SAVE_FILE_DAMAGED:
            MenuDialog_Init(&load_slot_dialog, MSG_LOAD_CORRUPT, MENU_PROMPT_OK,
                    LoadMenu_ReturnToList, 0, 1.0f);
            MenuDialog_Open(&load_slot_dialog);
            ev->dialog = MENU_DIALOG_OPEN;
            load_slot_menu.flags.f.b0 = 0;

            return;
        case SAVE_FILE_NONE:
            break;
        case SAVE_FILE_PRESENT:
            break;
        }

        if (files.sys[3] == SAVE_FILE_PRESENT) {
            if (!SaveSys_StartReadFile(-1, opts, 0xF0)) {
                load_slot_menu.step++;
            }
        } else {
            load_slot_menu.step++;
            load_slot_menu.step++;
        }

        break;
    case 3:
        do {
            SaveSys_Update();
            SaveSys_GetRequest(&status);
        } while (status == 2);

        if (status == 0) {
            load_slot_menu.step++;
        }

        if (status == 1) {
            MenuDialog_Init(&load_slot_dialog, MSG_CARD_REMOVED, MENU_PROMPT_OK, LoadMenu_LeaveOnOk,
                    0, 1.0f);
            MenuDialog_Open(&load_slot_dialog);
            ev->dialog = MENU_DIALOG_OPEN;
            load_slot_menu.unk_4 = 0;
            load_slot_menu.unk_10 = 0;
            load_slot_menu.flags.f.b0 = 0;
        }

        break;
    case 4:
        if (!SaveSys_StartReadFile(load_slot_menu.slot, save, 0x7C20)) {
            load_slot_menu.step++;
        }

        break;
    case 5:
        do {
            SaveSys_Update();
            SaveSys_GetRequest(&status);
        } while (status == 2);

        if (status == 0) {
            if (LoadMenu_SummaryDiffers(&opts->slots[load_slot_menu.slot], &save->player.summary)) {
                MenuDialog_Init(&load_slot_dialog, MSG_LOAD_CORRUPT, MENU_PROMPT_OK,
                        LoadMenu_ReturnToList, 0, 1.0f);
                MenuDialog_Open(&load_slot_dialog);
                ev->dialog = MENU_DIALOG_OPEN;
                load_slot_menu.flags.f.b0 = 0;
            } else {
                MenuDialog_Init(&load_slot_dialog, MSG_LOAD_DONE, MENU_PROMPT_OK,
                        LoadMenu_FinishLoad, 0, 1.0f);
                MenuDialog_Open(&load_slot_dialog);
                ev->dialog = MENU_DIALOG_OPEN;
            }
        }

        if (status == 1) {
            MenuDialog_Init(&load_slot_dialog, MSG_CARD_REMOVED, MENU_PROMPT_OK, LoadMenu_LeaveOnOk,
                    0, 1.0f);
            MenuDialog_Open(&load_slot_dialog);
            ev->dialog = MENU_DIALOG_OPEN;
            load_slot_menu.unk_4 = 0;
            load_slot_menu.unk_10 = 0;
            load_slot_menu.flags.f.b0 = 0;
        }

        break;
    }
}

void LoadMenu_LeaveOnOk(MenuEvent *ev) {
    if (ev->buttons & PAD_CIRCLE) {
        ev->dialog = MENU_DIALOG_CLOSING;
        ev->menu = MenuStack_Pop();
        ev->buttons = 0;
        ev->event = MENU_EV_LEAVE;
        Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
    }
}

SlotRows load_slot_rows_init = { -1, 0, 0, 0, 0, 0, 0, 0 };
