#include "game/ee.h"

void GsText_SetRubyScale(Vec2 *scale) {
    gs_text_style_00201E60->ruby_scale_x = scale->x;
    gs_text_style_00201E60->ruby_scale_y = scale->y;
}
