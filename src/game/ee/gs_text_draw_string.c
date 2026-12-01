#include "game/ee.h"

#define AUTO_FLUSH (1ULL << 48)

s32 GsText_DrawString(f32 *pos, u16 *text) {
    GsTextAttr attr;
    f32 width, height, line_height;
    u16 code;
    GsGlyph *glyph;
    s32 result = 0;

    if (!(gs_text_00201E5C->u.flags & AUTO_FLUSH) &&
            gs_text_00201E5C->u.h.count >= gs_text_00201E5C->capacity) {
        return 0;
    }
    if (GsText_Begin() == -1) {
        return 0;
    }
    GsText_SetPos(pos);
    if (gs_text_style_00201E60->align & 4) {
        GsText_Measure(text, &width, &height, 0);
        gs_text_style_00201E60->pos.y = (s32)(pos[1] - height * 0.5f);
    }
    if (gs_text_style_00201E60->align & 3) {
        GsText_Measure(text, &width, &height, 1);
        if (gs_text_style_00201E60->align & 1) {
            gs_text_style_00201E60->pos.x = (s32)(pos[0] - width);
        } else if (gs_text_style_00201E60->align & 2) {
            gs_text_style_00201E60->pos.x = (s32)(pos[0] - width * 0.5f);
        }
    }
    attr = GsText_GetAttr();
    line_height = (gs_text_00201E5C->font->height + gs_text_style_00201E60->line_spacing) *
                  gs_text_style_00201E60->scale_y;
    while ((code = *(text = GsText_ParseEscape(text, &attr))) != 0) {
        GsText_SetAttr(&attr);
        if (code == '\n') {
            gs_text_style_00201E60->pos.x = gs_text_style_00201E60->line_x;
            gs_text_style_00201E60->pos.y += line_height;
            if (gs_text_style_00201E60->align & 3) {
                GsText_Measure(text + 1, &width, &height, 1);
                if (gs_text_style_00201E60->align & 1) {
                    gs_text_style_00201E60->pos.x = (s32)(pos[0] - width);
                } else if (gs_text_style_00201E60->align & 2) {
                    gs_text_style_00201E60->pos.x = (s32)(pos[0] - width * 0.5f);
                }
            }
        } else {
            glyph = GsText_FindGlyph(code);
            if (glyph) {
                result = GsText_EmitGlyph(glyph);
                if (result == 1) {
                    if (gs_text_00201E5C->u.flags & AUTO_FLUSH) {
                        /* Keeping the successful result here reproduces the branch delay slots. */
                        result = 1;
                    } else if (gs_text_00201E5C->u.h.count >= gs_text_00201E5C->capacity) {
                        break;
                    }
                }
            }
        }
        text++;
    }
    GsText_End();
    return result;
}
