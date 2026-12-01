#include "game/input_port.h"

void Pad_SetActBuffer(s32 i, s32 j, u8 *src) {
    s32 k;
    u8 *d = pad_state_004B6900.ports[i * 4 + j].act;

    for (k = 0; k < 6; k++) {
        *d++ = src[k];
    }
}
