#include "game/data.h"
#include "sdk/string.h"
#include "game/ui.h"

u8 Option_GetSoundMode(void) {
    return *option_mode_sdata_00201E10;
}

s32 Option_GetMoveEffect(void) {
    return M2C_FIELD(option_mode_sdata_00201E10, u8 *, 8);
}

u8 Option_GetControlType(void) {
    return M2C_FIELD(option_mode_sdata_00201E10, u8 *, 7);
}

u8 Option_GetOutputMode(void) {
    return M2C_FIELD(option_mode_sdata_00201E10, u8 *, 1);
}

u8 Option_GetBgmVolume(void) {
    return M2C_FIELD(option_mode_sdata_00201E10, u8 *, 5);
}

u8 Option_GetSeVolume(void) {
    return M2C_FIELD(option_mode_sdata_00201E10, u8 *, 4);
}

u8 Option_GetByte3(void) {
    return M2C_FIELD(option_mode_sdata_00201E10, u8 *, 3);
}

u8 Option_GetByte2(void) {
    return M2C_FIELD(option_mode_sdata_00201E10, u8 *, 2);
}

void Option_Load(s32 arg0) {
    if (arg0 != 0) {
        memcpy((void *)((*(s32 *)&option_mode_sdata_00201E10)), (void *)arg0, 0x10);
    }
}

void Option_Store(void *p) {
    if (p) {
        memcpy((void *)((s32)p), (void *)((*(s32 *)&option_mode_sdata_00201E10)), 0x10);
    }
}
