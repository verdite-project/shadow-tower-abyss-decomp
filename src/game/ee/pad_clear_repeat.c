#include "game/ee_types.h"

extern PadPort pad_state_004B6900[];

void Pad_ClearRepeat(s32 i, s32 j, u16 v) {
    PadPort *e = &pad_state_004B6900[i * 4 + j];

    e->x164 &= ~v;
}
