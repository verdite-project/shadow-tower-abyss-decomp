#include "game/input_port.h"

PadRecord *Pad_GetRecord(s32 i, s32 j) {
    return &pad_state_004B6900.ports[i * 4 + j].rec;
}
