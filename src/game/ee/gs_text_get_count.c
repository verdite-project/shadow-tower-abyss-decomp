#include "game/ee.h"

extern GsTextState *gs_text_00201E5C;

s32 GsText_GetCount(void) {
    return gs_text_00201E5C->x24;
}
