#include "common.h"
#include "game/ui_types.h"

/* data_001F32A0: the game's data at 0x001F32A0..., one object per label. */
/* used by: enemy_list, storage_draw, title */

extern UiAnimKey storage_draw_data_001F32B0[];

UiAnimDraw storage_draw_data_001F32F0 = { 0, 5, 0, storage_draw_data_001F32B0, 7, -3.0f, 0, 0 };
