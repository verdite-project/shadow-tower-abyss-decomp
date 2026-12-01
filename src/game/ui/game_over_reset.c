#include "m2c.h"
#include "game/data.h"
#include "game/ui.h"
/* a view of UiElem, not merged */
typedef struct {
    u32 n;
    Rec40g *e;
} List;

typedef struct {
    u8 pad[0x34];
    List *list;
} Ctx;

typedef struct {
    u8 p : 4;
    u8 v : 1;
} BF4;

typedef struct {
    s32 type;
    u8 pad[0x10];
    BF4 x14;
} Arg;

/* a view of UiColor, not merged */
/* a view of SpriteRect, not merged */
typedef struct {
    f32 v0[4];
    f32 v10[4];
    u8 pad20[8];
    s32 x28;
    Word1b x2C;
    f32 x30, x34, x38, x3C;
} A;

extern s32 game_over_reset_sbss_0020221C;

Rec18a pause_menu_open_data_001F31E0 = { 0x3f800000, 0x3f80000000000000, 0.0f, 0.0f };

void GameOverProc_DrawText(A *o, s32 mode, u32 kind, u32 c);
Ctx *MenuLayout_Get(s32);
void *MenuLayout_GetSub(s32);
void Ui_DrawList(UiElem *, s32, void (*)(), s32);
void Text_Draw(f32, const char *, f32, f32, u32, u32);
void *Msg_GetText(int);
void Color_Pulse(f32, UiColor *);

s32 game_over_reset_sbss_0020221C;
s32 game_over_reset_sbss_00202218;
s32 game_over_reset_sbss_00202214;
s32 game_over_reset_sbss_00202210;
s32 game_over_update_sbss_0020220C;

void GameOver_Reset(s32 *unused0) {
    game_over_reset_sbss_0020221C = 0;
    game_over_reset_sbss_00202210 = 0;
}

void GameOver_DrawFrame(Arg *arg0) {
    Rec4d col;
    u32 i;
    List *list;
    s32 base;

    list = MenuLayout_Get(0)->list;
    base = (s32)MenuLayout_GetSub((s32)(0));
    if (arg0->type != 0x1C && arg0->type != 0x1E && arg0->type != 0x1F) {
        switch (game_over_reset_sbss_00202210) {
        case 0:
            arg0->x14.v = 1;
            game_over_reset_sbss_00202214 += 2;
            if (game_over_reset_sbss_00202214 > 0x80) {
                game_over_reset_sbss_00202214 = 0x80;
                game_over_reset_sbss_00202210 += 1;
            }
            break;
        case 1:
            game_over_reset_sbss_00202218 += 4;
            if (game_over_reset_sbss_00202218 > 0x80) {
                game_over_reset_sbss_00202218 = 0x80;
                game_over_reset_sbss_00202210 += 1;
            }
            break;
        case 2:
            break;
        }
    } else {
        game_over_reset_sbss_00202218 -= 0x10;
        if (game_over_reset_sbss_00202218 < 0) {
            game_over_reset_sbss_00202218 = 0;
        }
    }
    col.w = 0x80505050;
    col.b[3] = game_over_reset_sbss_00202218;
    for (i = 0; i < list->n; i++) {
        Ui_DrawList(&list->e[i], base + list->e[i].idx * 8, GameOverProc_DrawText, col.w);
    }
    Menu_DrawBackground(0);
    Ui_BeginSprites();
}

void GameOverProc_DrawText(A *o, s32 mode, u32 kind, u32 c) {
    Word1b col;
    Rec18a s;

    s = pause_menu_open_data_001F31E0;
    s.x = o->x30;
    s.y = o->x34;
    o->x2C.w = c;
    if (mode == 1) {
        if (kind < 100) {
            col.w = 0x80303030;
            col.c.a = o->x2C.c.a;
            Ui_DrawSprite(o->x28, o->v0, o->v10, &col, &s, kind);
        } else if (kind == 100 && mode == 1) {
            col.w = 0x80808080;
            col.c.a = o->x2C.c.a;
            Text_Draw(o->x38, (char *)Msg_GetText(0x4B), o->x3C, 1.0f, 1, col.w);
        }
    } else if (mode == 2) {
        if (kind == 100) {
            col.w = 0x80808080;
            col.c.a = o->x2C.c.a;
            Text_Draw(o->x38, (char *)Msg_GetText(0x4C), o->x3C, 1.0f, 1, col.w);
        }
        if (kind == 0 && game_over_update_sbss_0020220C == 0) {
            col.w = 0x80303030;
            col.c.a = (s32)((*(f32 *)&game_over_reset_sbss_0020221C) * u2f(o->x2C.c.a));
            Color_Pulse(hud_draw_sbss_002020D4, &col);
            Ui_DrawSprite(o->x28, o->v0, o->v10, &col, &s, kind);
        }
    } else if (mode == 3) {
        if (kind == 100 && mode == 3) {
            col.w = 0x80808080;
            col.c.a = o->x2C.c.a;
            Text_Draw(o->x38, (char *)Msg_GetText(0x4D), o->x3C, 1.0f, 1, col.w);
        }
        if (kind == 0 && game_over_update_sbss_0020220C == 1) {
            col.w = 0x80303030;
            col.c.a = (s32)((*(f32 *)&game_over_reset_sbss_0020221C) * u2f(o->x2C.c.a));
            Color_Pulse(hud_draw_sbss_002020D4, &col);
            Ui_DrawSprite(o->x28, o->v0, o->v10, &col, &s, kind);
        }
    } else {
        if (kind < 100) {
            Ui_DrawSprite(o->x28, o->v0, o->v10, &o->x2C, &s, kind);
        } else if (kind == 100 && mode == 1) {
            col.w = 0x80808080;
            col.c.a = o->x2C.c.a;
            Text_Draw(o->x38, "\202f\202`\202l\202d\201@\202n\202u\202d\202q", o->x3C, 1.0f, 1,
                    col.w); /* ＧＡＭＥ　ＯＶＥＲ */
        }
    }
}

/* .rodata */
