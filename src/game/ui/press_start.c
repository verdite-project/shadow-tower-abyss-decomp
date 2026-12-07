#include "game/sound.h"
#include "game/ui.h"
#include "game/gfx.h"
#include "game/input_port.h"

Mtx2 press_start_xform = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };

static void PressStartProc_DrawPrompt(UiSpriteDraw *draw, s32 id, s32 mode);
static void PressStart_HandleEvent(MenuEvent *ev);

s16 press_start_prompt_alpha[2];
s16 press_start_logo_alpha[2];
s32 press_start_unused;
u8 press_start_next_menu;
f32 press_start_glow_alpha;
s32 press_start_waiting;
s16 press_start_glow;
f32 press_start_exit_time;
f32 press_start_time;

void PressStart_Draw(MenuEvent *ev) {
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;

    list = MenuLayout_Get(LAYOUT_TITLE)->lists[0];
    groups = MenuLayout_GetGroups(LAYOUT_TITLE);
    if (press_start_time > 45.0f && press_start_time < 75.0f) {
        press_start_logo_alpha[0] = 127.0f * (press_start_time - 45.0f) / 30.0f;
    }

    if (press_start_time > 30.0f && press_start_time < 60.0f) {
        press_start_logo_alpha[1] = 127.0f * (press_start_time - 30.0f) / 30.0f;
    }

    if (press_start_time > 75.0f && press_start_time < 105.0f) {
        press_start_prompt_alpha[0] = 127.0f * (press_start_time - 75.0f) / 30.0f;
    }

    if (press_start_time > 90.0f && press_start_time < 120.0f) {
        press_start_prompt_alpha[1] = 127.0f * (press_start_time - 90.0f) / 30.0f;
    }

    if (press_start_time < 30.0f) {
        press_start_glow = 127.0f * press_start_time / 30.0f;
    } else if (press_start_time <= 60.0f) {
        press_start_glow += press_start_glow_step;
        if (press_start_glow <= 0) {
            press_start_glow = 0;
            press_start_glow_step = 1;
        }

        if (press_start_glow >= 0x7F) {
            press_start_glow = 0x7F;
            press_start_glow_step = -1;
        }
    } else if (press_start_time < 1800.0f) {
        press_start_glow += press_start_glow_step;
        if (press_start_glow <= 0) {
            press_start_glow = 0;
            press_start_glow_step = 1;
        }

        if (press_start_glow >= 0x7F) {
            press_start_glow = 0x7F;
            press_start_glow_step = -1;
        }
    } else {
        press_start_glow += press_start_glow_step;
        if (press_start_glow <= 0) {
            press_start_glow = 0;
        }

        if (press_start_glow >= 0x7F) {
            press_start_glow = 0x7F;
        }
    }

    for (i = 0; i < list->count; i++) {
        Ui_DrawList(&list->elems[i], &groups[list->elems[i].group],
                (UiDrawProc *)PressStartProc_DrawPrompt, 0);
    }
}

void PressStart_Update(MenuEvent *ev) {
    s16 alpha;

    PressStart_HandleEvent(ev);
    if (ev->event != MENU_EV_IDLE) {
        return;
    }

    if (press_start_next_menu != MENU_PRESS_START) {
        press_start_prompt_alpha[1] =
                (127.0f * (15.0f - (press_start_time - press_start_exit_time))) / 15.0f;
        if (!(press_start_time < 15.0f + press_start_exit_time)) {
            ev->menu = press_start_next_menu;
            ev->buttons = 0;
            ev->event = MENU_EV_LEAVE;
        }
    } else {
        if (!(press_start_time <= 100.0f) && (ev->buttons & (PAD_CIRCLE | PAD_CROSS | PAD_START))) {
            Snd_PlaySe(SE_MENU_SWITCH, ev->se_volume);
            press_start_next_menu = MENU_TITLE;
            press_start_exit_time = press_start_time;
            ev->menu = MENU_TITLE;
            ev->flags.f.early_start = 0;
            press_start_waiting = 0;
            ev->buttons = 0;
            ev->event = MENU_EV_SWITCH;

            return;
        }

        if (ev->buttons & (PAD_CIRCLE | PAD_CROSS | PAD_START)) {
            Snd_PlaySe(SE_MENU_SWITCH, ev->se_volume);
            press_start_next_menu = MENU_TITLE;
            press_start_exit_time = press_start_time;
            ev->menu = MENU_TITLE;
            ev->flags.f.early_start = 1;
            press_start_waiting = 0;
            ev->buttons = 0;
            ev->event = MENU_EV_SWITCH;

            return;
        }

        if (!(press_start_time < 1800.0f)) {
            Strm_SetFadeStep(-0x444);
            press_start_glow_step = -2;
            if (!(press_start_time < 1830.0f)) {
                ev->menu = MENU_OPENING;
                ev->buttons = 0;
                ev->event = MENU_EV_LEFT;
                Strm_Stop();
            } else {
                alpha = (127.0f * (1830.0f - press_start_time)) / 30.0f;
                press_start_prompt_alpha[1] = alpha;
                press_start_prompt_alpha[0] = alpha;
                press_start_logo_alpha[1] = alpha;
                press_start_logo_alpha[0] = alpha;
            }
        }
    }

    press_start_time += 1.0f;
}

void PressStart_DrawBg(MenuEvent *ev) {
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;
    UiElem *elem;

    list = MenuLayout_Get(LAYOUT_TITLE)->lists[1];
    groups = MenuLayout_GetGroups(LAYOUT_TITLE);
    press_start_sprite_alpha += 4.0f;
    if (!(press_start_sprite_alpha <= 128.0f)) {
        press_start_sprite_alpha = 128.0f;
    }

    press_start_bg_alpha += 4.0f;
    if (!(press_start_bg_alpha <= 128.0f)) {
        press_start_bg_alpha = 128.0f;
    }

    for (i = 0; i < list->count; i++) {
        elem = &list->elems[i];
        Ui_DrawList(elem, &groups[elem->group], (UiDrawProc *)PressStartProc_DrawBg, 0);
    }

    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
}

static inline f32 PressStart_ScaleAlphaInline(u32 alpha, f32 fade) {
    return alpha * fade / 128.0f;
}

void PressStartProc_DrawBg(UiSpriteDraw *draw, s32 id, u32 mode) {
    f32 fade;
    Mtx2 xform = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
    UiColor col;

    fade = press_start_bg_alpha;
    xform.x = draw->x;
    xform.y = draw->y;
    col.w = 0x80808080;
    fade = fade < 0.0f ? 0.0f : fade;
    if (mode < 100) {
        col.w = draw->color.w;
        col.c.a = PressStart_ScaleAlphaInline(col.c.a, fade);
        Ui_DrawSprite(draw->tex, draw->rect.f, draw->uv.v, &col, &xform, mode);

        return;
    }

    switch (mode) {
    case 0x65:
        col.c.a = PressStart_ScaleAlphaInline(col.c.a, fade);
        Text_DrawSpaced(
                draw->left, draw->top, -1, Msg_GetText(MSG_COPYRIGHT), TEXT_ALIGN_LEFT, col, 0.75f);

        return;
    case 0x64:
        fade = press_start_sprite_alpha;
        col.w = draw->color.w;
        fade = fade < 0.0f ? 0.0f : fade;
        col.c.a = PressStart_ScaleAlphaInline(col.c.a, fade);
        Ui_DrawSprite(draw->tex, draw->rect.f, draw->uv.v, &col, &xform, mode);

        return;
    case 0x66:
        Ui_FlushSprites();
        GsPkt_BeginAD();
        GsPkt_SetReg(0x42, 0x48);
        GsPkt_Flush();
        col.w = draw->color.w;
        col.c.a = col.c.a * press_start_glow / 127;
        if (press_start_time < 30.0f) {
            col.c.r = col.c.g = col.c.b = 0x80;
        } else if (press_start_time <= 60.0f) {
            col.c.r = col.c.g = col.c.b = 0x80;
        }

        if (press_start_waiting == 0) {
            press_start_glow_alpha =
                    press_start_glow_alpha - (press_start_glow_alpha - 32.0f) / 15.0f;
            col.c.a = press_start_glow_alpha;
        } else {
            press_start_glow_alpha = u2f(col.c.a);
        }

        col.c.r = 0x96;
        col.c.g = 0xAA;
        col.c.b = 0x96;
        Ui_DrawSprite(draw->tex, draw->rect.f, draw->uv.v, &col, &xform, mode);
        Ui_FlushSprites();
        GsPkt_BeginAD();
        GsPkt_SetReg(0x42, 0x44);
        GsPkt_Flush();

        return;
    default:
        col.w = draw->color.w;
        col.c.a = PressStart_ScaleAlphaInline(col.c.a, fade);
        Ui_DrawSprite(draw->tex, draw->rect.f, draw->uv.v, &col, &xform, mode);

        return;
    }
}

static void PressStartProc_DrawPrompt(UiSpriteDraw *draw, s32 id, s32 mode) {
    Mtx2 xform;
    Vec rect;
    UiColor col;

    xform = press_start_xform;
    xform.x = draw->x;
    xform.y = draw->y;
    col.w = 0x80808080;
    switch (mode) {
    case 0xC8:
        col.w = draw->color.w;
        col.b[3] = col.b[3] * press_start_prompt_alpha[1] / 127;
        rect.x = draw->rect.f[0];
        rect.z = draw->rect.f[2];
        rect.y = draw->rect.f[1];
        rect.w = draw->rect.f[3];
        Color_Pulse(ui_clock, col.b);
        Ui_DrawSprite(draw->tex, &rect.x, draw->uv.v, &col, &xform, mode);
        break;
    case 0xC9:
        col.b[3] = press_start_prompt_alpha[1];
        Text_Draw(draw->left, draw->top, str_push_start, TEXT_ALIGN_LEFT, col, 1.0f);
        break;
    }
}

s16 press_start_glow_step = 2;
f32 press_start_bg_alpha = -128.0f;
f32 press_start_sprite_alpha = -128.0f;
char *str_push_start = "PUSH START";

static void PressStart_HandleEvent(MenuEvent *ev) {
    switch (ev->event) {
    case MENU_EV_ENTER:
        press_start_waiting = 1;
        press_start_bg_alpha = -128.0f;
        press_start_sprite_alpha = -128.0f;
        press_start_next_menu = MENU_PRESS_START;
        press_start_time = 0;
        press_start_glow = 0;
        press_start_prompt_alpha[1] = 0;
        press_start_prompt_alpha[0] = 0;
        press_start_logo_alpha[1] = 0;
        press_start_logo_alpha[0] = 0;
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
