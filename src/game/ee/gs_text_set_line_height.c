#include "game/ee.h"

extern GsTextStyle *gs_text_style_00201E60;

void GsText_SetLineHeight(f32 fparg0) {
    gs_text_style_00201E60->x60 = fparg0;
}
