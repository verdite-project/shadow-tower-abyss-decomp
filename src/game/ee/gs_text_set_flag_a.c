#include "game/ee.h"

extern GsTextStyle *gs_text_style_00201E60;

void GsText_SetFlagA(s32 arg0) {
    gs_text_style_00201E60->x50 = (s32)(arg0 != 0);
}
