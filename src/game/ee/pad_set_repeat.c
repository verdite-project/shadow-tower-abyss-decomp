#include "game/input_port.h"

void Pad_SetRepeat(s32 a, s32 b, u16 mask, u16 x, u16 y) {
    PadPort *e = &pad_state_004B6900.ports[a * 4 + b];
    s32 i;

    e->repeat_mask |= mask;
    for (i = 0; i < 16; i++) {
        if ((mask >> i) & 1) {
            e->repeat[i].delay = x;
            e->repeat[i].interval = y;
            e->repeat[i].count = 0;
            e->repeat[i].state = 0;
        }
    }
}
