#include "game/ee.h"

void GsText_SetColor(u32 color) {
    gs_text_style_00201E60->attr.color = color;
    gs_text_style_00201E60->default_color = color;
}
