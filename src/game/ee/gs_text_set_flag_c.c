#include "game/ee.h"

void GsText_SetRuby(s32 on) {
    gs_text_style_00201E60->attr.ruby = on != 0;
}
