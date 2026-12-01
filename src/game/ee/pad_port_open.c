#include "game/input_port.h"
#include "sdk/libpad.h"

s32 Pad_PortOpen(s32 port, s32 slot) {
    pad_state_004B6900.open[port] |= 1 << slot;
    return scePadPortOpen(port, slot, &pad_state_004B6900.ports[port * 4 + slot]);
}
