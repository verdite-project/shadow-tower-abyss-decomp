#include "game/player.h"
#include "sdk/string.h"
#include "game/input_port.h"

static s32 Msg_Show(const char *text, s32 time);

s32 Msg_ShowWrap(const char *text, s32 time) {
    return Msg_Show(text, time);
}

void Msg_Draw(void) {
    UiColor timed_col;
    UiColor wait_col;
    UiColor hold_col;

    switch (msg_box.state) {
    case 3:
        if (msg_box.time > 0.0f) {
            timed_col.w = 0x80808080;
            if (msg_box.time < 8.0f) {
                timed_col.c.a = (s32)(16.0f * msg_box.time);
            }

            Text_Render(&msg_text, timed_col);
            msg_text.fade_time += 1.0f;
        }

        if (msg_box.time < 0.0f) {
            msg_box.state = 0;
        }

        msg_box.time -= 1.0f;
        break;
    case 2:
        wait_col.w = 0x80808080;
        msg_box.flags.f.b0 = Text_Render(&msg_text, wait_col);
        msg_box.time -= 1.0f;
        msg_text.fade_time += 1.0f;
        break;
    case 5:
        hold_col.w = 0x80808080;
        msg_box.flags.f.b0 = Text_Render(&msg_text, hold_col);
        msg_box.time -= 1.0f;
        msg_text.fade_time += 1.0f;
        break;
    }

    Text_DrawGlyphs(TEXT_GLYPHS_TRAIL);
}

void Msg_SetPool(MemPool *pool) {
    msg_pool = pool;
}

static s32 Msg_Show(const char *text, s32 time) {
    switch (msg_box.state) {
    case 0:
        strcpy(msg_box.text, text);
        TextParam_Init(&msg_text, msg_box.text, strlen(msg_box.text));
        msg_text.width_scale = 1.0f;
        msg_text.x = 320.0f;
        msg_text.y = 320.0f;
        msg_text.scale = 1.3f;
        msg_text.spacing = 2;
        msg_text.align = TEXT_ALIGN_CENTER;
        if (time > 0) {
            msg_box.state = 3;
            msg_box.time = (f32)time;
        } else if (time == -1) {
            msg_box.state = 5;
            msg_box.time = 60.0f;
        } else {
            msg_box.state = 2;
            msg_box.time = 60.0f;
        }

        return 0;
    case 3:
        if (msg_box.time < 0.0f) {
            msg_box.state = 0;

            return 3;
        }

        break;
    case 5:
        if ((input_ports[0].pressed & PAD_CIRCLE) && (msg_box.flags.f.b0)) {
            return 3;
        }

        break;
    case 2:
        if ((input_ports[0].pressed & PAD_CIRCLE) && (msg_box.flags.f.b0)) {
            msg_box.state = 3;
            msg_box.time = 8.0f;
        }

        break;
    case 4:
        msg_box.state = 0;

        return 0;
    }

    return 1;
}

s32 Msg_Close(void) {
    msg_box.state = 0;
    msg_box.time = 0;

    return 0;
}

void Msg_ShowById(s32 msg_id) {
    Msg_Show(Msg_GetText(msg_id), 0x3C);
}

f32 MenuDialog_GetAlpha(void) {
    if (menu_dialog.alpha < 0x40) {
        return 0.0f;
    }

    return (f32)menu_dialog.alpha;
}

TextParam msg_text;
MsgBox msg_box;
MemPool *msg_pool;
