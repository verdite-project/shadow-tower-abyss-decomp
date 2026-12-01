#include "game/input_port.h"

void Pad_SetRumble(s32 i, s32 j, u32 v_in) {
    u8 v = (u8)v_in;
    PadPort *e = &pad_state_004B6900.ports[i * 4 + j];

    if (!e->unk_182) {
        if (v) {
            e->act[0] = 1;
        } else {
            e->act[0] = 0;
        }
    }
    e->act[1] = v;
}
