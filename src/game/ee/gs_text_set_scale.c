#include "game/ee.h"

extern GsTextStyle *gs_text_style_00201E60;

void GsText_SetScale(void *arg0) {
    gs_text_style_00201E60->x30 = (f32)M2C_FIELD(arg0, f32 *, 0);
    gs_text_style_00201E60->x34 = (f32)M2C_FIELD(arg0, f32 *, 4);
}
