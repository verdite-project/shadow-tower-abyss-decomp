#include "game/ee.h"

typedef struct {
    u8 pad[0x28];
    Reca *x28;
} A;

typedef struct {
    u8 pad[0x10];
    s16 x10;
    s16 p12;
    s16 x14;
} Gl;

extern A *gs_text_00201E5C;
extern GsTextStyle *gs_text_style_00201E60;

s32 GsText_Measure(u16 *s, f32 *w, f32 *h, s32 single) {
    f32 x;
    f32 y;
    GsTextColor q;
    u16 c;
    Gl *g;

    y = 0.0f;
    x = y;
    *w = x;
    *h = x;
    y = (gs_text_00201E5C->x28->x8 + gs_text_style_00201E60->x64) * gs_text_style_00201E60->x34;
    q = GsText_GetColor();
    while ((c = *(s = GsText_ParseEscape(s, q.v))) != 0) {
        if (c == 10) {
            if (single) {
                return 1;
            }
            x = 0.0f;
            y += (gs_text_00201E5C->x28->x8 + gs_text_style_00201E60->x64) *
                 gs_text_style_00201E60->x34;
        } else if (q.v[3] == 0) {
            g = GsText_FindGlyph(c);
            if (g) {
                x += (g->x10 + q.v[1]) * gs_text_style_00201E60->x30;
                x += g->x14 * gs_text_style_00201E60->x30;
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
