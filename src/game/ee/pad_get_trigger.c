#include "game/input_port.h"

s32 Pad_GetReqState(s32 i, s32 j) {
    return pad_state_004B6900.ports[i * 4 + j].req_state;
}
