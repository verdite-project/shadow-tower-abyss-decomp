#include "game/ee.h"

s32 GsText_Begin(void) {
    GsTextState *s = gs_text_00201E5C;

    if (s->font == 0) {
        return -1;
    }
    if (++s->u.h.depth != 1) {
        return 0;
    }
    GsText_ResetState();
    gs_text_00201E5C->tag = 0;
    gs_text_00201E5C->u.h.count = 0;
    gs_text_00201E5C->cursor.w = (s32 *)gs_text_00201E5C->packet_base;
    GsText_FlushPacket();
    return 0;
}
