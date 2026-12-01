#include "game/data.h"
#include "game/ee.h"
#include "sdk/string.h"

extern GsTextState *gs_text_00201E5C;
extern GsTextStyle *gs_text_style_00201E60;

void GsText_Init(s32 arg0, u8 arg1, u16 arg2) {
    gs_text_alloc_sdata_00201E58 = arg0;
    gs_text_00201E5C = GsText_Alloc(0x138, 0);
    gs_text_style_00201E60 = GsText_Alloc(0x90, 0);
    memset(gs_text_00201E5C, 0, 0x138);
    memset(gs_text_style_00201E60, 0, 0x90);
    if (arg2 != 0) {
        gs_text_00201E5C->x130 = arg2;
        gs_text_00201E5C->x134 = GsText_Alloc(arg2 * 2, 0);
    }
    gs_text_00201E5C->u.f.b48 = arg1;
    gs_text_00201E5C->u.f.b50 = 0;
    gs_text_style_00201E60->x0 = 0;
    gs_text_style_00201E60->x70 = 0;
    gs_text_style_00201E60->x74 = 0;
    gs_text_style_00201E60->x78 = 640.0f;
    gs_text_style_00201E60->x7C = 448.0f;
    GsText_SetPriority(0x23);
    GsText_SetFlag(1);
}
