#include "game/input_port.h"
#include "game/ee.h"
#include "sdk/string.h"

/* Call the out-of-line abs implementation used by the retail code. */
s32 func_00120570(s32);

static inline void clearInput(InputPort *state) {
    if (state) {
        state->buttons = 0;
        state->previousButtons = 0;
        state->buttonMask = 0;
        state->previousMask = 0;
        state->pressed = 0;
        state->repeated = 0;
        state->rightX = 0.0f;
        state->rightY = 0.0f;
        state->leftX = 0.0f;
        state->leftY = 0.0f;
        memset(state->pressure, 0, 0x30);
    }
}

static inline f32 normalizeAxis(u8 raw) {
    s16 sample = (s16)raw - 127;
    s16 adjustment;

    if (func_00120570(sample) < 30) {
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

    state = &menu_bss_00317230[port];
    if (state->settleFrames > 0) {
        clearInput(state);
        state->settleFrames--;
        return;
    }
    if (Pad_GetState(port, 0) != 6) {
        clearInput(state);
        return;
    }
    switch (mode = Pad_GetConnected(port, 0)) {
    case 0:
        Pad_RequestAnalog(port, 0, 3);
        clearInput(state);
        state->settleFrames = 10;
        return;
    case 1:
        Pad_RequestPressure(port, 0);
        clearInput(state);
        state->settleFrames = 10;
        return;
    case 2:
        state->mode = mode;
        break;
    default:
        clearInput(state);
        return;
    }
    if (state->mode != 0xFF && state->settleFrames == 0) {
        PadRecord *record = Pad_GetRecord(port, 0);

        state->previousButtons = state->buttons;
        state->buttons = record->buttons;
        state->pressed = record->pressed;
        state->repeated = record->repeated;
        state->previousMask = state->previousButtons;
        state->buttonMask = state->buttons;
        if (state->mode == 1 || state->mode == 2) {
            state->rightX = normalizeAxis(record->right_x);
            state->rightY = normalizeAxis(record->right_y);
            state->leftX = normalizeAxis(record->left_x);
            state->leftY = normalizeAxis(record->left_y);
        } else {
            state->rightX = 0.0f;
            state->rightY = 0.0f;
            state->leftX = 0.0f;
            state->leftY = 0.0f;
        }
        for (i = 0; i < 12; i++) {
            if (state->mode == 2) {
                f32 f;
                s16 v = record->pressure[i];

                if (v < 0) {
                    f = 0.0f;
                } else if (v > 240) {
                    f = 1.0f;
                } else {
                    f = v / 239.0f;
                }
                state->pressure[i] = f;
            } else {
                state->pressure[i] = 0.0f;
            }
        }
    } else {
        u32 j;

        state->previousButtons = 0;
        state->buttons = 0;
        state->pressed = 0;
        state->repeated = 0;
        state->previousMask = state->previousButtons;
        state->buttonMask = state->buttons;
        state->rightX = 0.0f;
        state->rightY = 0.0f;
        state->leftX = 0.0f;
        state->leftY = 0.0f;
        for (j = 0; j < 12; j++) {
            state->pressure[j] = 0.0f;
        }
        if (state->settleFrames) {
            state->settleFrames--;
        }
    }
}

/* .bss */
InputPort menu_bss_00317230[2];
