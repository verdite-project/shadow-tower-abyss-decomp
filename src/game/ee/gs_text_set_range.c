#include "game/ee.h"

extern GsTextState *gs_text_00201E5C;

void GsText_SetRange(s32 arg0, s32 arg1) {
    gs_text_00201E5C->x18 = arg0;
    gs_text_00201E5C->x20 = arg1;
}
