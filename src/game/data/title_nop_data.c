#include "common.h"

/* data_001F32A0: the game's data at 0x001F32A0..., one object per label. */
/* used by: enemy_list, storage_draw, title */

extern s32 storage_draw_data_001F32B0[0x10];

s32 storage_draw_data_001F32F0[0x8] = { 0, 5, 0, (s32)storage_draw_data_001F32B0, 7, -0x3fc00000, 0,
    0 };
