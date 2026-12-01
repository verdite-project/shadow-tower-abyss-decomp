#include "game/ee.h"

s32 Credits_InitText(s32 arg0) {
    s32 temp_16;

    temp_16 = GsText_GetVramOffset(0);
    return temp_16 + GsText_PackColor(1, 0x100) + (M2C_FIELD(arg0, u16 *, 8) << 7);
}
