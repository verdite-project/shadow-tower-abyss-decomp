#include "game/ee.h"

void GsText_SetScale(Vec2 *scale) {
    gs_text_style_00201E60->scale_x = scale->x;
    gs_text_style_00201E60->scale_y = scale->y;
}
