#include "game/data.h"
#include "game/ee.h"
#include "sdk/string.h"

void GsText_Init(s32 arg0, u8 arg1, u16 arg2) {
    gs_text_alloc_sdata_00201E58 = arg0;
    gs_text_00201E5C = GsText_Alloc(sizeof(GsTextState), 0);
    gs_text_style_00201E60 = GsText_Alloc(sizeof(GsTextStyle), 0);
    memset(gs_text_00201E5C, 0, sizeof(GsTextState));
    memset(gs_text_style_00201E60, 0, sizeof(GsTextStyle));
    if (arg2 != 0) {
        gs_text_00201E5C->wide_len = arg2;
        gs_text_00201E5C->wide_buf = GsText_Alloc(arg2 * 2, 0);
    }
    gs_text_00201E5C->u.f.auto_flush = arg1;
    gs_text_00201E5C->u.f.b50 = 0;
    gs_text_style_00201E60->line_x = 0;
    gs_text_style_00201E60->clip_left = 0;
    gs_text_style_00201E60->clip_top = 0;
    gs_text_style_00201E60->clip_right = 640.0f;
    gs_text_style_00201E60->clip_bottom = 448.0f;
    GsText_SetEscapeChar('#');
    GsText_SetFlag(1);
}
