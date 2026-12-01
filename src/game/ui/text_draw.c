#include "sdk/string.h"
#include "game/ui.h"

void Text_DrawScaledH(f32 x, f32 y, s32 h, char *str, u32 mode, UiColor color, f32 scale) {
    TextParam t;

    if (str == 0) {
        return;
    }
    TextParam_Init(&t, str, strlen(str));
    t.x = x;
    t.y = y;
    t.spacing = h;
    t.align = mode;
    t.width_scale = 1.0f;
    t.scale = scale;
    t.fade_time = 4096.0f;
    Text_Render(&t, color);
}

void Text_Draw(f32 x, f32 y, char *str, s32 mode, UiColor color, f32 scale) {
    TextParam t;

    if (str != NULL) {
        TextParam_Init(&t, str, strlen(str));
        t.width_scale = 1.0f;
        t.align = mode;
        t.x = x;
        t.y = y;
        t.fade_time = 4096.0f;
        t.scale = scale;
        Text_Render(&t, color);
    }
}

void Text_DrawCentered(f32 x, f32 y, char *str, u32 mode, s32 h, UiColor color, f32 scale) {
    TextParam t;

    if (str == 0) {
        return;
    }
    TextParam_Init(&t, str, strlen(str));
    t.x = x;
    t.y = y;
    t.align = mode;
    t.width_scale = 1.0f;
    t.scale = scale;
    t.fade_time = 4096.0f;
    t.fixed_pitch = 1;
    t.spacing = h;
    Text_Render(&t, color);
}
