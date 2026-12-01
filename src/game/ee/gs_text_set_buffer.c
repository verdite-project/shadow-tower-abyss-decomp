#include "game/ee.h"

extern GsTextState *gs_text_00201E5C;

void GsText_SetBuffer(s32 arg0) {
    gs_text_00201E5C->x28 = arg0;
}
