#include "game/save.h"
#include "game/ui.h"
#include "sdk/stdio.h"
#include "sdk/math.h"
#include "game/sound.h"
#include "game/input_port.h"

static void LoadMenu_DrawPort(UiSpriteDraw *spr, s32 port, u32 kind);
static void LoadMenu_HandlePortInput(MenuEvent *ev);

void LoadMenu_ReturnToList(MenuEvent *ev) {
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
        ev->dialog = MENU_DIALOG_CLOSING;
        load_slot_menu.flags.f.b0 = 1;
        Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
    }
}

void LoadMenu_FinishLoad(MenuEvent *ev) {
    if (ev->buttons & PAD_CIRCLE) {
        ev->dialog = MENU_DIALOG_CLOSING;
        ev->flags.f.load_game = 1;
        load_slot_menu.flags.f.b0 = 0;
        Strm_SetFadeStep(-0x666);
        menu_cursors[SaveSys_GetPort()] = load_slot_menu.slot;
        Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
    }
}

void LoadMenu_DrawCardSelect(MenuEvent *ev) {
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;

    list = MenuLayout_Get(LAYOUT_SAVELOAD)->lists[0];
    groups = MenuLayout_GetGroups(LAYOUT_SAVELOAD);
    if (ev->event == MENU_EV_ENTER) {
        load_card_menu.card[0].flags.f.b0 = 0;
        load_card_menu.card[1].flags.f.b0 = 0;
    }

    if (ev->menu == MENU_LOAD_CARD) {
        load_card_menu.alpha += 16.0f;
    } else {
        load_card_menu.alpha -= 16.0f;
    }

    Ui_SetAlphaClamped(load_card_menu.alpha);
    for (i = 0; i < list->count; i++) {
        Ui_DrawList(&list->elems[i], &groups[list->elems[i].group], (UiDrawProc *)LoadMenu_DrawPort,
                load_card_menu.port);
    }

    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
    Ui_FlushSprites();
    Ui_SetAlphaClamped(0x80);
}

void LoadMenu_UpdateCardSelect(MenuEvent *ev) {
    LoadMenu_UpdatePortFlags(0, &load_card_menu.card[0].flags);
    LoadMenu_UpdatePortFlags(1, &load_card_menu.card[1].flags);
    switch (ev->event) {
    case MENU_EV_ENTER:
        load_card_menu.phase = 0.0f;
        load_card_menu.alpha = 0;
        load_card_menu.unk_4 = 0;
        load_card_menu.port = SaveSys_GetPort();
        break;
    case MENU_EV_IDLE:
        LoadMenu_HandlePortInput(ev);
        load_card_menu.phase += 0.1f;
        ev->buttons = 0;
        break;
    }
}

static void LoadMenu_DrawPort(UiSpriteDraw *spr, s32 port, u32 kind) {
    Mtx2 xform = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
    UiColor color;
    UiSprite *sprite;

    if (kind < 500) {
        xform.x = spr->x;
        xform.y = spr->y;
        Ui_DrawSprite(spr->tex, spr->rect.f, spr->uv.v, &spr->color, &xform, kind);

        return;
    }

    switch (kind) {
    case 500:
        if (port == load_card_menu.port) {
            spr->color.b[0] = (s32)(64.0f + fabsf(64.0f * sinf(load_card_menu.phase)));
            spr->color.b[1] = (s32)(64.0f + fabsf(64.0f * sinf(load_card_menu.phase)));
            spr->color.b[2] = (s32)(64.0f + fabsf(64.0f * sinf(load_card_menu.phase)));
        } else {
            spr->color.b[0] = 0x40;
            spr->color.b[1] = 0x40;
            spr->color.b[2] = 0x40;
            spr->color.b[3] = 0x40;
        }

        if (load_card_menu.card[port].flags.f.b0) {
            xform.x = spr->x;
            xform.y = spr->y;
            Ui_DrawSprite(spr->tex, spr->rect.f, spr->uv.v, &spr->color, &xform, kind);
        }

        break;
    case 0x226:
        sprite = MenuLayout_GetGroups(LAYOUT_RES)[21].sprites;
        color.w = 0x30808080;
        xform.m[0] = 1.0f;
        xform.m[3] = 1.0f;
        xform.x = spr->left;
        xform.y = spr->top;
        color.w = (port == load_card_menu.port) ? 0x40808000 : 0x30808080;
        Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &color, &xform, kind);
        {
            char buf[16] = { 0 };

            color.w = 0x80808080;
            if (load_card_menu.alpha < 0.0f) {
                color.b[3] = 0;
            } else if (load_card_menu.alpha <= 128.0f) {
                color.b[3] = color.b[3] * (s32)load_card_menu.alpha / 128.0f;
            }

            sprintf(buf, "SLOT %d", port + 1);
            Text_Draw(8.0f + xform.x, 4.0f + xform.y, buf, TEXT_ALIGN_LEFT, color, 1.0f);
        }
        break;
    }
}

static void LoadMenu_HandlePortInput(MenuEvent *ev) {
    s32 buttons;

    buttons = ev->buttons;
    if (buttons & PAD_LEFT) {
        load_card_menu.port--;
        if (load_card_menu.port < 0) {
            load_card_menu.port = 1;
        }

        load_card_menu.phase = 0;
        Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
    } else if (buttons & PAD_RIGHT) {
        load_card_menu.port++;
        if (load_card_menu.port > 1) {
            load_card_menu.port = 0;
        }

        load_card_menu.phase = 0;
        Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
    } else if (buttons & PAD_CIRCLE) {
        if (load_card_menu.card[load_card_menu.port].flags.f.b0) {
            SaveSys_SetPort(load_card_menu.port);
            if (load_card_menu.card[load_card_menu.port].flags.f.b1) {
                MenuDialog_Init(&load_card_dialog, MSG_CHECKING_CARD, MENU_PROMPT_NONE,
                        LoadMenu_ScanCard, 0, 1.0f);
                MenuDialog_Open(&load_card_dialog);
                load_card_menu.step = 0;
                ev->dialog = MENU_DIALOG_OPEN;
                ev->modal = 1;
            } else {
                MenuDialog_Init(&load_card_dialog, MSG_NO_SAVE_DATA, MENU_PROMPT_OK,
                        LoadMenu_CloseNoticeCheckCard, 0, 1.0f);
                MenuDialog_Open(&load_card_dialog);
                load_card_menu.step = 0;
                ev->dialog = MENU_DIALOG_OPEN;
                ev->modal = 1;
            }
        } else {
            MenuDialog_Init(&load_card_dialog, load_card_menu.port + MSG_NO_CARD_IN_SLOT,
                    MENU_PROMPT_OK, LoadMenu_CloseNotice, 0, 1.0f);
            MenuDialog_Open(&load_card_dialog);
            ev->dialog = MENU_DIALOG_OPEN;
            ev->modal = 1;
        }

        Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
    } else if (buttons & PAD_CROSS) {
        load_card_menu.alpha = 128.0f;
        ev->menu = MenuStack_Pop();
        ev->buttons = 0;
        ev->event = MENU_EV_LEAVE;
        Snd_PlaySe(SE_MENU_SWITCH, ev->se_volume);
    }

    ev->buttons = 0;
}

MenuDialog load_card_dialog;
