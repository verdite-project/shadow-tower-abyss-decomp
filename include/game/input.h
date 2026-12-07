#ifndef GAME_INPUT_H
#define GAME_INPUT_H

#include "common.h"

/* Vibration.motor: which of Vibe_Update's two accumulators the effect drives. motor 0 drives the
   small, on/off motor (Pad_SetRumbleSmall, act[0]), 1 the large one (Pad_SetRumble, act[1]); the
   start functions pick it (Vibe_StartSmall, Vibe_StartLarge). */
typedef enum VibeMotor {
    VIBE_MOTOR_SMALL = 0,
    VIBE_MOTOR_LARGE = 1
} VibeMotor;

/* One rumble effect (Vibe_StartLarge / Vibe_StartSmall): Vibe_Update feeds its first five members
   to Noise_Eval each frame until time passes duration. */
typedef struct {
    f32 scale;
    f32 amp;
    f32 base;
    f32 duration;
    f32 rate;
    f32 time;
    u8 motor; /* VibeMotor */
    u8 active;
    u8 pad_1A[6];
} Vibration;

/* VibeState.flags: enabled is Vibe_Update's on argument (the vibration option, set every frame);
   stopped is set by Vibe_Enable(1) when the world is not active, which also zeroes the motors.
   The motors run while enabled is set and stopped is not. */
typedef union VibeFlags {
    u8 b;
    struct {
        u8 enabled : 1;
        u8 stopped : 1;
        u8 pad : 6;
    } f;
} VibeFlags;

/* The vibration module's state. */
typedef struct {
    Vibration ch[16];
    VibeFlags flags;
    u8 pad_201[0xF];
} VibeState;

extern VibeState vibe_state;

void Input_Init(void);
void Input_Poll(void);
s32 Pad_AnyButtonPressed(void);
void Vibe_Clear(void);
void Vibe_Enable(s32 on);
void Vibe_StartLarge(f32 scale, f32 amp, f32 base, f32 duration, f32 rate);
void Vibe_StartSmall(f32 scale, f32 amp, f32 base, f32 duration, f32 rate);
void Vibe_StopAll(void);
void Vibe_Update(s32 on, f32 dt);
#endif
