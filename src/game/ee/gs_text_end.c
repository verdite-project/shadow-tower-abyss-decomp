#include "game/ee.h"

extern GsTextState *gs_text_00201E5C;

s32 GsText_End(void) {
    s32 *p = (s32 *)gs_text_00201E5C;

    if (*p == 0) {
        return 0;
    }
    if (--*p != 0) {
        return 0;
    }
    GsText_Kick();
    if ((gs_text_00201E5C->u.d & 0x1000000000000ULL) && *(u16 *)((u8 *)gs_text_00201E5C + 4) != 0) {
        GsText_WaitDma();
    }
    return *(u16 *)((u8 *)gs_text_00201E5C + 4);
}
