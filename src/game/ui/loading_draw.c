#include "m2c.h"
#include "game/data.h"
#include "game/ui.h"

typedef struct {
    u32 n;
    UiElem *e;
} L;

typedef struct {
    L *l[13];
} G;

SpriteRect loading_draw_data_001F2A70[0x1] = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f };

void Loading_DrawText(s8 *a0, s32 a1, s32 a2);
G *MenuLayout_Get(s32 i);
void *MenuLayout_GetSub(s32);
void Ui_DrawList(UiElem *e, u8 *p, void (*f)(void), s32 d);
void Text_Draw(f32, f32, f32, s32, s32, u32);
void Color_Pulse(f32, UiColor *);

void Loading_DrawFrame(void) {
    u32 i;
    L *l;
    u8 *b;

    l = MenuLayout_Get(0)->l[12];
    b = MenuLayout_GetSub(0);
    for (i = 0; i < l->n; i++) {
        Ui_DrawList(&l->e[i], b + l->e[i].x0i * 8, Loading_DrawText, 0);
    }
    Menu_DrawBackground(0);
    Ui_BeginSprites();
}

const s8 D_001FCDF0[0x18] = { -0x7e, 0x6d, -0x7e, 0x6e, -0x7e, 0x76, 0x20, -0x7e, 0x6b, -0x7e, 0x6e,
    -0x7e, 0x60, -0x7e, 0x63, -0x7e, 0x68, -0x7e, 0x6d, -0x7e, 0x66 };

void Loading_DrawText(s8 *a0, s32 a1, s32 a2) {
    SpriteRect t;
    UiColor col;

    t = loading_draw_data_001F2A70[0];
    t.x10 = *(f32 *)(a0 + 0x30);
    t.x14 = *(f32 *)(a0 + 0x34);
    *(u32 *)(a0 + 0x2C) = 0xA0A0A0A0;
    *(u8 *)(a0 + 0x2F) = 0x80;
    if (a2 == 100) {
        col.x0 = 0x80808080;
        Text_Draw(*(f32 *)(a0 + 0x38), *(f32 *)(a0 + 0x3C), 1.0f, (s32)D_001FCDF0, 1, col.x0);
    } else if (a1 != 0) {
        col.x0 = 0x80808080;
        col.x0c[3] = 0x30;
        Color_Pulse(hud_draw_sbss_002020D4, &col);
        Ui_DrawSprite(*(s32 *)(a0 + 0x28), a0, a0 + 0x10, &col, &t, a2);
    } else {
        Ui_DrawSprite(*(s32 *)(a0 + 0x28), a0, a0 + 0x10, a0 + 0x2C, &t, a2);
    }
}
