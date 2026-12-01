#include "game/ee.h"
#include "sdk/stdio.h"

extern GsTextState *gs_text_00201E5C;
extern u8 *gs_text_style_00201E60;

/* passes the a1..a7 register save area (va_list contents); gcc va_start keeps an extra struct */
void GsText_Printf(const char *fmt, ...) {
    char buf[0x200];

    vsnprintf(buf, 0x1FF, fmt, (char *)__builtin_next_arg(fmt) - 0x38);
    buf[0x1FF] = 0;
    Sjis_ToWide((u16 *)(gs_text_00201E5C->x134), (s32)(0x100), (u8 *)(buf), (s32)(-1));
    GsText_DrawString(gs_text_style_00201E60 + 0x10, gs_text_00201E5C->x134);
}
