#ifndef GAME_INPUT_PORT_H
#define GAME_INPUT_PORT_H

#include "common.h"

typedef struct {
    u16 buttons;
    u16 previousButtons;
    u16 buttonMask;
    u16 previousMask;
    u16 pressed;
    u16 repeated;
    f32 rightX;
    f32 rightY;
    f32 leftX;
    f32 leftY;
    f32 pressure[12];
    u8 pad4C[4];
    u16 repeatMask;
    u8 repeatDelay;
    u8 repeatInterval : 6;
    u8 mode : 2;
    u8 settleFrames;
    u8 pad55[3];
} InputPort;

typedef struct {
    u8 pad00[2];
    u16 buttons;
    u8 rightX;
    u8 rightY;
    u8 leftX;
    u8 leftY;
    u8 pressure[12];
    u8 pad14[0xC];
    u16 pressed;
    u16 repeated;
    u8 pad24[0x1C0 - 0x24];
} InputPadRecord;

extern InputPort menu_bss_00317230[2];

void Input_Update(s32 port);
InputPadRecord *Pad_GetRecord(s32 port, s32 slot);
#endif
