#include "game/ee.h"

extern GsTextState *gs_text_00201E5C;

void GsText_SetVram(s32 arg0, u32 arg1) {
    gs_text_00201E5C->x8 = AlignUp(arg0, 0x10);
    gs_text_00201E5C->x10 = arg1;
    gs_text_00201E5C->x10 -= gs_text_00201E5C->x8 - arg0;
    gs_text_00201E5C->x14 = gs_text_00201E5C->x10 >> 4;
    gs_text_00201E5C->x14 -= 6;
    gs_text_00201E5C->x14 /= 13;
}
