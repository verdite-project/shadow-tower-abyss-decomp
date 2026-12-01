#include "game/ee_types.h"

extern PadPort sound_driver_call_bss_004B6A00[];

void Pad_SetEnabled(s32 i, s32 j, u8 v) {
    sound_driver_call_bss_004B6A00[i * 4 + j].x82 = v;
}
