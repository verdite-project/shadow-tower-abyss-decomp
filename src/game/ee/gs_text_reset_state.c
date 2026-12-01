#include "game/ee.h"
#include "game/data.h"

extern GsTextState *gs_text_00201E5C;
extern GsTextStyle *gs_text_style_00201E60;

void GsText_ResetState(void) {
    gs_text_style_00201E60->x5C = 0;
    gs_text_style_00201E60->x48 = -1;
    gs_text_style_00201E60->x4C = -1;
    gs_text_style_00201E60->x10 = 0;
    gs_text_style_00201E60->x14 = 0;
    gs_text_style_00201E60->x30 = 1.0f;
    gs_text_style_00201E60->x34 = 1.0f;
    gs_text_style_00201E60->x40 = gs_text_reset_state_sdata_00201B80;
    gs_text_style_00201E60->x44 = gs_text_reset_state_sdata_00201B80;
    gs_text_style_00201E60->x58 = gs_text_style_00201E60->x54 = gs_text_style_00201E60->x50 = 0;
    gs_text_style_00201E60->x60 = 3.0f;
    gs_text_style_00201E60->x0 = 0;
    gs_text_00201E5C->x1C = gs_text_00201E5C->x18;
    gs_text_00201E5C->x24 = 0;
}
