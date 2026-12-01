#include "game/ee.h"

extern GsTextStyle *gs_text_style_00201E60;

s32 GsText_Measure(u16 *s, f32 *w, f32 *h, s32 single) {
    f32 x;
    f32 y;
    GsTextColor q;
    u16 c;
    GsGlyph *g;

    y = 0.0f;
    x = y;
    *w = x;
    *h = x;
    y = (gs_text_00201E5C->font->height + gs_text_style_00201E60->x64) *
        gs_text_style_00201E60->x34;
    q = GsText_GetColor();
    while ((c = *(s = GsText_ParseEscape(s, q.v))) != 0) {
        if (c == 10) {
            if (single) {
                return 1;
            }
            x = 0.0f;
            y += (gs_text_00201E5C->font->height + gs_text_style_00201E60->x64) *
                 gs_text_style_00201E60->x34;
        } else if (q.v[3] == 0) {
            g = GsText_FindGlyph(c);
            if (g) {
                x += (g->bearing + q.v[1]) * gs_text_style_00201E60->x30;
                x += g->advance * gs_text_style_00201E60->x30;
                if (*w < x) {
                    *w = x;
                }
                if (*h < y) {
                    *h = y;
                }
            }
        }
        s++;
    }
    return 1;
}
