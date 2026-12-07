#include "game/math.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "game/input_port.h"
#include "game/input.h"

static inline Vibration *Vibe_FindFree(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (vibe_state.ch[i].active == 0) {
            return &vibe_state.ch[i];
        }
    }

    return NULL;
}

void Vibe_StartLarge(f32 scale, f32 amp, f32 base, f32 duration, f32 rate) {
    Vibration *v = Vibe_FindFree();

    if (v != NULL) {
        v->scale = scale;
        v->amp = amp;
        v->base = base;
        v->duration = duration;
        v->rate = 16.0f * rate;
        v->time = 0;
        v->motor = VIBE_MOTOR_LARGE;
        v->active = 1;
    }
}

void Vibe_StartSmall(f32 scale, f32 amp, f32 base, f32 duration, f32 rate) {
    Vibration *v = Vibe_FindFree();

    if (v != NULL) {
        v->scale = scale;
        v->amp = amp;
        v->base = base;
        v->duration = duration;
        v->rate = 16.0f * rate;
        v->time = 0;
        v->motor = VIBE_MOTOR_SMALL;
        v->active = 1;
    }
}

static inline s32 Vibe_IsRunning(void) {
    return !vibe_state.flags.f.stopped && vibe_state.flags.f.enabled;
}

void Vibe_Update(s32 on, f32 dt) {
    f32 sample;
    f32 acc[2] = { 0 };
    Noise noise;
    s32 i;
    f32 level;

    vibe_state.flags.f.enabled = on != 0;
    noise.fbm = 1;
    noise.fade_ends = 1;
    noise.idx[0] = 0;
    noise.base = 0;
    for (i = 0; i < 16; i++) {
        if (vibe_state.ch[i].active != 0) {
            noise.fade_in = 0.25f * vibe_state.ch[i].duration;
            noise.fade_out = 0.25f * vibe_state.ch[i].duration;
            noise.amp = vibe_state.ch[i].amp;
            noise.base = vibe_state.ch[i].base;
            noise.scale = vibe_state.ch[i].scale;
            noise.roughness = vibe_state.ch[i].rate;
            Noise_Eval(&noise, 1, &sample, vibe_state.ch[i].time, 0.0f, vibe_state.ch[i].duration);
            acc[vibe_state.ch[i].motor] += sample;
            vibe_state.ch[i].time += dt;
            if (!(vibe_state.ch[i].time <= vibe_state.ch[i].duration)) {
                vibe_state.ch[i].active = 0;
            }
        }
    }

    if (acc[0] < 0.0f) {
        acc[0] = 0.0f;
    }

    if (acc[1] < 0.0f) {
        acc[1] = 0.0f;
    }

    if (!vibe_state.flags.f.stopped && vibe_state.flags.f.enabled) {
        if (Vibe_IsRunning()) {
            Pad_SetRumbleSmall(0, 0, (s32)acc[0]);
        } else {
            Pad_SetRumbleSmall(0, 0, 0);
        }

        level = (f32)(s32)acc[1] / 255.0f;
        if (vibe_state.flags.f.stopped || !vibe_state.flags.f.enabled) {
            Pad_SetRumble(0, 0, 0);
        }

        Pad_SetRumble(0, 0, 255.0f * powf(level, 0.5f));
    }
}

void Vibe_Enable(s32 on) {
    vibe_state.flags.f.stopped = on != 0;
    if (on) {
        if (Vibe_IsRunning()) {
            Pad_SetRumbleSmall(0, 0, 0);
        } else {
            Pad_SetRumbleSmall(0, 0, on - on);
        }

        if (vibe_state.flags.f.stopped || !vibe_state.flags.f.enabled) {
            Pad_SetRumble(0, 0, 0);
        }

        Pad_SetRumble(0, 0, 255.0f * powf(0.0f, 0.5f));
    }
}

void Vibe_StopAll(void) {
    Pad_SetRumbleSmall(0, 0, 0);
    Pad_SetRumble(0, 0, 0);
    memset(vibe_state.ch, 0, sizeof(vibe_state.ch));
}

void Vibe_Clear(void) {
    memset(&vibe_state, 0, 0x204);
}

VibeState vibe_state;
