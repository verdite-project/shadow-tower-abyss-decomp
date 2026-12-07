#include "game/ui.h"
#include "game/gfx.h"

static void Loading_DrawText(UiSpriteDraw *s, s32 id, s32 mode);

void Loading_DrawFrame(MenuEvent *ev) {
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;

    list = MenuLayout_Get(LAYOUT_RES)->lists[12];
    groups = MenuLayout_GetGroups(LAYOUT_RES);
    for (i = 0; i < list->count; i++) {
        Ui_DrawList(
                &list->elems[i], &groups[list->elems[i].group], (UiDrawProc *)Loading_DrawText, 0);
    }

    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
    Ui_FlushSprites();
}

static void Loading_DrawText(UiSpriteDraw *s, s32 id, s32 mode) {
    Mtx2 m = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
    UiColor col;

    m.x = s->x;
    m.y = s->y;
    s->color.w = 0xA0A0A0A0;
    s->color.b[3] = 0x80;
    if (mode == 100) {
        col.w = 0x80808080;
        Text_Draw(s->left, s->top,
                "\x82\x6D\x82\x6E\x82\x76 \x82\x6B\x82\x6E\x82\x60\x82\x63\x82\x68\x82\x6D\x82\x66",
                TEXT_ALIGN_CENTER, col, 1.0f);
    } else if (id != 0) {
        col.w = 0x80808080;
        col.b[3] = 0x30;
        Color_Pulse(ui_clock, col.b);
        Ui_DrawSprite(s->tex, s->rect.f, s->uv.v, &col, &m, mode);
    } else {
        Ui_DrawSprite(s->tex, s->rect.f, s->uv.v, &s->color, &m, mode);
    }
}

void Loading_Nop(MenuEvent *ev) {
    if (ev->event == MENU_EV_IDLE) {
        return;
    }
}
