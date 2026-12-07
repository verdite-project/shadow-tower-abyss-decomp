#ifndef GAME_INPUT_PORT_H
#define GAME_INPUT_PORT_H

#include "common.h"

/* Pad buttons, as InputPort.buttons, pressed and repeated hold them: scePadRead's button word,
   inverted so a set bit is a button down (Pad_Read). The menus take circle as confirm and cross as
   back; the analog sticks also set the direction bits in the menus (Menu_ReadInput). */
#define PAD_SELECT 0x0001
#define PAD_L3 0x0002
#define PAD_R3 0x0004
#define PAD_START 0x0008
#define PAD_UP 0x0010
#define PAD_RIGHT 0x0020
#define PAD_DOWN 0x0040
#define PAD_LEFT 0x0080
#define PAD_L2 0x0100
#define PAD_R2 0x0200
#define PAD_L1 0x0400
#define PAD_R1 0x0800
#define PAD_TRIANGLE 0x1000
#define PAD_CIRCLE 0x2000
#define PAD_CROSS 0x4000
#define PAD_SQUARE 0x8000
/* The d-pad's four direction bits (Input_Init's auto-repeat mask). */
#define PAD_DPAD (PAD_UP | PAD_RIGHT | PAD_DOWN | PAD_LEFT)

/* PadPort.mode, what the pad answers after Pad_RequestDigital, Pad_RequestAnalog and
   Pad_RequestPressure (-1 before it answers). Pad_GetConnected returns it; Input_Update asks a
   digital pad for analog mode, an analog pad for pressure mode, and reads the one in mode 2. */
typedef enum PadMode {
    PAD_MODE_NONE = -1,
    PAD_MODE_DIGITAL = 0,
    PAD_MODE_ANALOG = 1,
    PAD_MODE_PRESSURE = 2,
    PAD_MODE_NONE_U8 = 0xFF /* req_mode: the request has been acted on */
} PadMode;

/* PadPort.flags: what the pad said it supports in Pad_UpdateAll's detection phase. */
typedef enum PadFlags {
    PAD_FLAG_ANALOG = 1,
    PAD_FLAG_ACTUATORS = 2,
    PAD_FLAG_PRESSURE = 4
} PadFlags;

/* Pad_UpdateAll's phase, the scePad* calls it makes: the SET phases start a request, the WAIT
   phases poll it, and the READY phases read the pad in that mode. */
typedef enum PadPhase {
    PAD_PHASE_IDLE = 0,
    PAD_PHASE_DETECT_ANALOG = 0x28,
    PAD_PHASE_DETECT_ANALOG_2 = 0x46,
    PAD_PHASE_SET_DIGITAL = 0x64,
    PAD_PHASE_WAIT_DIGITAL = 0x65,
    PAD_PHASE_SET_ANALOG = 0x6E,
    PAD_PHASE_WAIT_ANALOG = 0x6F,
    PAD_PHASE_SET_PRESSURE = 0x78,
    PAD_PHASE_WAIT_PRESSURE = 0x79,
    PAD_PHASE_CLEAR_PRESSURE = 0x82,
    PAD_PHASE_WAIT_CLEAR_PRESSURE = 0x83,
    PAD_PHASE_ALIGN_ACTUATORS = 0xC8,
    PAD_PHASE_WAIT_ACTUATORS = 0xC9,
    PAD_PHASE_DIGITAL = 0xFD,
    PAD_PHASE_ANALOG = 0xFE,
    PAD_PHASE_PRESSURE = 0xFF
} PadPhase;

/* scePadGetState (libpad): the pad is ready to read only while its state is STABLE. */
#define PAD_STATE_STABLE 6

typedef struct {
    u16 buttons;
    u16 previous_buttons;
    u16 button_mask;
    u16 previous_mask;
    u16 pressed;
    u16 repeated;
    f32 right_x;
    f32 right_y;
    f32 left_x;
    f32 left_y;
    f32 pressure[12];
    u8 pad4C[4];
    u16 repeat_mask;
    u8 repeat_delay;
    u8 repeat_interval : 6;
    u8 mode : 2;
    u8 settle_frames;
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
   then one every interval frames. */
typedef struct PadRepeat {
    u8 delay;
    u8 interval;
    u8 count;
    u8 state; /* PadRepeatState */
} PadRepeat;

typedef enum PadRepeatState {
    PAD_REPEAT_UP = 0,
    PAD_REPEAT_PRESSED = 1,
    PAD_REPEAT_REPEATING = 2
} PadRepeatState;

/* One controller (port * 4 + slot). dma is the buffer scePadPortOpen gets (64-byte aligned, which
   rounds PadState up to 0xE40). mode is what the pad
   is in (-1 none, 0 digital, 1 analog, 2 pressure), req_mode what Pad_RequestDigital,
   Pad_RequestAnalog or Pad_RequestPressure asked for (0xFF once Pad_UpdateAll has acted on it); phase
   is Pad_UpdateAll's state machine, saved_phase where it resumes after aligning the actuators.
   flags: 1 analog mode available, 2 actuators, 4 pressure mode available. */
typedef struct PadPort {
    u8 dma[256] __attribute__((aligned(64)));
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
    u8 small_rumble_enabled; /* 1: act[0] is Pad_SetRumbleSmall's level; 0: Pad_SetRumble's on/off */
    u8 pad_183[0x3D];
} PadPort;

/* The pad module's state: two ports of four slots; open has a bit per slot Pad_PortOpen opened. */
typedef struct PadState {
    PadPort ports[8];
    u8 open[2];
} PadState;

extern InputPort input_ports[2];
extern PadState pad_state;

void Input_Update(s32 port);
void Pad_ClearRepeat(s32 port, s32 slot, u16 mask);
s32 Pad_GetConnected(s32 port, s32 slot);
u16 Pad_GetHeld(s32 port, s32 slot);
u8 Pad_GetMode(s32 port, s32 slot);
u16 Pad_GetPressed(s32 port, s32 slot);
PadRecord *Pad_GetRecord(s32 port, s32 slot);
u16 Pad_GetRepeated(s32 port, s32 slot);
s32 Pad_GetReqState(s32 port, s32 slot);
s32 Pad_GetState(s32 port, s32 slot);
s32 Pad_Init(s32 mode);
s32 Pad_PortOpen(s32 port, s32 slot);
s32 Pad_Read(PadPort *pad, s32 port, s32 slot);
s32 Pad_RequestAnalog(s32 port, s32 slot, s32 lock);
void Pad_RequestDigital(s32 port, s32 slot, s8 lock);
s32 Pad_RequestPressure(s32 port, s32 slot);
void Pad_SetActBuffer(s32 port, s32 slot, u8 *src);
void Pad_SetEnabled(s32 port, s32 slot, u8 on);
void Pad_SetRepeat(s32 port, s32 slot, u16 mask, u16 delay, u16 interval);
void Pad_SetRumble(s32 port, s32 slot, u32 level_in);
void Pad_SetRumbleSmall(s32 port, s32 slot, u16 level);
void Pad_StepRepeat(PadPort *pad);
void Pad_UpdateAll(void);
#endif
