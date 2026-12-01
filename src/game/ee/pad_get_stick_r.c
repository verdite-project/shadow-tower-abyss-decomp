#include "game/ee_types.h"

extern PadPort sound_driver_call_bss_004B6A00[];

u16 Pad_GetStickR(s32 i, s32 j) {
    return sound_driver_call_bss_004B6A00[i * 4 + j].x22;
}
