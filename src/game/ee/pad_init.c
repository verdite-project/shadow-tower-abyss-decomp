#include "game/input_port.h"
#include "sdk/libpad.h"

s32 Pad_Init(s32 mode) {
    PadPort *p;
    s32 i;

    pad_state_004B6900.open[0] = 0;
    pad_state_004B6900.open[1] = 0;
    p = pad_state_004B6900.ports;
    for (i = 0; i < 8; i++) {
        p->rec.pressed = 0;
        p->rec.repeated = 0;
        p->repeat_mask = 0;
        p->phase = 0;
        p->type = 0;
        p->mode = -1;
        p->req_mode = -1;
        p->lock = 0;
        p->unk_182 = 0;
        p++;
    }
    return scePadInit(mode);
}
