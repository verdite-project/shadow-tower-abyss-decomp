#include "game/ee.h"

void GsText_SetItalic(s32 on) {
    gs_text_style_00201E60->attr.italic = on != 0;
}
