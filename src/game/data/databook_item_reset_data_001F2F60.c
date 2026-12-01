#include "common.h"
#include "game/ui_types.h"

/* data_001F2F60: the game's data at 0x001F2F60..., one object per label. */
/* used by: databook_char_update_wrap, databook_item_draw,
   databook_item_reset, equip_draw, hud_draw, item_menu_draw */

f32 db_item_proc_draw_info_data_001F2F60[0x8] = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };

s32 databook_item_reset_data_001F2F80[0x10] = { -0x3fc00000, 0xfa6, -0x40000000, 0xfa5, -0x40800000,
    0xfa4, 0, 0xfa3, 0x3f800000, 0xfa2, 0x40000000, 0xfa1, 0x40400000, 0xfa0, 0, 0 };

UiAnimDraw databook_item_reset_data_001F2FC0 = { 0, 5, 0, databook_item_reset_data_001F2F80, 7,
    -3.0f, 0, 0 };

f32 databook_item_reset_data_001F2FE0[0x8] = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };
