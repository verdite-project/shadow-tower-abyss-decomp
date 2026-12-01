#include "game/ee_types.h"

extern PadPort pad_state_004B6900[];

s32 Pad_RequestAnalog(s32 i, s32 j, s32 v) {
    PadPort *e = &pad_state_004B6900[i * 4 + j];

    if (!(e->x17D & 1)) {
        return 0;
    }
    e->x180 = v;
    e->x17F = 1;
    return 1;
}
