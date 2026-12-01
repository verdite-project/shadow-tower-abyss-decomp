#include "game/ee.h"

void vsnprintf(char *, s32, const char *, void *);

extern GsTextState *gs_text_00201E5C;
extern f32 *gs_text_style_00201E60;

void GsText_PrintfAt(f32 *a, const char *fmt, ...) {
    char buf[0x200];

    vsnprintf(buf, 0x1FF, fmt, (char *)__builtin_next_arg(fmt) - 0x30);
    buf[0x1FF] = 0;
    Sjis_ToWide((u16 *)(gs_text_00201E5C->x134), (s32)(0x100), (u8 *)(buf), (s32)(-1));
    *gs_text_style_00201E60 = *a;
    GsText_DrawString(a, gs_text_00201E5C->x134);
}
