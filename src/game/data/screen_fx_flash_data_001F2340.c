#include "game/data.h"
#include "game/mdl.h"

/* data_001F2340: the game's data at 0x001F2340..., one object per label. */
/* used by: door, input_init, input_update, map_collision, map_command,
   matrix_compose, mdl_create_instance, menu, message, pad, player,
   player_se, script_op, text_00171BB0.s */

extern u8 door_sbss_00202030[0x4];
extern u8 menu_bss_00317230[];

Mtx mtx_identity_001F2340 = { { { 1.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 1.0f } } };

void *D_001F2380[0x20] = { mdl_create_instance_bss_00486940, mdl_create_instance_bss_00486900,
    menu_bss_00317230 + 0xC, menu_bss_00317230 + 8, menu_bss_00317230, door_sbss_00202030 };
