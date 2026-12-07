#include "game/ui.h"
#include "game/gfx.h"

void TextParam_Init(TextParam *t, const void *text, u64 len) {
    *(u64 *)&t->x = 0;
    t->fade_time = 0;
    t->width_scale = 1.0f;
    t->scale = 1.0f;
    t->fade_rate = 0.1f;
    t->fade_delay = 1.6f;
    t->spacing = 0;
    t->wrap_width = 0;
    t->fixed_pitch = 0;
    t->text = text;
    t->len = len;
    t->wide = TEXT_NARROW;
    t->align = TEXT_ALIGN_LEFT;
    t->period_break = 0;
}

void Text_DrawGlyphs(s32 mode) {
    Vec rect;
    Vec uv;
    UiColor col;
    s32 i;
    s32 k;
    s32 copies;
    TextGlyph *glyph;
    Vec *trail;
    Vec *spread;

    Ui_FlushSprites();
    if (text_glyph_count <= 0) {
        return;
    }

    GsPkt_BeginAD();
    GsPkt_SetReg(0x42, 0x46);
    GsPkt_Flush();
    switch (mode) {
    case TEXT_GLYPHS_PLAIN:
    case TEXT_GLYPHS_TRAIL:
    case TEXT_GLYPHS_SPREAD:
        for (i = 0; i < text_glyph_count; i++) {
            glyph = &text_glyphs[i];
            rect.x = 1.0f + glyph->rect[0];
            rect.y = 1.0f + glyph->rect[1];
            rect.z = 1.0f + glyph->rect[2];
            rect.w = 1.0f + glyph->rect[3];
            uv.x = glyph->uv[0];
            uv.y = glyph->uv[1];
            uv.z = glyph->uv[2];
            uv.w = glyph->uv[3];
            col = glyph->color;
            if (mode == TEXT_GLYPHS_TRAIL) {
                col.b[3] = glyph->color.b[3] / (9 - (s32)((u32)col.b[3] >> 4));
            } else if (mode == TEXT_GLYPHS_SPREAD) {
                col.b[3] = glyph->color.b[3] / (9 - (s32)((u32)col.b[3] >> 4));
            } else {
                col.b[3] >>= 1;
            }

            Ui_DrawSpriteRotated(glyph->tex, &rect.x, &uv.x, &col, 0.0f, 0);
        }

        break;
    }

    Ui_FlushSprites();
    GsPkt_BeginAD();
    GsPkt_SetReg(0x42, 0x44);
    GsPkt_Flush();
    for (i = 0; i < text_glyph_count; i++) {
        glyph = &text_glyphs[i];
        copies = (glyph->color.b[3] > 0x80) ? 1 : 9 - (s32)((u32)glyph->color.b[3] >> 4);
        for (k = 0; k < copies; k++) {
            trail = &((Vec *)text_trail_offsets)[k];
            spread = &((Vec *)text_spread_offsets)[k];
            if (mode == TEXT_GLYPHS_TRAIL) {
                rect.x = glyph->rect[0] + trail->x;
                rect.y = glyph->rect[1] + trail->y;
                rect.z = glyph->rect[2] + trail->z;
                rect.w = glyph->rect[3] + trail->w;
            } else if (mode == TEXT_GLYPHS_SPREAD) {
                rect.x = glyph->rect[0] + spread->x;
                rect.y = glyph->rect[1] + spread->y;
                rect.z = glyph->rect[2] + spread->z;
                rect.w = glyph->rect[3] + spread->w;
            } else {
                rect.x = glyph->rect[0];
                rect.y = glyph->rect[1];
                rect.z = glyph->rect[2];
                rect.w = glyph->rect[3];
            }

            uv.x = glyph->uv[0];
            uv.y = glyph->uv[1];
            uv.z = glyph->uv[2];
            uv.w = glyph->uv[3];
            col = glyph->color;
            if (mode == TEXT_GLYPHS_TRAIL) {
                col.b[3] = glyph->color.b[3] / ((9 - (s32)((u32)col.b[3] >> 4)) * 2);
            } else if (mode == TEXT_GLYPHS_SPREAD) {
                col.b[3] = glyph->color.b[3] / ((9 - (s32)((u32)col.b[3] >> 4)) * 2);
            } else {
                col.b[3] >>= 1;
            }

            Ui_DrawSpriteRotated(glyph->tex, &rect.x, &uv.x, &col, 0.0f, 0);
            if (mode == TEXT_GLYPHS_PLAIN) {
                break;
            }
        }
    }

    Ui_FlushSprites();
    text_glyph_count = 0;
}

const Vec text_trail_offsets[9] = { 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 2.0f, 2.0f,
    2.0f, 2.0f, 3.2f, 3.2f, 3.2f, 3.2f, 4.6f, 4.6f, 4.6f, 4.6f, 6.2f, 6.2f, 6.2f, 6.2f, 8.0f, 8.0f,
    8.0f, 8.0f, 10.0f, 10.0f, 10.0f, 10.0f, 12.0f, 12.0f, 12.0f, 12.0f };

const Vec text_spread_offsets[9] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -3.0f, 0.0f, 3.0f, 0.0f, -6.0f,
    0.0f, 6.0f, 0.0f, -9.6f, 0.0f, 9.6f, 0.0f, -13.799999f, 0.0f, 13.799999f, 0.0f, -18.599998f,
    0.0f, 18.599998f, 0.0f, -24.0f, 0.0f, 24.0f, 0.0f, -30.0f, 0.0f, 30.0f, 0.0f, -36.0f, 0.0f,
    36.0f };
