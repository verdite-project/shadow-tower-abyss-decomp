#include "game/input_port.h"

void Pad_SetRumbleLarge(s32 i, s32 j, u16 v) {
    PadPort *e = &pad_state_004B6900.ports[i * 4 + j];

    if (e->unk_182) {
        e->act[0] = v;
    }
}
