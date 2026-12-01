#include "game/input_port.h"

u8 Pad_GetMode(s32 i, s32 j) {
    return pad_state_004B6900.ports[i * 4 + j].mode;
}
