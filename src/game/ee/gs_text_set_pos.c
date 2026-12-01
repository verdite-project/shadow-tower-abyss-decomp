#include "game/ee.h"

extern GsTextStyle *gs_text_style_00201E60;

void GsText_SetPos(void *arg0) {
    if (arg0 != NULL) {
        gs_text_style_00201E60->x10 = (f32)M2C_FIELD(arg0, f32 *, 0);
        gs_text_style_00201E60->x14 = (f32)M2C_FIELD(arg0, f32 *, 4);
    }
}
