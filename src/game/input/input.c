#include "game/input_port.h"
#include "game/input.h"
#include "sdk/string.h"
#include "sdk/stdlib.h"

static inline void Input_Clear(InputPort *state) {
    if (state) {
        state->buttons = 0;
        state->previous_buttons = 0;
        state->button_mask = 0;
        state->previous_mask = 0;
        state->pressed = 0;
        state->repeated = 0;
        state->right_x = 0.0f;
        state->right_y = 0.0f;
        state->left_x = 0.0f;
        state->left_y = 0.0f;
        memset(state->pressure, 0, sizeof(state->pressure));
    }
}

static inline f32 Input_NormalizeAxis(u8 raw) {
    s16 sample = (s16)raw - 127;
    s16 adjustment;

    if (abs(sample) < 30) {
        return 0.0f;
    }

    if (sample > 128) {
        sample = 127;
    }

    if (sample < -128) {
        sample = -127;
    }

    adjustment = sample < 0 ? 30 : -30;
    sample += adjustment;

    return sample / 97.0f;
}

void Input_Update(s32 port) {
    InputPort *state;
    u32 i;
    u32 mode;

    state = &input_ports[port];
    if (state->settle_frames > 0) {
        Input_Clear(state);
        state->settle_frames--;

        return;
    }

    if (Pad_GetState(port, 0) != PAD_STATE_STABLE) {
        Input_Clear(state);

        return;
    }

    switch (mode = Pad_GetConnected(port, 0)) {
    case PAD_MODE_DIGITAL:
        Pad_RequestAnalog(port, 0, 3);
        Input_Clear(state);
        state->settle_frames = 10;

        return;
    case PAD_MODE_ANALOG:
        Pad_RequestPressure(port, 0);
        Input_Clear(state);
        state->settle_frames = 10;

        return;
    case PAD_MODE_PRESSURE:
        state->mode = mode;
        break;
    default:
        Input_Clear(state);

        return;
    }

    if (state->mode != 0xFF && state->settle_frames == 0) {
        PadRecord *record = Pad_GetRecord(port, 0);

        state->previous_buttons = state->buttons;
        state->buttons = record->buttons;
        state->pressed = record->pressed;
        state->repeated = record->repeated;
        state->previous_mask = state->previous_buttons;
        state->button_mask = state->buttons;
        if (state->mode == PAD_MODE_ANALOG || state->mode == PAD_MODE_PRESSURE) {
            state->right_x = Input_NormalizeAxis(record->right_x);
            state->right_y = Input_NormalizeAxis(record->right_y);
            state->left_x = Input_NormalizeAxis(record->left_x);
            state->left_y = Input_NormalizeAxis(record->left_y);
        } else {
            state->right_x = 0.0f;
            state->right_y = 0.0f;
            state->left_x = 0.0f;
            state->left_y = 0.0f;
        }

        for (i = 0; i < 12; i++) {
            if (state->mode == PAD_MODE_PRESSURE) {
                f32 level;
                s16 raw = record->pressure[i];

                if (raw < 0) {
                    level = 0.0f;
                } else if (raw > 240) {
                    level = 1.0f;
                } else {
                    level = raw / 239.0f;
                }

                state->pressure[i] = level;
            } else {
                state->pressure[i] = 0.0f;
            }
        }
    } else {
        u32 j;

        state->previous_buttons = 0;
        state->buttons = 0;
        state->pressed = 0;
        state->repeated = 0;
        state->previous_mask = state->previous_buttons;
        state->button_mask = state->buttons;
        state->right_x = 0.0f;
        state->right_y = 0.0f;
        state->left_x = 0.0f;
        state->left_y = 0.0f;
        for (j = 0; j < 12; j++) {
            state->pressure[j] = 0.0f;
        }

        if (state->settle_frames) {
            state->settle_frames--;
        }
    }
}

InputPort input_ports[2];

void Input_Poll(void) {
    s32 port;

    Pad_UpdateAll();
    port = 0;
    do {
        Pad_SetEnabled(port, 0, 1);
        Input_Update(port);
        port += 1;
    } while ((u32)port < 2U);
}

static inline InputPort *Input_GetPort(s32 port) {
    return &input_ports[port];
}

void Input_Init(void) {
    u32 port;

    memset(input_ports, 0, sizeof(input_ports));
    Pad_Init(0);
    Pad_UpdateAll();
    for (port = 0; port < 2; port++) {
        Input_GetPort(port)->mode = 3;
        Input_GetPort(port)->settle_frames = 10;
        Pad_PortOpen(port, 0);
    }

    for (port = 0; port < 2; port++) {
        Input_GetPort(port)->repeat_mask = PAD_DPAD;
        Input_GetPort(port)->repeat_delay = 0xF;
        Input_GetPort(port)->repeat_interval = 4;
        Pad_ClearRepeat(port, 0, 0xFFFF);
        Pad_SetRepeat(port, 0, PAD_DPAD, 0xF, 4);
    }
}
