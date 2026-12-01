#include "common.h"

/* data_001F32A0: the game's data at 0x001F32A0..., one object per label. */
/* used by: enemy_list, storage_draw, title */

s32 storage_draw_data_001F32A0[0x4] = { 0, 1, 2, 3 };

s32 storage_draw_data_001F32B0[0x10] = { -0x3fc00000, 0xfa6, -0x40000000, 0xfa5, -0x40800000, 0xfa4,
    0, 0xfa3, 0x3f800000, 0xfa2, 0x40000000, 0xfa1, 0x40400000, 0xfa0, 0, 0 };

s32 storage_draw_data_001F32F0[0x8] = { 0, 5, 0, (s32)storage_draw_data_001F32B0, 7, -0x3fc00000, 0,
    0 };
