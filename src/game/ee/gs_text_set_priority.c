#include "game/ee.h"

void GsText_SetEscapeChar(s16 c) {
    gs_text_style_00201E60->escape_char = c;
}
