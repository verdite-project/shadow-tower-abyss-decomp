#include "game/ee.h"

extern s32 gs_text_style_00201E60;

void GsText_PrintId(s32 arg0) {
    Sjis_ToWide(gs_text_00201E5C->wide_buf, 0x100, (u32)arg0, -1);
    GsText_DrawString(gs_text_style_00201E60 + 0x10, (u16 *)gs_text_00201E5C->wide_buf);
}
