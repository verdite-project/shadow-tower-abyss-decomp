#include "game/sound.h"
#include "game/ui.h"
#include "game/gfx.h"
#include "game/input_port.h"

static void GameOverProc_DrawText(UiSpriteDraw *s, s32 id, u32 mode, u32 color);

f32 game_over_cursor_alpha;
s32 game_over_text_alpha;
s32 game_over_dim_time;
s32 game_over_state;
s32 game_over_cursor;

void GameOver_Reset(MenuEvent *ev) {
    game_over_cursor_alpha = 0.0f;
    game_over_state = 0;
}

void GameOver_DrawFrame(MenuEvent *ev) {
    Rec4d col;
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;

    list = MenuLayout_Get(LAYOUT_RES)->lists[13];
    groups = MenuLayout_GetGroups(LAYOUT_RES);
    if (ev->event != MENU_EV_LEAVING && ev->event != MENU_EV_LEFT && ev->event != MENU_EV_SWITCH) {
        switch (game_over_state) {
        case 0:
            ev->flags.f.dim = 1;
            game_over_dim_time += 2;
            if (game_over_dim_time > 0x80) {
                game_over_dim_time = 0x80;
                game_over_state += 1;
            }

            break;
        case 1:
            game_over_text_alpha += 4;
            if (game_over_text_alpha > 0x80) {
                game_over_text_alpha = 0x80;
                game_over_state += 1;
            }

            break;
        case 2:
            break;
        }
    } else {
        game_over_text_alpha -= 0x10;
        if (game_over_text_alpha < 0) {
            game_over_text_alpha = 0;
        }
    }

    col.w = 0x80505050;
    col.b[3] = game_over_text_alpha;
    for (i = 0; i < list->count; i++) {
        Ui_DrawList(&list->elems[i], &groups[list->elems[i].group],
                (UiDrawProc *)GameOverProc_DrawText, col.w);
    }

    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
    Ui_FlushSprites();
}

static void GameOverProc_DrawText(UiSpriteDraw *s, s32 id, u32 mode, u32 color) {
    UiColor col;
    Mtx2 m = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };

    m.x = s->x;
    m.y = s->y;
    s->color.w = color;
    if (id == 1) {
        if (mode < 100) {
            col.w = 0x80303030;
            col.c.a = s->color.c.a;
            Ui_DrawSprite(s->tex, s->rect.f, s->uv.v, &col, &m, mode);
        } else if (mode == 100 && id == 1) {
            col.w = 0x80808080;
            col.c.a = s->color.c.a;
            Text_Draw(s->left, s->top, Msg_GetText(MSG_GAME_OVER), TEXT_ALIGN_CENTER, col, 1.0f);
        }
    } else if (id == 2) {
        if (mode == 100) {
            col.w = 0x80808080;
            col.c.a = s->color.c.a;
            Text_Draw(s->left, s->top, Msg_GetText(MSG_RETURN_TO_TITLE), TEXT_ALIGN_CENTER, col,
                    1.0f);
        }

        if (mode == 0 && game_over_cursor == 0) {
            col.w = 0x80303030;
            col.c.a = (s32)(game_over_cursor_alpha * u2f(s->color.c.a));
            Color_Pulse(ui_clock, col.b);
            Ui_DrawSprite(s->tex, s->rect.f, s->uv.v, &col, &m, mode);
        }
    } else if (id == 3) {
        if (mode == 100 && id == 3) {
            col.w = 0x80808080;
            col.c.a = s->color.c.a;
            Text_Draw(s->left, s->top, Msg_GetText(MSG_LOAD_GAME), TEXT_ALIGN_CENTER, col, 1.0f);
        }

        if (mode == 0 && game_over_cursor == 1) {
            col.w = 0x80303030;
            col.c.a = (s32)(game_over_cursor_alpha * u2f(s->color.c.a));
            Color_Pulse(ui_clock, col.b);
            Ui_DrawSprite(s->tex, s->rect.f, s->uv.v, &col, &m, mode);
        }
    } else {
        if (mode < 100) {
            Ui_DrawSprite(s->tex, s->rect.f, s->uv.v, &s->color, &m, mode);
        } else if (mode == 100 && id == 1) {
            col.w = 0x80808080;
            col.c.a = s->color.c.a;
            Text_Draw(s->left, s->top, "\202f\202`\202l\202d\201@\202n\202u\202d\202q",
                    TEXT_ALIGN_CENTER, col, 1.0f); /* ＧＡＭＥ　ＯＶＥＲ */
        }
    }
}

const char game_over_adx_path[19] = "\\TARGET\\STA_GO.ADX\000";

void GameOver_Update(MenuEvent *ev) {
    s32 buttons;

    switch (ev->event) {
    case MENU_EV_ENTER:
        game_over_cursor = 0;
        game_over_dim_time = 0;
        game_over_text_alpha = 0;
        Snd_StopAll();
        Strm_PlayFile(game_over_adx_path, 0, 0);
    }

    if (game_over_state == 2 && ev->event == MENU_EV_IDLE) {
        if (!ev->flags.f.exit_to_title) {
            buttons = ev->buttons;
            if (buttons & PAD_UP) {
                game_over_cursor_alpha = 0.0f;
                game_over_cursor = !game_over_cursor;
                Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
            } else if (buttons & PAD_DOWN) {
                game_over_cursor_alpha = 0.0f;
                game_over_cursor = !game_over_cursor;
                Snd_PlaySe(SE_MENU_CURSOR, ev->se_volume);
            } else if (buttons & PAD_CIRCLE) {
                if (game_over_cursor == 0) {
                    ev->flags.f.exit_to_title = 1;
                    game_over_state = 0;
                } else {
                    ev->menu = MENU_LOAD_CARD;
                    MenuStack_Push(MENU_GAME_OVER);
                    Option_SetFirstSetup(0);
                    ev->buttons = 0;
                    ev->event = MENU_EV_LEAVE;
                    game_over_state = 1;
                }

                Strm_SetFadeStep(-0x222);
                Snd_PlaySe(SE_MENU_SELECT, ev->se_volume);
            }
        }

        game_over_cursor_alpha = Approachf(game_over_cursor_alpha, 1.0f, 3.5f);
    }
}
