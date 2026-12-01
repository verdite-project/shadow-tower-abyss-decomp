#include "game/ee_types.h"

extern PadPort pad_state_004B6900[];

void Pad_SetRumbleLarge(s32 i, s32 j, u16 v) {
    PadPort *e = &pad_state_004B6900[i * 4 + j];

    if (e->x182) {
        e->x174 = v;
    }
}
