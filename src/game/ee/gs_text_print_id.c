#include "game/ee.h"

void GsText_Print(u8 *sjis) {
    Sjis_ToWide(gs_text_00201E5C->wide_buf, 0x100, sjis, -1);
    GsText_DrawString(&gs_text_style_00201E60->pos.x, gs_text_00201E5C->wide_buf);
}
