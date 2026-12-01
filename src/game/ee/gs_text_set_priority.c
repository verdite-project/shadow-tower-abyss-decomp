#include "game/ee.h"

extern GsTextStyle *gs_text_style_00201E60;

void GsText_SetPriority(s16 arg0) {
    gs_text_style_00201E60->x80 = arg0;
}
