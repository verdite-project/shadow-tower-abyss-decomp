#include "game/ee.h"

void GsText_SetVram(s32 arg0, u32 arg1) {
    gs_text_00201E5C->packet_base = AlignUp(arg0, 0x10);
    gs_text_00201E5C->packet_bytes = arg1;
    gs_text_00201E5C->packet_bytes -= gs_text_00201E5C->packet_base - arg0;
    gs_text_00201E5C->capacity = gs_text_00201E5C->packet_bytes >> 4;
    gs_text_00201E5C->capacity -= 6;
    gs_text_00201E5C->capacity /= 13;
}
