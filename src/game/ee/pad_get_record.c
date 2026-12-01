#include "game/input_port.h"

extern InputPadRecord sound_driver_call_bss_004B6A00[];

InputPadRecord *Pad_GetRecord(s32 i, s32 j) {
    return &sound_driver_call_bss_004B6A00[i * 4 + j];
}
