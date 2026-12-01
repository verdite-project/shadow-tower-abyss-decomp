#include "sdk/string.h"
#include "game/ui.h"

typedef struct {
    f32 x0;
    f32 x4;
    Rec1h x8;
    u8 pad9[3];
    s16 xC;
    u8 padE[6];
    f32 x14;
    u8 pad18[8];
    f32 x20;
    f32 x24;
    s8 *x28;
} T;

typedef struct {
    f32 x;
    f32 y;
    u8 b : 3;
    u8 r : 5;
    u8 p9[0xB];
    f32 x64;
    u8 p68[8];
    f32 z;
    f32 x74;
} S;

void TextParam_Init(void *, void *, u64);
s32 Text_Render(T *, Word1b);

void Text_DrawScaledH(f32 x, f32 y, s32 h, char *str, u32 mode, UiColor color, f32 scale) {
    T t;

    if (str == 0) {
        return;
    }
    TextParam_Init(&t, str, strlen(str));
    t.x0 = x;
    t.x4 = y;
    t.xC = h;
    t.x8.a = mode;
    t.x24 = 1.0f;
    t.x20 = scale;
    t.x14 = 4096.0f;
    Text_Render((T *)(&t), *(Word1b *)&color);
}

void Text_Draw(f32 x, f32 y, char *str, s32 mode, UiColor color, f32 scale) {
    S s;

    if (str != NULL) {
        TextParam_Init(&s, str, strlen(str));
        s.x74 = 1.0f;
        s.b = mode;
        s.x = x;
        s.y = y;
        s.x64 = 4096.0f;
        s.z = scale;
        Text_Render((T *)(&s), *(Word1b *)&color);
    }
}

void Text_DrawCentered(f32 x, f32 y, char *str, u32 mode, s32 h, UiColor color, f32 scale) {
    T t;

    if (str == 0) {
        return;
    }
    TextParam_Init(&t, str, strlen(str));
    t.x0 = x;
    t.x4 = y;
    t.x8.a = mode;
    t.x24 = 1.0f;
    t.x20 = scale;
    t.x14 = 4096.0f;
    t.x8.d = 1;
    t.xC = h;
    Text_Render((T *)(&t), *(Word1b *)&color);
}
