#include "game/ee.h"

void GsText_SetQword(s32 i, s64 a, s64 b) {
    gs_text_00201E5C->tex[i].tex0 = a;
    gs_text_00201E5C->tex[i].tex1 = b;
}
