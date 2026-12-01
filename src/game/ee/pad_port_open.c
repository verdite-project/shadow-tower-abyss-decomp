#include "types.h"
#include "sdk/libpad.h"

typedef struct {
    u8 b[0x1C0];
} PadBuf;

typedef struct {
    PadBuf buf[8];
    u8 open[8];
} PadState;

extern PadState pad_state_004B6900;

s32 Pad_PortOpen(s32 port, s32 slot) {
    pad_state_004B6900.open[port] |= 1 << slot;
    return scePadPortOpen(port, slot, &pad_state_004B6900.buf[port * 4 + slot]);
}
