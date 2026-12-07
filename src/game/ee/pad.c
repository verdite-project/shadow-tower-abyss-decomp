#include "game/input_port.h"
#include "sdk/libpad.h"

s32 Pad_Read(PadPort *pad, s32 port, s32 slot) {
    PadRecord rec;
    s32 old_type;

    old_type = pad->type;
    if (scePadRead(port, slot, (u8 *)&rec) == 0) {
        return 0;
    }

    if (rec.status == 0) {
        pad->type = rec.id >> 4;
        if (old_type != 0 && pad->type != old_type) {
            return -1;
        }

        pad->rec = rec;
        pad->rec.buttons = ~pad->rec.buttons;
    }

    return 1;
}

void Pad_StepRepeat(PadPort *pad) {
    s32 i;
    u16 bit;
    PadRepeat *rep;

    pad->rec.repeated = 0;
    for (i = 0; i < 16; i++) {
        bit = 1 << i;
        if (pad->repeat_mask & bit) {
            rep = &pad->repeat[i];
            if (!(pad->rec.buttons & bit)) {
                rep->state = PAD_REPEAT_UP;
            } else if (pad->rec.pressed & bit) {
                pad->rec.repeated |= bit;
                rep->state = PAD_REPEAT_PRESSED;
                rep->count = rep->delay;
            } else if (--rep->count == 0) {
                pad->rec.repeated |= bit;
                rep->state = PAD_REPEAT_REPEATING;
                rep->count = rep->interval;
            }
        }
    }
}

s32 Pad_Init(s32 mode) {
    PadPort *pad;
    s32 i;

    pad_state.open[0] = 0;
    pad_state.open[1] = 0;
    pad = pad_state.ports;
    for (i = 0; i < 8; i++) {
        pad->rec.pressed = 0;
        pad->rec.repeated = 0;
        pad->repeat_mask = 0;
        pad->phase = PAD_PHASE_IDLE;
        pad->type = 0;
        pad->mode = PAD_MODE_NONE;
        pad->req_mode = PAD_MODE_NONE;
        pad->lock = 0;
        pad->small_rumble_enabled = 0;
        pad++;
    }

    return scePadInit(mode);
}

s32 Pad_PortOpen(s32 port, s32 slot) {
    pad_state.open[port] |= 1 << slot;

    return scePadPortOpen(port, slot, &pad_state.ports[port * 4 + slot]);
}

void Pad_UpdateAll(void) {
    u8 act[6];
    s32 port;
    s32 slot;
    PadPort *pad;
    s32 id;
    s32 ext_id;
    s32 result;
    s32 i;
    u16 old_buttons;

    for (port = 0; port < 2; port++) {
        for (slot = 0; slot < 4; slot++) {
            if (!((pad_state.open[port] >> slot) & 1)) {
                continue;
            }

            pad = &pad_state.ports[port * 4 + slot];
            if ((pad->state = scePadGetState(port, slot)) == 0) {
                pad->phase = PAD_PHASE_IDLE;
            }

            pad->req_state = scePadGetReqState(port, slot);
            switch (pad->phase) {
            case 0:
                pad->mode = PAD_MODE_NONE;
                if (pad->state == 0) {
                    break;
                }

                id = scePadInfoMode(port, slot, 1, 0);
                if (id == 0) {
                    break;
                }

                ext_id = scePadInfoMode(port, slot, 2, 0);
                pad->flags = 0;
                if (ext_id > 0) {
                    id = ext_id;
                }

                pad->act_aligned = 0;
                /* IDs 2, 3 and 0x100 leave the phase unchanged. */
                if (id < 7) {
                    if (id >= 5) {
                        continue;
                    }

                    if (id < 2) {
                        continue;
                    }

                    if (id >= 4) {
                        pad->phase = PAD_PHASE_DETECT_ANALOG;
                    }
                } else {
                    if (id == 0x100) {
                        continue;
                    }

                    if (id > 256) {
                        continue;
                    }

                    if (id != 7) {
                        continue;
                    }

                    pad->phase = PAD_PHASE_DETECT_ANALOG_2;
                }

                break;
            case PAD_PHASE_DETECT_ANALOG:
            case PAD_PHASE_DETECT_ANALOG_2:
                if (pad->phase != PAD_PHASE_DETECT_ANALOG ||
                        scePadInfoMode(port, slot, 4, -1) != 0) {
                    pad->flags |= PAD_FLAG_ANALOG;
                }

                if ((pad->act_count = scePadInfoAct(port, slot, -1, 0)) != 0) {
                    pad->flags |= PAD_FLAG_ACTUATORS;
                }

                if (scePadInfoPressMode(port, slot) == 1) {
                    pad->flags |= PAD_FLAG_PRESSURE;
                }

                if ((pad->flags & PAD_FLAG_ANALOG) &&
                        (pad->req_mode == PAD_MODE_ANALOG || pad->req_mode == PAD_MODE_PRESSURE)) {
                    pad->phase = PAD_PHASE_SET_ANALOG;
                } else if (pad->req_mode == PAD_MODE_DIGITAL) {
                    pad->phase = PAD_PHASE_SET_DIGITAL;
                } else if (pad->phase == PAD_PHASE_DETECT_ANALOG) {
                    pad->phase = PAD_PHASE_DIGITAL;
                } else {
                    pad->phase = PAD_PHASE_ANALOG;
                }

                break;
            case PAD_PHASE_SET_DIGITAL:
                if (scePadSetMainMode(port, slot, 0, pad->lock) == 1) {
                    pad->phase = PAD_PHASE_WAIT_DIGITAL;
                }

                break;
            case PAD_PHASE_WAIT_DIGITAL:
                if (pad->req_state == 1) {
                    pad->phase = PAD_PHASE_SET_DIGITAL;
                }

                if (pad->req_state == 0 && (pad->state == 6 || pad->state == 2)) {
                    pad->act_aligned = 0;
                    pad->phase = PAD_PHASE_DIGITAL;
                }

                break;
            case PAD_PHASE_SET_ANALOG:
                if (scePadSetMainMode(port, slot, 1, pad->lock) == 1) {
                    pad->phase = PAD_PHASE_WAIT_ANALOG;
                }

                break;
            case PAD_PHASE_WAIT_ANALOG:
                if (pad->req_state == 1) {
                    pad->phase = PAD_PHASE_SET_ANALOG;
                }

                if (pad->req_state == 0 && (pad->state == 6 || pad->state == 2)) {
                    pad->act_aligned = 0;
                    if (scePadInfoPressMode(port, slot) == 1) {
                        pad->flags |= PAD_FLAG_PRESSURE;
                    }

                    pad->phase = PAD_PHASE_ANALOG;
                }

                break;
            case PAD_PHASE_SET_PRESSURE:
                if (scePadEnterPressMode(port, slot) == 1) {
                    pad->phase = PAD_PHASE_WAIT_PRESSURE;
                }

                break;
            case PAD_PHASE_WAIT_PRESSURE:
                if (pad->req_state == 1) {
                    pad->phase = PAD_PHASE_SET_PRESSURE;
                }

                if (pad->req_state == 0 && (pad->state == 6 || pad->state == 2)) {
                    pad->phase = PAD_PHASE_PRESSURE;
                }

                break;
            case PAD_PHASE_CLEAR_PRESSURE:
                if (scePadExitPressMode(port, slot) == 1) {
                    pad->phase = PAD_PHASE_WAIT_CLEAR_PRESSURE;
                }

                break;
            case PAD_PHASE_WAIT_CLEAR_PRESSURE:
                if (pad->req_state == 1) {
                    pad->phase = PAD_PHASE_CLEAR_PRESSURE;
                }

                if (pad->req_state == 0 && (pad->state == 6 || pad->state == 2)) {
                    pad->phase = PAD_PHASE_ANALOG;
                }

                break;
            case PAD_PHASE_ALIGN_ACTUATORS:
                for (i = 0; i < 6; i++) {
                    act[i] = 0xFF;
                    pad->act[i] = 0;
                }

                for (i = 0; i < pad->act_count; i++) {
                    act[i] = i;
                }

                if (scePadSetActAlign(port, slot, (char *)act) == 1) {
                    pad->phase++;
                }

                break;
            case PAD_PHASE_WAIT_ACTUATORS:
                if (pad->req_state == 1) {
                    pad->phase--;
                }

                if (pad->req_state == 0) {
                    pad->act_aligned = 1;
                    pad->phase = pad->saved_phase;
                }

                break;
            case PAD_PHASE_PRESSURE:
                if (pad->req_mode == PAD_MODE_PRESSURE) {
                    pad->req_mode = PAD_MODE_NONE_U8;
                }

                if (pad->req_mode < PAD_MODE_PRESSURE) {
                    pad->phase = PAD_PHASE_CLEAR_PRESSURE;
                    pad->mode = PAD_MODE_NONE;
                    break;
                }

                pad->mode = PAD_MODE_PRESSURE;
                if (pad->act_aligned || !(pad->flags & PAD_FLAG_ACTUATORS)) {
                    goto read_pad;
                }

                pad->saved_phase = pad->phase;
                pad->phase = PAD_PHASE_ALIGN_ACTUATORS;
                break;
            case PAD_PHASE_ANALOG:
                if (pad->req_mode == PAD_MODE_ANALOG) {
                    pad->req_mode = PAD_MODE_NONE_U8;
                }

                if (pad->req_mode == PAD_MODE_DIGITAL) {
                    pad->mode = PAD_MODE_NONE;
                    pad->phase = PAD_PHASE_IDLE;
                    break;
                }

                if (pad->req_mode == PAD_MODE_PRESSURE) {
                    if (pad->flags & PAD_FLAG_PRESSURE) {
                        pad->phase = PAD_PHASE_SET_PRESSURE;
                        pad->mode = PAD_MODE_NONE;
                        break;
                    }
                }

                pad->mode = PAD_MODE_ANALOG;
                if (pad->act_aligned == 0 && (pad->flags & PAD_FLAG_ACTUATORS)) {
                    pad->saved_phase = pad->phase;
                    pad->phase = PAD_PHASE_ALIGN_ACTUATORS;
                } else {
                    goto read_pad;
                }

                break;
            case PAD_PHASE_DIGITAL: {
                /* The signed byte/word copy keeps the request in v1 while
                 * ee-gcc schedules the subtraction in the branch delay slot. */
                s8 requested_mode = pad->req_mode;
                s32 mode = requested_mode;

                if (pad->req_mode == PAD_MODE_DIGITAL) {
                    pad->req_mode = PAD_MODE_NONE_U8;
                } else {
                    requested_mode = mode;
                }

                if ((u8)(pad->req_mode - 1) < 2) {
                    pad->mode = PAD_MODE_NONE;
                    pad->phase = PAD_PHASE_IDLE;
                    break;
                }

                pad->mode = PAD_MODE_DIGITAL;
                if (pad->act_aligned == 0 && (pad->flags & PAD_FLAG_ACTUATORS)) {
                    pad->saved_phase = pad->phase;
                    pad->phase = PAD_PHASE_ALIGN_ACTUATORS;
                    break;
                }

                goto read_pad;
            }
read_pad:
                old_buttons = pad->rec.buttons;
                result = Pad_Read(pad, port, slot);
                if (result != 0) {
                    if (result == -1) {
                        pad->phase = PAD_PHASE_IDLE;
                    }

                    pad->rec.pressed = pad->rec.buttons & ~old_buttons;
                    Pad_StepRepeat(pad);
                    if ((pad->flags & PAD_FLAG_ACTUATORS) && pad->state == 6) {
                        scePadSetActDirect(port, slot, pad->act);
                    }
                }

                break;
            }
        }
    }
}

s32 Pad_GetState(s32 port, s32 slot) {
    return pad_state.ports[port * 4 + slot].state;
}

u8 Pad_GetMode(s32 port, s32 slot) {
    return pad_state.ports[port * 4 + slot].mode;
}

s32 Pad_GetReqState(s32 port, s32 slot) {
    return pad_state.ports[port * 4 + slot].req_state;
}

PadRecord *Pad_GetRecord(s32 port, s32 slot) {
    return &pad_state.ports[port * 4 + slot].rec;
}

u16 Pad_GetHeld(s32 port, s32 slot) {
    return pad_state.ports[port * 4 + slot].rec.buttons;
}

u16 Pad_GetPressed(s32 port, s32 slot) {
    return pad_state.ports[port * 4 + slot].rec.pressed;
}

u16 Pad_GetRepeated(s32 port, s32 slot) {
    return pad_state.ports[port * 4 + slot].rec.repeated;
}

void Pad_SetRepeat(s32 port, s32 slot, u16 mask, u16 delay, u16 interval) {
    PadPort *pad = &pad_state.ports[port * 4 + slot];
    s32 i;

    pad->repeat_mask |= mask;
    for (i = 0; i < 16; i++) {
        if ((mask >> i) & 1) {
            pad->repeat[i].delay = delay;
            pad->repeat[i].interval = interval;
            pad->repeat[i].count = 0;
            pad->repeat[i].state = PAD_REPEAT_UP;
        }
    }
}

void Pad_ClearRepeat(s32 port, s32 slot, u16 mask) {
    PadPort *pad = &pad_state.ports[port * 4 + slot];

    pad->repeat_mask &= ~mask;
}

void Pad_SetActBuffer(s32 port, s32 slot, u8 *src) {
    s32 i;
    u8 *dst = pad_state.ports[port * 4 + slot].act;

    for (i = 0; i < 6; i++) {
        *dst++ = src[i];
    }
}

void Pad_SetRumble(s32 port, s32 slot, u32 level_in) {
    u8 level = (u8)level_in;
    PadPort *pad = &pad_state.ports[port * 4 + slot];

    if (!pad->small_rumble_enabled) {
        if (level) {
            pad->act[0] = 1;
        } else {
            pad->act[0] = 0;
        }
    }

    pad->act[1] = level;
}

void Pad_SetRumbleSmall(s32 port, s32 slot, u16 level) {
    PadPort *pad = &pad_state.ports[port * 4 + slot];

    if (pad->small_rumble_enabled) {
        pad->act[0] = level;
    }
}

void Pad_SetEnabled(s32 port, s32 slot, u8 on) {
    pad_state.ports[port * 4 + slot].small_rumble_enabled = on;
}

void Pad_RequestDigital(s32 port, s32 slot, s8 lock) {
    PadPort *pad = &pad_state.ports[port * 4 + slot];

    pad->lock = lock;
    pad->req_mode = PAD_MODE_DIGITAL;
}

s32 Pad_RequestAnalog(s32 port, s32 slot, s32 lock) {
    PadPort *pad = &pad_state.ports[port * 4 + slot];

    if (!(pad->flags & PAD_FLAG_ANALOG)) {
        return 0;
    }

    pad->lock = lock;
    pad->req_mode = PAD_MODE_ANALOG;

    return 1;
}

/* mode == 1 with flags bit 2 clear, tested as one doubleword (only this spelling matches) */
typedef struct {
    u8 pad[0x178];
    u64 dw_178;
} PadPortWords;

s32 Pad_RequestPressure(s32 port, s32 slot) {
    PadPort *pad = &pad_state.ports[port * 4 + slot];

    if ((((PadPortWords *)pad)->dw_178 & 0xFF040000000000) == 0x1000000000000) {
        return 0;
    }

    pad->req_mode = PAD_MODE_PRESSURE;

    return 1;
}

s32 Pad_GetConnected(s32 port, s32 slot) {
    return pad_state.ports[port * 4 + slot].mode;
}

PadState pad_state;
