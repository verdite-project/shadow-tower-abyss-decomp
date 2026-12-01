#include "game/data.h"

/* data_001F2340: the game's data at 0x001F2340..., one object per label. */
/* used by: door, input_init, input_update, map_collision, map_command,
   matrix_compose, mdl_create_instance, menu, message, pad, player,
   player_se, script_op, text_00171BB0.s */

extern u8 door_sbss_00202030[0x4];
extern u8 menu_bss_00317230[];

s32 mdl_create_instance_data_001F2340[0x30] = { 0x3f800000, 0, 0, 0, 0, 0x3f800000, 0, 0, 0, 0,
    0x3f800000, 0, 0, 0, 0, 0x3f800000, (s32)mdl_create_instance_bss_00486940,
    (s32)mdl_create_instance_bss_00486900, (s32)(menu_bss_00317230 + 0xC),
    (s32)(menu_bss_00317230 + 8), (s32)menu_bss_00317230, (s32)door_sbss_00202030, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
