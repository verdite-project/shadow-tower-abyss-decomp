#include "game/ee.h"

extern GsTextState *gs_text_00201E5C;

#define BIT 0x1000000000000ULL

void GsText_Kick(void) {
    s32 v;

    if (gs_text_00201E5C->x8 != 0) {
        if (gs_text_00201E5C->u.h.b != 0) {
            gs_text_00201E5C->xC -= 0x34;
            if (!(gs_text_00201E5C->u.d & BIT)) {
                gs_text_00201E5C->xC -= 4;
            }
            *gs_text_00201E5C->xC = 0xC;
            if (!(gs_text_00201E5C->u.d & BIT)) {
                (*gs_text_00201E5C->xC)++;
            }
        } else {
            *gs_text_00201E5C->xC = 0;
        }
        if (!(gs_text_00201E5C->u.d & BIT)) {
            *gs_text_00201E5C->xC |= 0x60000000;
        } else {
            *gs_text_00201E5C->xC |= 0x70000000;
        }
        gs_text_00201E5C->xC[1] = 0;
    }
}
