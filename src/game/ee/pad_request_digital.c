#include "game/input_port.h"

void Pad_RequestDigital(s32 i, s32 j, s8 v) {
    PadPort *e = &pad_state_004B6900.ports[i * 4 + j];

    e->lock = v;
    e->req_mode = 0;
}
