#include "game/ee.h"

extern GsTextStyle *gs_text_style_00201E60;

void GsText_SetSpacing(f32 fparg0) {
    gs_text_style_00201E60->x64 = fparg0;
}
