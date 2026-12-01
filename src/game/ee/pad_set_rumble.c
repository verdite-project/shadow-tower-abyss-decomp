#include "game/ee_types.h"

extern PadPort pad_state_004B6900[];

void Pad_SetRumble(s32 i, s32 j, u32 v_in) {
    u8 v = (u8)v_in;
    PadPort *e = &pad_state_004B6900[i * 4 + j];

    if (!e->x182) {
        if (v) {
            e->x174 = 1;
        } else {
            e->x174 = 0;
        }
    }
    e->x175 = v;
}
