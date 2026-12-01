#include "game/ee_types.h"

extern PadPort pad_state_004B6900[];

void Pad_RequestDigital(s32 i, s32 j, s8 v) {
    PadPort *e = &pad_state_004B6900[i * 4 + j];

    e->x180 = v;
    e->x17F = 0;
}
