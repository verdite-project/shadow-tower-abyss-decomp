#include "game/ui.h"
#include "sdk/string.h"
#include "sdk/stdio.h"

static void MenuDialog_DrawSprite(UiSpriteDraw *sprite, s32 id, u32 mode, MenuDialog *dlg);

void MenuDialog_Init(MenuDialog *d, s32 msg, s32 prompt, void (*on_ready)(MenuEvent *),
        void (*on_draw)(MenuEvent *), f32 scale) {
    d->msg = msg;
    d->prompt = prompt;
    d->on_ready = on_ready;
    d->on_draw = on_draw;
    d->scale = scale;
    d->alpha = 0;
    d->x = 0;
    d->y = 0;
}

void MenuDialog_Draw(MenuEvent *ev) {
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;
    s32 off;
    MenuDialog *dlg;
    UiElem *elem;

    list = MenuLayout_Get(LAYOUT_RES)->lists[10];
    groups = MenuLayout_GetGroups(LAYOUT_RES);
    if (ev->dialog == MENU_DIALOG_CLOSING) {
        menu_dialog.alpha -= 0xC;
        if (menu_dialog.alpha < 0) {
            ev->dialog = MENU_DIALOG_NONE;
            ev->modal = 0;
        }
    } else {
        menu_dialog.alpha += 0xC;
    }

    if ((s16)menu_dialog.alpha < 0) {
        menu_dialog.alpha = 0;
    }

    if ((s16)menu_dialog.alpha > 0x7F) {
        menu_dialog.alpha = 0x7F;
    }

    i = 0;
    if (i < list->count) {
        dlg = &menu_dialog;
        off = 0;
        do {
            elem = (UiElem *)((s8 *)list->elems + off);
            Ui_DrawList(elem, &groups[elem->group], (UiDrawProc *)MenuDialog_DrawSprite, (sptr)dlg);
            i++;
            off += 0x40;
        } while (i < list->count);
    }

    if (menu_dialog.on_draw != NULL) {
        menu_dialog.on_draw(ev);
    }
}

void MenuDialog_Update(MenuEvent *ev) {
    if (menu_dialog.on_ready && menu_dialog.alpha > 0x74) {
        menu_dialog.on_ready(ev);
    }
}

void MenuDialog_Open(MenuDialog *d) {
    if (d) {
        menu_dialog = *d;
    }
}

Mtx2 menu_dialog_sprite_identity = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };

static inline void Str_Append(char *dst, const char *src) {
    s32 len = strlen(src);

    memcpy(dst + strlen(dst), src, len + 1);
}

static void MenuDialog_DrawSprite(UiSpriteDraw *sprite, s32 id, u32 mode, MenuDialog *dlg) {
    char buf[1024];
    Mtx2 m;
    UiColor col;
    const char *text;

    col.w = 0x80808080;
    col.b[3] = col.b[3] * dlg->alpha / 127;
    if (mode < 500) {
        m = menu_dialog_sprite_identity;
        m.x = sprite->x;
        m.y = sprite->y;
        col = sprite->color;
        col.b[3] = col.b[3] * dlg->alpha / 127;
        Ui_DrawSprite(sprite->tex, sprite->rect.f, sprite->uv.v, &col, &m, mode);

        return;
    }

    if (dlg->alpha < 64) {
        return;
    }

    switch (mode) {
    case 500:
        sprintf(buf, "\201\233\201F"); /* ○： */
        text = Msg_GetText(dlg->msg);
        if (text != 0) {
            Str_Append(buf, text);
        }

        Text_Draw(sprite->left + dlg->x, sprite->top + dlg->y, text, TEXT_ALIGN_CENTER, col,
                dlg->scale);
        break;
    case 501:
        sprintf(buf, "\201\233\201F"); /* ○： */
        if (dlg->prompt == MENU_PROMPT_YES_NO) {
            Str_Append(buf, Msg_GetText(MSG_YES));
            Text_Draw(sprite->left, sprite->top, buf, TEXT_ALIGN_CENTER, col, 0.9166667f);
        } else if (dlg->prompt == MENU_PROMPT_OK_CANCEL || dlg->prompt == MENU_PROMPT_OK_RETRY) {
            Str_Append(buf, Msg_GetText(MSG_OK));
            Text_Draw(sprite->left, sprite->top, buf, TEXT_ALIGN_CENTER, col, 0.9166667f);
        }

        break;
    case 502:
        sprintf(buf, "\201~\201F"); /* ×： */
        if (dlg->prompt == MENU_PROMPT_YES_NO) {
            Str_Append(buf, Msg_GetText(MSG_NO));
            Text_Draw(sprite->left, sprite->top, buf, TEXT_ALIGN_CENTER, col, 0.9166667f);
        } else if (dlg->prompt == MENU_PROMPT_OK_CANCEL) {
            Str_Append(buf, Msg_GetText(MSG_CANCEL));
            Text_Draw(sprite->left, sprite->top, buf, TEXT_ALIGN_CENTER, col, 0.9166667f);
        }

        if (dlg->prompt == MENU_PROMPT_OK_RETRY) {
            Str_Append(buf, Msg_GetText(MSG_RETRY));
            Text_Draw(sprite->left, sprite->top, buf, TEXT_ALIGN_CENTER, col, 0.9166667f);
        }

        break;
    case 503:
        if (dlg->prompt == MENU_PROMPT_OK) {
            sprintf(buf, "\201\233\201F"); /* ○： */
            Str_Append(buf, Msg_GetText(MSG_OK));
            Text_Draw(sprite->left, sprite->top, buf, TEXT_ALIGN_CENTER, col, 0.9166667f);
        }

        break;
    }
}

s32 Menu_GetCursor(s32 i) {
    return menu_cursors[i];
}

void Menu_SetCursor(s32 i, s32 v) {
    menu_cursors[i] = v;
}

MenuDialog menu_dialog;
