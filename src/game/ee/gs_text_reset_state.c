#include "game/ee.h"
#include "game/data.h"

void GsText_ResetState(void) {
    gs_text_style_00201E60->align = 0;
    gs_text_style_00201E60->default_color = -1;
    gs_text_style_00201E60->attr.color = -1;
    gs_text_style_00201E60->pos.x = 0;
    gs_text_style_00201E60->pos.y = 0;
    gs_text_style_00201E60->scale_x = 1.0f;
    gs_text_style_00201E60->scale_y = 1.0f;
    gs_text_style_00201E60->ruby_scale_x = gs_text_reset_state_sdata_00201B80;
    gs_text_style_00201E60->ruby_scale_y = gs_text_reset_state_sdata_00201B80;
    gs_text_style_00201E60->attr.ruby = gs_text_style_00201E60->attr.italic =
            gs_text_style_00201E60->attr.bold = 0;
    gs_text_style_00201E60->italic_slant = 3.0f;
    gs_text_style_00201E60->line_x = 0;
    gs_text_00201E5C->queue_cursor = (GsTextPacket *)gs_text_00201E5C->queue_base;
    gs_text_00201E5C->queued = 0;
}
