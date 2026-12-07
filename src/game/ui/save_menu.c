#include "game/player.h"
#include "game/core.h"
#include "game/mdl.h"
#include "game/ui_types.h"
#include "game/save.h"
#include "game/ui.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/math.h"
#include "game/sound.h"
#include "game/math.h"
#include "game/input_port.h"

Mtx2 save_slot_text_identity = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
CardMenuState save_card_menu;
MenuDialog save_card_dialog;
SlotMenuState save_slot_menu;
MenuDialog save_slot_dialog;
s32 save_clear_data;
f32 save_slot_scroll;

void SaveMenu_DrawSlotList(MenuEvent *ev) {
    f32 x;
    f32 y;
    UiColor color;
    s32 rows[] = { -1, 0, 0, 0, 0 };
    UiElem elem;
    UiList *list;
    UiSpriteGroup *groups;
    s32 off;
    u32 row;
    s32 i;
    s32 pos;
    s32 slot;

    list = MenuLayout_Get(LAYOUT_SAVELOAD)->lists[1];
    groups = MenuLayout_GetGroups(LAYOUT_SAVELOAD);
    Menu_ShowSwingLists(MENU_SWING_LEFT);
    Ui_FlushSprites();
    if (ev->event == MENU_EV_IDLE) {
        save_slot_menu.alpha += 8.0f;
    }

    Ui_SetAlphaClamped((s32)save_slot_menu.alpha);
    switch (save_slot_menu.scroll) {
    case 1:
        save_slot_scroll = Approachf(save_slot_scroll, 2.0f, 2.0f);
        if (save_slot_menu.scroll_time < 0.0f) {
            save_slot_menu.scroll_time = 10.0f;
            save_slot_menu.scroll = 10;
            save_slot_menu.slot = 6;
            save_slot_scroll = 15.0f;
        } else {
            save_slot_menu.scroll_time -= 1.0f;
        }

        break;
    case 3:
        save_slot_scroll = Approachf(save_slot_scroll, 13.0f, 2.0f);
        if (save_slot_menu.scroll_time < 0.0f) {
            save_slot_menu.scroll_time = 10.0f;
            save_slot_scroll = 0.0f;
            save_slot_menu.scroll = 10;
            save_slot_menu.slot = 0;
        } else {
            save_slot_menu.scroll_time -= 1.0f;
        }

        break;
    case 10:
        save_slot_scroll = Approachf(save_slot_scroll, save_slot_menu.slot + 4, 5.0f);
        if (save_slot_menu.scroll_time < 0.0f) {
            save_slot_menu.scroll = 0;
            save_slot_menu.flags.f.b0 = 1;
        } else {
            save_slot_menu.scroll_time -= 1.0f;
        }

        break;
    default:
        save_slot_scroll =
                save_slot_scroll - (save_slot_scroll - (f32)(save_slot_menu.slot + 4)) / 4.0f;
        break;
    }

    pos = (s32)save_slot_scroll;
    for (i = 0; i < 5; i++) {
        slot = pos - 5;
        if (slot >= 0 && slot < 7) {
            rows[i] = slot;
        } else {
            rows[i] = -1;
        }

        pos++;
    }

    row = 0;
    if (row < list->count) {
        off = 0;
        do {
            {
                u32 idx;

                elem = *(UiElem *)((u8 *)list->elems + off);
                SaveMenu_LerpSlotRow(&x, &y, &color.c.r, save_slot_scroll + (f32)(s32)row);
                elem.x = x;
                elem.y = y;
                elem.color = color;
                if (rows[idx = ((s32)save_slot_scroll + row) % list->count] != -1) {
                    Ui_DrawList(&elem, &groups[elem.group], SaveMenu_DrawSlotText, rows[idx]);
                }
            }
            row++;
            off += 0x40;
        } while (row < list->count);
    }

    Ui_DrawScrollFrameEx(
            ev->menu == MENU_SAVE_SLOTS, save_slot_menu.flags.f.b1, 1, 7, save_slot_menu.slot);
    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
    Ui_SetAlphaClamped(0x80);
}

static void SaveMenu_HandleSlotInput(MenuEvent *ev);
static void SaveMenu_CheckCardRemoved(MenuEvent *ev, s32 while_saving);
static void SaveMenu_ConfirmSave(MenuEvent *ev);
static void SaveMenu_WriteSlot(MenuEvent *ev);
static void SaveMenu_LeaveOnOk(MenuEvent *ev);
static void SaveMenu_ReturnToList(MenuEvent *ev);
static void SaveMenu_DrawPort(UiSpriteDraw *spr, s32 port, u32 kind);
static void SaveMenu_HandlePortInput(MenuEvent *ev);
static void SaveMenu_ConfirmFormat(MenuEvent *ev);

/* Needs mwcps2-3.0b38 (config/game_cflags.txt): b52 emits addiu at the switch range check. */

void SaveMenu_DrawSlotText(UiSpriteDraw *spr, s32 unused, u32 kind, s32 slot) {
    Mtx2 xform;
    UiColor color;
    PlayerSummary *summary;
    s32 interrupted;
    s32 location;

    xform = save_slot_text_identity;
    summary = &card_options[SaveSys_GetPort()].slots[slot];
    interrupted = Save_GetSlotInfo(0)[slot];
    {
        char buf[256] = { 0 };
        CardFiles files = { 0 };

        SaveSys_GetFileStates(&files);
        color.w = 0x80808080;
        color.b[3] = spr->color.b[3] * 2;
        if (kind < 2000) {
            xform.x = spr->x;
            xform.y = spr->y;
            Ui_DrawSprite(spr->tex, spr->rect.f, spr->uv.v, &spr->color, &xform, kind);

            return;
        }

        location = summary->location;
        if (location != 0 && interrupted == 0) {
            switch (kind) {
            case 2001:
                break;
            case 2002:
                if (summary->new_game_plus) {
                    color.b[0] = 0x20;
                    color.b[1] = 0x20;
                }

                sprintf(buf, "SAVEDATA%d", slot + 1);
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
                Text_Draw(spr->left, spr->top, DbMap_GetLocationName((u8)location / 10),
                        TEXT_ALIGN_LEFT, color, 0.9f);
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
                    color.b[3] = spr->color.b[3] * 2;
                    Text_Draw(spr->left, spr->top, Msg_GetText(MSG_CORRUPT_FILE), TEXT_ALIGN_LEFT,
                            color, 1.0f);
                } else {
                    Text_Draw(spr->left, spr->top, " EMPTY ", TEXT_ALIGN_LEFT, color, 1.0f);
                }

                break;
            case 2005:
                Text_Draw(spr->left, spr->top, "----", TEXT_ALIGN_LEFT, color, 0.9f);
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
}

void SaveMenu_LerpSlotRow(f32 *out_x, f32 *out_y, u8 *out_rgba, f32 pos) {
    s32 row;
    UiList *list;
    UiElem row_a;
    UiElem row_b;
    f32 frac;
    f32 inv;
    f32 ca;
    f32 cb;

    row = (s32)pos;
    list = MenuLayout_Get(LAYOUT_SAVELOAD)->lists[1];
    row_a = list->elems[row % list->count];
    row_b = list->elems[(row + 1) % list->count];
    frac = pos - (f32)row;
    inv = 1.0f - frac;
    *out_x = row_a.x * frac + row_b.x * inv;
    *out_y = row_a.y * frac + row_b.y * inv;
    ca = u2f(row_a.color.b[0]);
    cb = u2f(row_b.color.b[0]);
    out_rgba[0] = (s32)(ca * frac + cb * inv);
    ca = u2f(row_a.color.b[1]);
    cb = u2f(row_b.color.b[1]);
    out_rgba[1] = (s32)(ca * frac + cb * inv);
    ca = u2f(row_a.color.b[2]);
    cb = u2f(row_b.color.b[2]);
    out_rgba[2] = (s32)(ca * frac + cb * inv);
    ca = u2f(row_a.color.b[3]);
    cb = u2f(row_b.color.b[3]);
    out_rgba[3] = (s32)(ca * frac + cb * inv);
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

void SaveMenu_UpdateSlotList(MenuEvent *ev) {
    switch (ev->event) {
    case MENU_EV_ENTER:
        save_slot_scroll = 0.0f;
        save_slot_menu.slot = Menu_GetCursor(SaveSys_GetPort());
        save_slot_menu.alpha = 0.0f;
        save_slot_scroll = save_slot_menu.slot + 1;
        save_slot_menu.flags.f.b0 = 1;
        break;
    case MENU_EV_IDLE:
        if (save_slot_menu.flags.f.b0) {
            SaveMenu_HandleSlotInput(ev);
            ev->buttons = 0;
        }

        break;
    }
}

static void SaveMenu_HandleSlotInput(MenuEvent *ev) {
    CardFiles files = { 0 };
    s32 buttons;
    s32 no_space;
    s32 msg_id;

    SaveMenu_CheckCardRemoved(ev, 0);
    save_slot_menu.flags.f.b1 = 1;
    buttons = ev->buttons;
    if (buttons & PAD_UP) {
        save_slot_menu.slot--;
        Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
        if (save_slot_menu.slot < 0) {
            save_slot_menu.scroll_time = 10.0f;
            save_slot_menu.scroll = 1;
            save_slot_menu.flags.f.b0 = 0;
        }
    } else if (buttons & PAD_DOWN) {
        save_slot_menu.slot++;
        Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
        if (save_slot_menu.slot > 6) {
            save_slot_menu.scroll_time = 10.0f;
            save_slot_menu.scroll = 3;
            save_slot_menu.flags.f.b0 = 0;
        }
    } else if (buttons & PAD_CIRCLE) {
        Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
        SaveSys_GetFileStates(&files);
        switch (files.slots[save_slot_menu.slot]) {
        case SAVE_FILE_DAMAGED:
            if ((files.sys[0] == SAVE_FILE_PRESENT) & (files.sys[1] == SAVE_FILE_PRESENT) &
                    (files.sys[2] == SAVE_FILE_PRESENT) & (files.sys[3] == SAVE_FILE_PRESENT)) {
                no_space = (u32)SaveSys_GetCurFreeClusters() < 0x24;
                msg_id = 0x89;
            } else {
                no_space = SaveSys_GetCurFreeClusters() < 0x6F;
                msg_id = 0x7C;
            }

            if (no_space) {
                MenuDialog_Init(
                        &save_slot_dialog, msg_id, MENU_PROMPT_OK, SaveMenu_ReturnToList, 0, 1.0f);
                MenuDialog_Open(&save_slot_dialog);
                ev->dialog = MENU_DIALOG_OPEN;
                save_slot_menu.flags.f.b0 = 0;
                break;
            }

        case SAVE_FILE_PRESENT:
            MenuDialog_Init(&save_slot_dialog, MSG_CONFIRM_OVERWRITE, MENU_PROMPT_OK_CANCEL,
                    SaveMenu_ConfirmSave, 0, 1.0f);
            MenuDialog_Open(&save_slot_dialog);
            ev->dialog = MENU_DIALOG_OPEN;
            save_slot_menu.flags.f.b0 = 0;
            break;
        case SAVE_FILE_NONE:
            if ((files.sys[0] == SAVE_FILE_PRESENT) & (files.sys[1] == SAVE_FILE_PRESENT) &
                    (files.sys[2] == SAVE_FILE_PRESENT) & (files.sys[3] == SAVE_FILE_PRESENT)) {
                no_space = (u32)SaveSys_GetCurFreeClusters() < 0x24;
                msg_id = 0x89;
            } else {
                no_space = SaveSys_GetCurFreeClusters() < 0x6F;
                msg_id = 0x7C;
            }

            if (no_space) {
                MenuDialog_Init(
                        &save_slot_dialog, msg_id, MENU_PROMPT_OK, SaveMenu_ReturnToList, 0, 0.9f);
                MenuDialog_Open(&save_slot_dialog);
                ev->dialog = MENU_DIALOG_OPEN;
                save_slot_menu.flags.f.b0 = 0;
            } else if (Save_GetSlotInfo(0)[save_slot_menu.slot]) {
                MenuDialog_Init(&save_slot_dialog, MSG_CONFIRM_OVERWRITE, MENU_PROMPT_OK_CANCEL,
                        SaveMenu_ConfirmSave, 0, 1.0f);
                MenuDialog_Open(&save_slot_dialog);
                ev->dialog = MENU_DIALOG_OPEN;
                save_slot_menu.flags.f.b0 = 0;
            } else {
                MenuDialog_Init(&save_slot_dialog, MSG_CONFIRM_SAVE, MENU_PROMPT_OK_CANCEL,
                        SaveMenu_ConfirmSave, 0, 1.0f);
                MenuDialog_Open(&save_slot_dialog);
                ev->dialog = MENU_DIALOG_OPEN;
                save_slot_menu.flags.f.b0 = 0;
            }

            break;
        }
    } else if (buttons & PAD_CROSS) {
        ev->menu = MenuStack_Pop();
        ev->buttons = 0;
        ev->event = MENU_EV_LEAVE;
        Snd_PlaySe(SE_MENU_SWITCH, ev->se_volume);
    }
}

static void SaveMenu_CheckCardRemoved(MenuEvent *ev, s32 while_saving) {
    s32 msg_id;

    msg_id = 0;
    if (SaveSys_GetCurCardKind() != SAVE_CARD_FORMATTED) {
        if (while_saving == 0) {
            msg_id = 0x79;
        } else if (while_saving == 1) {
            msg_id = 0x7B;
        }

        MenuDialog_Init(&save_slot_dialog, msg_id, MENU_PROMPT_OK, SaveMenu_LeaveOnOk, 0, 1.0f);
        MenuDialog_Open(&save_slot_dialog);
        ev->dialog = MENU_DIALOG_OPEN;
        save_slot_menu.unk_4 = 0;
        save_slot_menu.unk_10 = 0;
        save_slot_menu.flags.f.b0 = 0;
    }
}

static void SaveMenu_ConfirmSave(MenuEvent *ev) {
    SaveMenu_CheckCardRemoved(ev, 0);
    if (ev->buttons & PAD_CIRCLE) {
        MenuDialog_Init(
                &save_slot_dialog, MSG_SAVING, MENU_PROMPT_NONE, SaveMenu_WriteSlot, 0, 1.0f);
        MenuDialog_Open(&save_slot_dialog);
        ev->dialog = MENU_DIALOG_OPEN;
        save_slot_menu.unk_4 = 0;
        save_slot_menu.step = 0;
        save_slot_menu.unk_10 = 0;
        save_slot_menu.flags.f.b0 = 0;
        Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
    } else if (ev->buttons & PAD_CROSS) {
        save_slot_menu.flags.f.b0 = 1;
        ev->dialog = MENU_DIALOG_CLOSING;
        Snd_PlaySe(SE_MENU_DECIDE, ev->se_volume);
    }
}

static inline void SaveMenu_CheckRemovedInline(MenuEvent *ev, s32 status) {
    if (status == SAVE_CARD_ABSENT) {
        MenuDialog_Init(&save_slot_dialog, MSG_CARD_REMOVED_SAVING, MENU_PROMPT_OK,
                SaveMenu_LeaveOnOk, 0, 1.0f);
        MenuDialog_Open(&save_slot_dialog);
        ev->dialog = MENU_DIALOG_OPEN;
        save_slot_menu.unk_4 = 0;
        save_slot_menu.unk_10 = 0;
        save_slot_menu.flags.f.b0 = 0;
    }
}

static inline void SaveMenu_ShowSaveFailedInline(MenuEvent *ev) {
    MenuDialog_Init(
            &save_slot_dialog, MSG_SAVE_FAILED, MENU_PROMPT_OK, SaveMenu_ReturnToList, 0, 1.0f);
    MenuDialog_Open(&save_slot_dialog);
    ev->dialog = MENU_DIALOG_OPEN;
}

static void SaveMenu_WriteSlot(MenuEvent *ev) {
    s32 port;
    s32 status;
    PlayerData *player;

    port = SaveSys_GetPort();
    SaveMenu_CheckCardRemoved(ev, 1);
    save_slot_menu.flags.f.b1 = 0;
    switch (save_slot_menu.step) {
    case 0:
        if (SaveSys_StartScan(0, 0) == 0) {
            save_slot_menu.step++;
        }

        break;
    case 1:
        SaveSys_GetRequest(&status);
        if (status == 0) {
            save_slot_menu.step++;
        }

        SaveMenu_CheckRemovedInline(ev, status);
        break;
    case 2:
        Save_GetSlotInfo(0)[save_slot_menu.slot] = 1;
        if (SaveSys_StartWriteFile(7, Save_GetSlotInfo(0), 8) == 0) {
            save_slot_menu.step++;
            break;
        }

        SaveMenu_ShowSaveFailedInline(ev);
        break;
    case 3:
        do {
            SaveSys_Update();
            SaveSys_GetRequest(&status);
        } while (status == 2);

        if (status == 0) {
            save_slot_menu.step++;
        }

        SaveMenu_CheckRemovedInline(ev, status);
        break;
    case 4:
        Save_WriteOptions();
        Save_StoreGame();
        if (SaveSys_StartWriteFile(save_slot_menu.slot, Save_GetData(), sizeof(SaveData)) == 0) {
            save_slot_menu.step++;
            break;
        }

        SaveMenu_ShowSaveFailedInline(ev);
        break;
    case 5:
        do {
            SaveSys_Update();
            SaveSys_GetRequest(&status);
        } while (status == 2);

        if (status == 0) {
            save_slot_menu.step++;
        }

        SaveMenu_CheckRemovedInline(ev, status);
        break;
    case 6:
        Option_Store(&card_options[port].options);
        player = PlayerData_Get();
        card_options[port].slots[save_slot_menu.slot] = player->summary;
        if (SaveSys_StartWriteFile(-1, &card_options[port], sizeof(SaveOptions)) == 0) {
            save_slot_menu.step++;
            break;
        }

        SaveMenu_ShowSaveFailedInline(ev);
        break;
    case 7:
        do {
            SaveSys_Update();
            SaveSys_GetRequest(&status);
        } while (status == 2);

        if (status == 0) {
            save_slot_menu.step++;
        }

        SaveMenu_CheckRemovedInline(ev, status);
        break;
    case 8:
        Save_GetSlotInfo(0)[save_slot_menu.slot] = 0;
        if (SaveSys_StartWriteFile(7, Save_GetSlotInfo(0), 8) == 0) {
            save_slot_menu.step++;
            break;
        }

        SaveMenu_ShowSaveFailedInline(ev);
        break;
    case 9:
        do {
            SaveSys_Update();
            SaveSys_GetRequest(&status);
        } while (status == 2);

        if (status == 0) {
            MenuDialog_Init(&save_slot_dialog, MSG_SAVE_DONE, MENU_PROMPT_OK, SaveMenu_ReturnToList,
                    0, 1.0f);
            MenuDialog_Open(&save_slot_dialog);
            ev->dialog = MENU_DIALOG_OPEN;
            Menu_SetCursor(SaveSys_GetPort(), save_slot_menu.slot);
        }

        SaveMenu_CheckRemovedInline(ev, status);
        break;
    }
}

static void SaveMenu_LeaveOnOk(MenuEvent *ev) {
    if (ev->buttons & PAD_CIRCLE) {
        ev->dialog = MENU_DIALOG_CLOSING;
        ev->menu = MenuStack_Pop();
        ev->buttons = 0;
        ev->event = MENU_EV_LEAVE;
        Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
    }
}

static void SaveMenu_ReturnToList(MenuEvent *ev) {
    SaveMenu_CheckCardRemoved(ev, 0);
    if (ev->buttons & PAD_CIRCLE) {
        ev->dialog = MENU_DIALOG_CLOSING;
        save_slot_menu.flags.f.b0 = 1;
        Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
    }
}

void SaveMenu_SetClearData(s32 clear) {
    save_clear_data = clear != 0;
    save_card_menu.flags.f.b1 = 1;
}

void SaveMenu_DrawCardSelect(MenuEvent *ev) {
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;

    list = *(UiList **)MenuLayout_Get(LAYOUT_SAVELOAD);
    groups = MenuLayout_GetGroups(LAYOUT_SAVELOAD);
    if (ev->menu == MENU_SAVE_CARD) {
        save_card_menu.alpha += 16.0f;
    } else {
        save_card_menu.alpha -= 16.0f;
    }

    Ui_SetAlphaClamped(save_card_menu.alpha);
    for (i = 0; i < list->count; i++) {
        Ui_DrawList(&list->elems[i], &groups[list->elems[i].group], (UiDrawProc *)SaveMenu_DrawPort,
                save_card_menu.port);
    }

    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
    Ui_FlushSprites();
    Ui_SetAlphaClamped(0x80);
}

void SaveMenu_UpdateCardSelect(MenuEvent *ev) {
    SaveMenu_UpdatePortFlags(0, &save_card_menu.card[0].flags);
    SaveMenu_UpdatePortFlags(1, &save_card_menu.card[1].flags);
    switch (ev->event) {
    case MENU_EV_ENTER:
        save_card_menu.phase = 0.0f;
        save_card_menu.alpha = 0;
        save_card_menu.unk_4 = 0;
        save_card_menu.port = SaveSys_GetPort();
        if (save_clear_data != 0 && save_card_menu.flags.f.b1) {
            MenuDialog_Init(&save_card_dialog, MSG_SAVE_CLEAR_DATA, MENU_PROMPT_OK,
                    SaveMenu_CloseNotice, 0, 1.0f);
            MenuDialog_Open(&save_card_dialog);
            ev->dialog = MENU_DIALOG_OPEN;
            ev->modal = 1;
            save_card_menu.flags.f.b1 = 0;
        }

        break;
    case MENU_EV_IDLE:
        SaveMenu_HandlePortInput(ev);
        save_card_menu.phase += 0.1f;
        ev->buttons = 0;
        break;
    }
}

static void SaveMenu_DrawPort(UiSpriteDraw *spr, s32 port, u32 kind) {
    f32 *py;
    f32 *px;
    UiSprite *sprite;
    f32 alpha;
    Mtx2 xform = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
    UiColor color;

    if (kind < 500) {
        xform.x = spr->x;
        xform.y = spr->y;
        Ui_DrawSprite(spr->tex, spr->rect.f, spr->uv.v, &spr->color, &xform, kind);

        return;
    }

    switch (kind) {
    case 500:
        if (port == save_card_menu.port) {
            spr->color.b[0] = (s32)(64.0f + fabsf(64.0f * sinf(save_card_menu.phase)));
            spr->color.b[1] = (s32)(64.0f + fabsf(64.0f * sinf(save_card_menu.phase)));
            spr->color.b[2] = (s32)(64.0f + fabsf(64.0f * sinf(save_card_menu.phase)));
        } else {
            spr->color.b[0] = 0x40;
            spr->color.b[1] = 0x40;
            spr->color.b[2] = 0x40;
            spr->color.b[3] = 0x40;
        }

        if (save_card_menu.card[port].flags.f.b0) {
            xform.x = spr->x;
            xform.y = spr->y;
            Ui_DrawSprite(spr->tex, spr->rect.f, spr->uv.v, &spr->color, &xform, kind);
        }

        break;
    case 0x226:
        sprite = MenuLayout_GetGroups(LAYOUT_RES)[21].sprites;
        px = &xform.x;
        py = &xform.y;
        color.w = 0x30808080;
        xform.m[0] = 1.0f;
        xform.m[3] = 1.0f;
        *px = spr->left;
        *py = spr->top;
        color.w = (port == save_card_menu.port) ? 0x40808000 : 0x30808080;
        Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &color, &xform, kind);
        {
            char buf[16] = { 0 };

            color.w = 0x80808080;
            alpha = save_card_menu.alpha;
            if (alpha <= 0.0f) {
                color.b[3] = 0;
            } else if (alpha < 128.0f) {
                color.b[3] = color.b[3] * (s32)alpha / 128.0f;
            }

            sprintf(buf, "SLOT %d", port + 1);
            Text_Draw(8.0f + *px, 4.0f + *py, buf, TEXT_ALIGN_LEFT, color, 1.0f);
        }
        break;
    }
}

static void SaveMenu_HandlePortInput(MenuEvent *ev) {
    s32 buttons;

    buttons = ev->buttons;
    if (buttons & PAD_LEFT) {
        save_card_menu.port--;
        if (save_card_menu.port < 0) {
            save_card_menu.port = 1;
        }

        save_card_menu.phase = 0.0f;
        Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
    } else if (buttons & PAD_RIGHT) {
        save_card_menu.port++;
        if (save_card_menu.port > 1) {
            save_card_menu.port = 0;
        }

        save_card_menu.phase = 0.0f;
        Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
    } else if (buttons & PAD_CIRCLE) {
        if (save_card_menu.card[save_card_menu.port].flags.f.b0) {
            SaveSys_SetPort(save_card_menu.port);
            if (save_card_menu.card[save_card_menu.port].flags.f.b1) {
                MenuDialog_Init(&save_card_dialog, MSG_CHECKING_CARD, MENU_PROMPT_NONE,
                        SaveMenu_ScanCard, 0, 1.0f);
                MenuDialog_Open(&save_card_dialog);
                save_card_menu.step = 0;
                ev->dialog = MENU_DIALOG_OPEN;
                ev->modal = 1;
            } else {
                MenuDialog_Init(&save_card_dialog, MSG_CONFIRM_FORMAT, MENU_PROMPT_OK_CANCEL,
                        SaveMenu_ConfirmFormat, 0, 1.0f);
                MenuDialog_Open(&save_card_dialog);
                save_card_menu.step = 0;
                ev->dialog = MENU_DIALOG_OPEN;
                ev->modal = 1;
            }
        } else {
            MenuDialog_Init(&save_card_dialog, save_card_menu.port + MSG_NO_CARD_IN_SLOT,
                    MENU_PROMPT_OK, SaveMenu_CloseNotice, 0, 1.0f);
            MenuDialog_Open(&save_card_dialog);
            ev->dialog = MENU_DIALOG_OPEN;
            ev->modal = 1;
        }

        Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
    } else if (buttons & PAD_CROSS) {
        if (save_clear_data != 0) {
            MenuDialog_Init(&save_card_dialog, MSG_CONFIRM_TITLE, MENU_PROMPT_OK_CANCEL,
                    SaveMenu_ConfirmQuit, 0, 1.0f);
            MenuDialog_Open(&save_card_dialog);
            ev->dialog = MENU_DIALOG_OPEN;
            ev->modal = 1;
            Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
        } else {
            Snd_PlaySe(SE_MENU_SWITCH, ev->se_volume);
            ev->menu = MenuStack_Pop();
            ev->buttons = 0;
            ev->event = MENU_EV_LEAVE;
            save_card_menu.alpha = 128.0f;
        }
    }

    ev->buttons = 0;
}

static void SaveMenu_FinishFormat(MenuEvent *ev) {
    s32 port;
    s32 kind;
    s32 removed;

    port = SaveSys_GetPort();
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
        Save_BuildOptions(&card_options[port]);
        memset(Save_GetSlotInfo(0), 0, 8);
        save_card_menu.unk_4 = 0;
        save_card_menu.alpha = 128.0f;
        save_card_menu.step = 0;
        MenuStack_Push(MENU_SAVE_CARD);
        ev->menu = MENU_SAVE_SLOTS;
        ev->buttons = 0;
        ev->event = MENU_EV_LEAVE;
        ev->dialog = MENU_DIALOG_CLOSING;
        Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
    }
}

static void SaveMenu_Format(MenuEvent *ev) {
    s32 status = 0;

    SaveMenu_UpdatePortFlags(0, &save_card_menu.card[0].flags);
    SaveMenu_UpdatePortFlags(1, &save_card_menu.card[1].flags);
    switch (save_card_menu.step) {
    case 0:
        save_card_menu.step++;
        break;
    case 1:
        if (SaveSys_StartFormat(save_card_menu.step) != -1) {
            save_card_menu.step++;
        }

        break;
    case 2:
        SaveSys_GetRequest(&status);
        if (status == 0) {
            MenuDialog_Init(&save_card_dialog, MSG_FORMAT_DONE, MENU_PROMPT_OK,
                    SaveMenu_FinishFormat, 0, 1.0f);
            MenuDialog_Open(&save_card_dialog);
            save_card_menu.unk_4 = 0;
            save_card_menu.step = 0;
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
    }
}

static void SaveMenu_ConfirmFormat(MenuEvent *ev) {
    s32 kind;
    s32 removed;
    s32 buttons;

    SaveMenu_UpdatePortFlags(0, &save_card_menu.card[0].flags);
    SaveMenu_UpdatePortFlags(1, &save_card_menu.card[1].flags);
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

    if (removed == 0) {
        buttons = ev->buttons;
        if (buttons & PAD_CIRCLE) {
            MenuDialog_Init(
                    &save_card_dialog, MSG_FORMATTING, MENU_PROMPT_NONE, SaveMenu_Format, 0, 1.0f);
            MenuDialog_Open(&save_card_dialog);
            ev->dialog = MENU_DIALOG_OPEN;
            ev->modal = 1;
            Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
        } else if (buttons & PAD_CROSS) {
            ev->dialog = MENU_DIALOG_CLOSING;
            Snd_PlaySe(SE_MENU_DECIDE, ev->se_volume);
        }
    }
}
