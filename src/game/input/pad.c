#include "common.h"
#include "game/player.h"
#include "game/input_port.h"

s32 Pad_AnyButtonPressed(void) {
    Input_Poll();
    return ((*map_command_bss_00317238) & 0xF008) != 0;
}
