#include "common.h"
#include "game/ui_types.h"

/* data_001F3160: the game's data at 0x001F3160..., one object per label. */
/* used by: pause_menu_open */

extern UiAnimKey pause_menu_open_data_001F3180[];

UiAnimDraw pause_menu_open_data_001F31C0 = { 0, 5, 0, pause_menu_open_data_001F3180, 7, -3.0f, 0,
    0 };
