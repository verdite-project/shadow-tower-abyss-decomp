#include "game/ee.h"

void GsText_SetBold(s32 on) {
    gs_text_style_00201E60->attr.bold = on != 0;
}
