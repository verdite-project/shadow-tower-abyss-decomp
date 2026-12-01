#include "game/ee.h"

extern GsTextState *gs_text_00201E5C;
extern s32 gs_text_style_00201E60;

void GsText_PrintId(s32 arg0) {
    Sjis_ToWide(gs_text_00201E5C->x134, 0x100, (u32)arg0, -1);
    GsText_DrawString(gs_text_style_00201E60 + 0x10, (u16 *)gs_text_00201E5C->x134);
}
