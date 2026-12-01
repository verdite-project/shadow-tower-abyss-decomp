#include "game/ee.h"

s32 GsText_End(void) {
    s32 *p = &gs_text_00201E5C->u.h.depth;

    if (*p == 0) {
        return 0;
    }
    if (--*p != 0) {
        return 0;
    }
    GsText_Kick();
    if ((gs_text_00201E5C->u.flags & 0x1000000000000ULL) &&
            *(u16 *)((u8 *)gs_text_00201E5C + 4) != 0) {
        GsText_WaitDma();
    }
    return *(u16 *)((u8 *)gs_text_00201E5C + 4);
}
