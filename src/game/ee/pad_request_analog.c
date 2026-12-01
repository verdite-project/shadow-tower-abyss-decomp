#include "game/input_port.h"

s32 Pad_RequestAnalog(s32 i, s32 j, s32 v) {
    PadPort *e = &pad_state_004B6900.ports[i * 4 + j];

    if (!(e->flags & 1)) {
        return 0;
    }
    e->lock = v;
    e->req_mode = 1;
    return 1;
}
