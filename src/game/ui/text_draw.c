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

void Text_DrawScaledH(s16 h, s8 *str, u32 a, Word1b col, f32 x, f32 y, f32 sc) {
    T t;

    if (str == 0) {
        return;
    }
    TextParam_Init(&t, str, strlen(str));
    t.x0 = x;
    t.x4 = y;
    t.xC = h;
    t.x8.a = a;
    t.x24 = 1.0f;
    t.x20 = sc;
    t.x14 = 4096.0f;
    Text_Render((T *)(&t), col);
}

void Text_Draw(char *str, s32 k, C_Text_Draw c, f32 x, f32 y, f32 z) {
    S s;

    if (str != NULL) {
        TextParam_Init(&s, str, strlen(str));
        s.x74 = 1.0f;
        s.b = k;
        s.x = x;
        s.y = y;
        s.x64 = 4096.0f;
        s.z = z;
        Text_Render((T *)(&s), *(Word1b *)&c);
    }
}

void Text_DrawCentered(s8 *str, u32 a, s16 h, Word1b col, f32 x, f32 y, f32 sc) {
    T t;

    if (str == 0) {
        return;
    }
    TextParam_Init(&t, str, strlen(str));
    t.x0 = x;
    t.x4 = y;
    t.x8.a = a;
    t.x24 = 1.0f;
    t.x20 = sc;
    t.x14 = 4096.0f;
    t.x8.d = 1;
    t.xC = h;
    Text_Render((T *)(&t), *(Word1b *)&col);
}
