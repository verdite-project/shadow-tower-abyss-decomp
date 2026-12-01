#include "common.h"
#include "game/ui_types.h"

/* data_001F2F60: the game's data at 0x001F2F60..., one object per label. */
/* used by: databook_char_update_wrap, databook_item_draw,
   databook_item_reset, equip_draw, hud_draw, item_menu_draw */

UiXform db_item_proc_draw_info_data_001F2F60 = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };

UiAnimKey databook_item_reset_data_001F2F80[8] = { { -3.0f, 4006 }, { -2.0f, 4005 },
    { -1.0f, 4004 }, { 0.0f, 4003 }, { 1.0f, 4002 }, { 2.0f, 4001 }, { 3.0f, 4000 }, { 0.0f, 0 } };

UiAnimDraw databook_item_reset_data_001F2FC0 = { 0, 5, 0, databook_item_reset_data_001F2F80, 7,
    -3.0f, 0, 0 };

UiXform databook_item_reset_data_001F2FE0 = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
