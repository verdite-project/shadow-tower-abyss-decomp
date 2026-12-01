#include "game/ee.h"
#include "game/data.h"
#include "sdk/string.h"

typedef struct {
    s32 format;
    u8 pad04[4];
    u16 height;
} Font;

typedef struct {
    f32 u0, v0, u1, v1;
    s16 bearing, width, advance, tag;
} Glyph;

typedef struct {
    u8 pad00[8];
    s32 packetBase;
    u8 pad0C[0xC];
    u32 queueBase;
    GsTextPacket *queueCursor;
    u32 queueBytes;
    s32 queued;
    Font *font;
    u16 tag;
} GlyphState;

typedef struct {
    u8 pad00[0x10];
    Vec position, scaledPosition;
    f32 scaleX, scaleY;
    u8 pad38[8];
    f32 scaledX, scaledY;
    u8 pad48[8];
    s32 doubleStrike, slant, scaled;
    u8 pad5C[4];
    f32 slantWidth;
    u8 pad64[0xC];
    f32 clipLeft, clipTop, clipRight, clipBottom;
} GlyphStyle;

/* a view of Vec2, not merged */
typedef struct {
    f32 x, y;
} GlyphPoint __attribute__((aligned(8)));

extern GlyphState *gs_text_00201E5C;
extern GlyphStyle *gs_text_style_00201E60;

s32 GsText_EmitGlyph(void *data) {
    Glyph *glyph = data;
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
    if (gs_text_style_00201E60->doubleStrike != 0) {
        Vu0_CopyQword(&savedPosition, &gs_text_style_00201E60->position);
        gs_text_style_00201E60->doubleStrike = 0;
        GsText_EmitGlyph(glyph);
        gs_text_style_00201E60->doubleStrike = 1;
        Vu0_CopyQword(&gs_text_style_00201E60->position, &savedPosition);
        if (gs_text_style_00201E60->scaled != 0) {
            gs_text_style_00201E60->scaledPosition.x +=
                    gs_text_style_00201E60->scaleX * gs_text_style_00201E60->scaledX;
        } else {
            gs_text_style_00201E60->position.x += gs_text_style_00201E60->scaleX;
        }
    }
    uv0.x = glyph->u0;
    uv0.y = glyph->v0;
    uv1.x = glyph->u1;
    uv1.y = glyph->v1;
    /* GsText_Init starts with the unscaled path. The hint lets ee-gcc put
     * its coordinate-bias load in the branch-likely delay slot. */
    if (__builtin_expect(gs_text_style_00201E60->scaled, 0)) {
        bearing = glyph->bearing < 0 ? 0 : glyph->bearing;
        gs_text_style_00201E60->scaledPosition.x +=
                (f32)bearing * gs_text_style_00201E60->scaleX * gs_text_style_00201E60->scaledX;
        topLeft.x = gs_text_style_00201E60->scaledPosition.x - gs_text_emit_glyph_sdata_00201B84;
        bottomRight.x =
                (gs_text_style_00201E60->scaledPosition.x - gs_text_emit_glyph_sdata_00201B84) +
                (f32)glyph->width * gs_text_style_00201E60->scaleX *
                        gs_text_style_00201E60->scaledX;
        topLeft.y = gs_text_style_00201E60->scaledPosition.y - gs_text_emit_glyph_sdata_00201B84;
        bottomRight.y =
                (gs_text_style_00201E60->scaledPosition.y - gs_text_emit_glyph_sdata_00201B84) +
                (f32)gs_text_00201E5C->font->height * gs_text_style_00201E60->scaleY *
                        gs_text_style_00201E60->scaledY;
        gs_text_style_00201E60->scaledPosition.x += (f32)glyph->advance *
                                                    gs_text_style_00201E60->scaleX *
                                                    gs_text_style_00201E60->scaledX;
    } else {
        gs_text_style_00201E60->scaledPosition.x = gs_text_style_00201E60->position.x;
        gs_text_style_00201E60->scaledPosition.y =
                gs_text_style_00201E60->position.y - (f32)gs_text_00201E5C->font->height *
                                                             gs_text_style_00201E60->scaleY *
                                                             gs_text_style_00201E60->scaledY;
        bearing = glyph->bearing < 0 ? 0 : glyph->bearing;
        gs_text_style_00201E60->position.x += (f32)bearing * gs_text_style_00201E60->scaleX;
        topLeft.x = gs_text_style_00201E60->position.x - gs_text_emit_glyph_sdata_00201B84;
        bottomRight.x = (gs_text_style_00201E60->position.x - gs_text_emit_glyph_sdata_00201B84) +
                        (f32)glyph->width * gs_text_style_00201E60->scaleX;
        topLeft.y = gs_text_style_00201E60->position.y - gs_text_emit_glyph_sdata_00201B84;
        bottomRight.y = (gs_text_style_00201E60->position.y - gs_text_emit_glyph_sdata_00201B84) +
                        (f32)gs_text_00201E5C->font->height * gs_text_style_00201E60->scaleY;
        gs_text_style_00201E60->position.x += (f32)glyph->advance * gs_text_style_00201E60->scaleX;
    }
    {
        GlyphStyle *style = gs_text_style_00201E60;
        GlyphPoint corners[2] = { { topLeft.x + offset, topLeft.y },
            { bottomRight.x + offset, bottomRight.y } };

        if (style->clipRight < corners[0].x || corners[1].x < style->clipLeft ||
                style->clipBottom < corners[0].y || corners[1].y < style->clipTop) {
            packet.clip = 1;
        } else {
            packet.clip = 0;
        }
    }
    if (packet.clip == 1) {
        return 0;
    }
    offset = (f32)gs_text_style_00201E60->slant * gs_text_style_00201E60->slantWidth *
             gs_text_style_00201E60->scaleX;
    GsText_SetVertex(&packet, 0, topLeft.x + offset, topLeft.y, uv0.x, uv0.y);
    GsText_SetVertex(&packet, 1, bottomRight.x + offset, topLeft.y, uv1.x, uv0.y);
    GsText_SetVertex(&packet, 2, topLeft.x, bottomRight.y, uv0.x, uv1.y);
    GsText_SetVertex(&packet, 3, bottomRight.x, bottomRight.y, uv1.x, uv1.y);
    packet.tag = gs_text_00201E5C->tag;
    if (gs_text_00201E5C->packetBase != 0) {
        GsText_EmitQuad(&packet);
    }
    if (gs_text_00201E5C->queueCursor != 0) {
        *gs_text_00201E5C->queueCursor++ = packet;
        gs_text_00201E5C->queued++;
        if ((u32)gs_text_00201E5C->queueCursor >=
                gs_text_00201E5C->queueBase + gs_text_00201E5C->queueBytes) {
            gs_text_00201E5C->queueCursor = 0;
        }
    }
    return 1;
}
