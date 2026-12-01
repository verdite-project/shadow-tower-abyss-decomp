#include "game/ee.h"
#include "game/data.h"
#include "sdk/string.h"

/* a view of Vec2, not merged */
typedef struct {
    f32 x, y;
} GlyphPoint __attribute__((aligned(8)));

s32 GsText_EmitGlyph(GsGlyph *glyph) {
    Vec savedPosition;
    Vec uv0;
    Vec uv1;
    Vec topLeft;
    Vec bottomRight;
    GsTextPacket packet;
    f32 offset;
    s32 bearing;

    memset(&topLeft, 0, sizeof(Vec));
    topLeft.w = 1.0f;
    memset(&bottomRight, 0, sizeof(Vec));
    bottomRight.w = 1.0f;
    offset = 0.0f;
    if (gs_text_00201E5C->font->format == 0x200 && glyph->tag != gs_text_00201E5C->tag) {
        gs_text_00201E5C->tag = glyph->tag;
    }
    if (gs_text_style_00201E60->attr.bold != 0) {
        Vu0_CopyQword(&savedPosition, &gs_text_style_00201E60->pos);
        gs_text_style_00201E60->attr.bold = 0;
        GsText_EmitGlyph(glyph);
        gs_text_style_00201E60->attr.bold = 1;
        Vu0_CopyQword(&gs_text_style_00201E60->pos, &savedPosition);
        if (gs_text_style_00201E60->attr.ruby != 0) {
            gs_text_style_00201E60->ruby_pos.x +=
                    gs_text_style_00201E60->scale_x * gs_text_style_00201E60->ruby_scale_x;
        } else {
            gs_text_style_00201E60->pos.x += gs_text_style_00201E60->scale_x;
        }
    }
    uv0.x = glyph->u0;
    uv0.y = glyph->v0;
    uv1.x = glyph->u1;
    uv1.y = glyph->v1;
    /* GsText_Init starts with the unscaled path. The hint lets ee-gcc put
     * its coordinate-bias load in the branch-likely delay slot. */
    if (__builtin_expect(gs_text_style_00201E60->attr.ruby, 0)) {
        bearing = glyph->bearing < 0 ? 0 : glyph->bearing;
        gs_text_style_00201E60->ruby_pos.x += (f32)bearing * gs_text_style_00201E60->scale_x *
                                              gs_text_style_00201E60->ruby_scale_x;
        topLeft.x = gs_text_style_00201E60->ruby_pos.x - gs_text_emit_glyph_sdata_00201B84;
        bottomRight.x = (gs_text_style_00201E60->ruby_pos.x - gs_text_emit_glyph_sdata_00201B84) +
                        (f32)glyph->width * gs_text_style_00201E60->scale_x *
                                gs_text_style_00201E60->ruby_scale_x;
        topLeft.y = gs_text_style_00201E60->ruby_pos.y - gs_text_emit_glyph_sdata_00201B84;
        bottomRight.y = (gs_text_style_00201E60->ruby_pos.y - gs_text_emit_glyph_sdata_00201B84) +
                        (f32)gs_text_00201E5C->font->height * gs_text_style_00201E60->scale_y *
                                gs_text_style_00201E60->ruby_scale_y;
        gs_text_style_00201E60->ruby_pos.x += (f32)glyph->advance *
                                              gs_text_style_00201E60->scale_x *
                                              gs_text_style_00201E60->ruby_scale_x;
    } else {
        gs_text_style_00201E60->ruby_pos.x = gs_text_style_00201E60->pos.x;
        gs_text_style_00201E60->ruby_pos.y =
                gs_text_style_00201E60->pos.y - (f32)gs_text_00201E5C->font->height *
                                                        gs_text_style_00201E60->scale_y *
                                                        gs_text_style_00201E60->ruby_scale_y;
        bearing = glyph->bearing < 0 ? 0 : glyph->bearing;
        gs_text_style_00201E60->pos.x += (f32)bearing * gs_text_style_00201E60->scale_x;
        topLeft.x = gs_text_style_00201E60->pos.x - gs_text_emit_glyph_sdata_00201B84;
        bottomRight.x = (gs_text_style_00201E60->pos.x - gs_text_emit_glyph_sdata_00201B84) +
                        (f32)glyph->width * gs_text_style_00201E60->scale_x;
        topLeft.y = gs_text_style_00201E60->pos.y - gs_text_emit_glyph_sdata_00201B84;
        bottomRight.y = (gs_text_style_00201E60->pos.y - gs_text_emit_glyph_sdata_00201B84) +
                        (f32)gs_text_00201E5C->font->height * gs_text_style_00201E60->scale_y;
        gs_text_style_00201E60->pos.x += (f32)glyph->advance * gs_text_style_00201E60->scale_x;
    }
    {
        GsTextStyle *style = gs_text_style_00201E60;
        GlyphPoint corners[2] = { { topLeft.x + offset, topLeft.y },
            { bottomRight.x + offset, bottomRight.y } };

        if (style->clip_right < corners[0].x || corners[1].x < style->clip_left ||
                style->clip_bottom < corners[0].y || corners[1].y < style->clip_top) {
            packet.clip = 1;
        } else {
            packet.clip = 0;
        }
    }
    if (packet.clip == 1) {
        return 0;
    }
    offset = (f32)gs_text_style_00201E60->attr.italic * gs_text_style_00201E60->italic_slant *
             gs_text_style_00201E60->scale_x;
    GsText_SetVertex(&packet, 0, topLeft.x + offset, topLeft.y, uv0.x, uv0.y);
    GsText_SetVertex(&packet, 1, bottomRight.x + offset, topLeft.y, uv1.x, uv0.y);
    GsText_SetVertex(&packet, 2, topLeft.x, bottomRight.y, uv0.x, uv1.y);
    GsText_SetVertex(&packet, 3, bottomRight.x, bottomRight.y, uv1.x, uv1.y);
    packet.tag = gs_text_00201E5C->tag;
    if (gs_text_00201E5C->packet_base != 0) {
        GsText_EmitQuad(&packet);
    }
    if (gs_text_00201E5C->queue_cursor != 0) {
        *gs_text_00201E5C->queue_cursor++ = packet;
        gs_text_00201E5C->queued++;
        if ((u32)gs_text_00201E5C->queue_cursor >=
                gs_text_00201E5C->queue_base + gs_text_00201E5C->queue_bytes) {
            gs_text_00201E5C->queue_cursor = 0;
        }
    }
    return 1;
}
