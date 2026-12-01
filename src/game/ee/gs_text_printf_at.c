#include "game/ee.h"
#include "sdk/stdio.h"

void GsText_PrintfAt(f32 *a, const char *fmt, ...) {
    char buf[0x200];

    vsnprintf(buf, 0x1FF, fmt, (char *)__builtin_next_arg(fmt) - 0x30);
    buf[0x1FF] = 0;
    Sjis_ToWide((u16 *)(gs_text_00201E5C->wide_buf), (s32)(0x100), (u8 *)(buf), (s32)(-1));
    gs_text_style_00201E60->line_x = a[0];
    GsText_DrawString(a, gs_text_00201E5C->wide_buf);
}
