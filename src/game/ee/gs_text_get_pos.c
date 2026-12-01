#include "game/ee.h"

extern GsTextStyle *gs_text_style_00201E60;

void GsText_GetPos(f32 *arg0) {
    M2C_FIELD(arg0, f32 *, 0) = (f32)gs_text_style_00201E60->x10;
    M2C_FIELD(arg0, f32 *, 4) = (f32)gs_text_style_00201E60->x14;
}
