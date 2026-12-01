#include "game/ee.h"

void GsText_SetClip(f32 left, f32 right, f32 top, f32 bottom) {
    gs_text_style_00201E60->clip_left = left;
    gs_text_style_00201E60->clip_top = top;
    gs_text_style_00201E60->clip_right = right;
    gs_text_style_00201E60->clip_bottom = bottom;
}
