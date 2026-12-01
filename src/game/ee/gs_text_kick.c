#include "game/ee.h"

#define BIT 0x1000000000000ULL

void GsText_Kick(void) {
    s32 v;

    if (gs_text_00201E5C->packet_base != 0) {
        if (gs_text_00201E5C->u.h.count != 0) {
            gs_text_00201E5C->cursor.w -= 0x34;
            if (!(gs_text_00201E5C->u.flags & BIT)) {
                gs_text_00201E5C->cursor.w -= 4;
            }
            *gs_text_00201E5C->cursor.w = 0xC;
            if (!(gs_text_00201E5C->u.flags & BIT)) {
                (*gs_text_00201E5C->cursor.w)++;
            }
        } else {
            *gs_text_00201E5C->cursor.w = 0;
        }
        if (!(gs_text_00201E5C->u.flags & BIT)) {
            *gs_text_00201E5C->cursor.w |= 0x60000000;
        } else {
            *gs_text_00201E5C->cursor.w |= 0x70000000;
        }
        gs_text_00201E5C->cursor.w[1] = 0;
    }
}
