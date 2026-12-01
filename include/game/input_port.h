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

/* What scePadRead returns for a controller (status 0 when the read is valid, the controller type
   in the upper nibble of id, the buttons active low until Pad_Read inverts them), then the edges
   Pad_UpdateAll adds: pressed (buttons that went down this frame), repeated (Pad_StepRepeat). */
typedef struct PadRecord {
    u8 status;
    u8 id;
    u16 buttons;
    u8 right_x;
    u8 right_y;
    u8 left_x;
    u8 left_y;
    u8 pressure[12];
    u8 pad_14[0xC];
    u16 pressed;
    u16 repeated;
} PadRecord;

/* Auto-repeat of one button (Pad_SetRepeat, Pad_StepRepeat): the first repeat after delay frames,
   then one every interval frames; state 0 up, 1 pressed, 2 repeating. */
typedef struct PadRepeat {
    u8 delay;
    u8 interval;
    u8 count;
    u8 state;
} PadRepeat;

/* One controller (port * 4 + slot). dma is the buffer scePadPortOpen gets (64-byte aligned, which
   rounds PadState up to 0xE40). mode is what the pad
   is in (-1 none, 0 digital, 1 analog, 2 pressure), req_mode what Pad_RequestDigital,
   Pad_RequestAnalog or Pad_RequestPressure asked for (0xFF once Pad_UpdateAll has acted on it); phase
   is Pad_UpdateAll's state machine, saved_phase where it resumes after aligning the actuators.
   flags: 1 analog mode available, 2 actuators, 4 pressure mode available. */
typedef struct PadPort {
    u8 dma[0x100] __attribute__((aligned(64)));
    PadRecord rec;
    PadRepeat repeat[16];
    u16 repeat_mask;
    u8 pad_166[2];
    s32 state;
    s32 req_state;
    s32 act_count;
    u8 act[6];
    u8 phase;
    u8 saved_phase;
    u8 type;
    u8 flags;
    u8 mode;
    u8 req_mode;
    u8 lock;
    u8 act_aligned;
    u8 unk_182;
    u8 pad_183[0x3D];
} PadPort;

/* The pad module's state: two ports of four slots; open has a bit per slot Pad_PortOpen opened. */
typedef struct PadState {
    PadPort ports[8];
    u8 open[2];
} PadState;

extern PadState pad_state_004B6900;

s32 Pad_Read(PadPort *port, s32 port_no, s32 slot);
void Pad_StepRepeat(PadPort *port);

extern InputPort menu_bss_00317230[2];

void Input_Update(s32 port);
s32 Pad_Init(s32 mode);
s32 Pad_PortOpen(s32 port, s32 slot);
void Pad_UpdateAll(void);
PadRecord *Pad_GetRecord(s32 port, s32 slot);
s32 Pad_GetState(s32 port, s32 slot);
s32 Pad_GetReqState(s32 port, s32 slot);
s32 Pad_GetConnected(s32 port, s32 slot);
u8 Pad_GetMode(s32 port, s32 slot);
u16 Pad_GetHeld(s32 port, s32 slot);
u16 Pad_GetPressed(s32 port, s32 slot);
u16 Pad_GetRepeated(s32 port, s32 slot);
void Pad_SetRepeat(s32 port, s32 slot, u16 mask, u16 delay, u16 interval);
void Pad_ClearRepeat(s32 port, s32 slot, u16 mask);
s32 Pad_RequestPressure(s32 port, s32 slot);
s32 Pad_RequestAnalog(s32 port, s32 slot, s32 lock);
void Pad_RequestDigital(s32 port, s32 slot, s8 lock);
void Pad_SetEnabled(s32 port, s32 slot, u8 v);
void Pad_SetActBuffer(s32 port, s32 slot, u8 *src);
void Pad_SetRumble(s32 port, s32 slot, u32 v_in);
void Pad_SetRumbleLarge(s32 port, s32 slot, u16 v);
#endif
