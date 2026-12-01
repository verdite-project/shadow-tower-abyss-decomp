#include "game/input_port.h"
#include "sdk/libpad.h"

void Pad_UpdateAll(void) {
    u8 act[6];
    s32 port;
    s32 slot;
    PadPort *e;
    s32 id;
    s32 ext;
    s32 r;
    s32 i;
    u16 old;

    for (port = 0; port < 2; port++) {
        for (slot = 0; slot < 4; slot++) {
            if (!((pad_state_004B6900.open[port] >> slot) & 1)) {
                continue;
            }
            e = &pad_state_004B6900.ports[port * 4 + slot];
            if ((e->state = scePadGetState(port, slot)) == 0) {
                e->phase = 0;
            }
            e->req_state = scePadGetReqState(port, slot);
            switch (e->phase) {
            case 0:
                e->mode = -1;
                if (e->state == 0) {
                    break;
                }
                id = scePadInfoMode(port, slot, 1, 0);
                if (id == 0) {
                    break;
                }
                ext = scePadInfoMode(port, slot, 2, 0);
                e->flags = 0;
                if (ext > 0) {
                    id = ext;
                }
                e->act_aligned = 0;
                /* IDs 2, 3 and 0x100 leave the phase unchanged. */
                if (id < 7) {
                    if (id >= 5) {
                        continue;
                    }
                    if (id < 2) {
                        continue;
                    }
                    if (id >= 4) {
                        e->phase = 0x28;
                    }
                } else {
                    if (id == 0x100) {
                        continue;
                    }
                    if (id > 0x100) {
                        continue;
                    }
                    if (id != 7) {
                        continue;
                    }
                    e->phase = 0x46;
                }
                break;
            case 0x28:
            case 0x46:
                if (e->phase != 0x28 || scePadInfoMode(port, slot, 4, -1) != 0) {
                    e->flags |= 1;
                }
                if ((e->act_count = scePadInfoAct(port, slot, -1, 0)) != 0) {
                    e->flags |= 2;
                }
                if (scePadInfoPressMode(port, slot) == 1) {
                    e->flags |= 4;
                }
                if ((e->flags & 1) && (e->req_mode == 1 || e->req_mode == 2)) {
                    e->phase = 0x6E;
                } else if (e->req_mode == 0) {
                    e->phase = 0x64;
                } else if (e->phase == 0x28) {
                    e->phase = 0xFD;
                } else {
                    e->phase = 0xFE;
                }
                break;
            case 0x64:
                if (scePadSetMainMode(port, slot, 0, e->lock) == 1) {
                    e->phase = 0x65;
                }
                break;
            case 0x65:
                if (e->req_state == 1) {
                    e->phase = 0x64;
                }
                if (e->req_state == 0 && (e->state == 6 || e->state == 2)) {
                    e->act_aligned = 0;
                    e->phase = 0xFD;
                }
                break;
            case 0x6E:
                if (scePadSetMainMode(port, slot, 1, e->lock) == 1) {
                    e->phase = 0x6F;
                }
                break;
            case 0x6F:
                if (e->req_state == 1) {
                    e->phase = 0x6E;
                }
                if (e->req_state == 0 && (e->state == 6 || e->state == 2)) {
                    e->act_aligned = 0;
                    if (scePadInfoPressMode(port, slot) == 1) {
                        e->flags |= 4;
                    }
                    e->phase = 0xFE;
                }
                break;
            case 0x78:
                if (scePadEnterPressMode(port, slot) == 1) {
                    e->phase = 0x79;
                }
                break;
            case 0x79:
                if (e->req_state == 1) {
                    e->phase = 0x78;
                }
                if (e->req_state == 0 && (e->state == 6 || e->state == 2)) {
                    e->phase = 0xFF;
                }
                break;
            case 0x82:
                if (scePadExitPressMode(port, slot) == 1) {
                    e->phase = 0x83;
                }
                break;
            case 0x83:
                if (e->req_state == 1) {
                    e->phase = 0x82;
                }
                if (e->req_state == 0 && (e->state == 6 || e->state == 2)) {
                    e->phase = 0xFE;
                }
                break;
            case 0xC8:
                for (i = 0; i < 6; i++) {
                    act[i] = 0xFF;
                    e->act[i] = 0;
                }
                for (i = 0; i < e->act_count; i++) {
                    act[i] = i;
                }
                if (scePadSetActAlign(port, slot, act) == 1) {
                    e->phase++;
                }
                break;
            case 0xC9:
                if (e->req_state == 1) {
                    e->phase--;
                }
                if (e->req_state == 0) {
                    e->act_aligned = 1;
                    e->phase = e->saved_phase;
                }
                break;
            case 0xFF:
                if (e->req_mode == 2) {
                    e->req_mode = 0xFF;
                }
                if (e->req_mode < 2) {
                    e->phase = 0x82;
                    e->mode = -1;
                    break;
                }
                e->mode = 2;
                if (e->act_aligned || !(e->flags & 2)) {
                    goto read_pad;
                }
                e->saved_phase = e->phase;
                e->phase = 0xC8;
                break;
            case 0xFE:
                if (e->req_mode == 1) {
                    e->req_mode = 0xFF;
                }
                if (e->req_mode == 0) {
                    e->mode = -1;
                    e->phase = 0;
                    break;
                }
                if (e->req_mode == 2) {
                    if (e->flags & 4) {
                        e->phase = 0x78;
                        e->mode = -1;
                        break;
                    }
                }
                e->mode = 1;
                if (e->act_aligned == 0 && (e->flags & 2)) {
                    e->saved_phase = e->phase;
                    e->phase = 0xC8;
                } else {
                    goto read_pad;
                }
                break;
            case 0xFD: {
                /* The signed byte/word copy keeps the request in v1 while
                 * ee-gcc schedules the subtraction in the branch delay slot. */
                s8 requestedMode = e->req_mode;
                s32 mode = requestedMode;

                if (e->req_mode == 0) {
                    e->req_mode = 0xFF;
                } else {
                    requestedMode = mode;
                }
                if ((u8)(e->req_mode - 1) < 2) {
                    e->mode = -1;
                    e->phase = 0;
                    break;
                }
                e->mode = 0;
                if (e->act_aligned == 0 && (e->flags & 2)) {
                    e->saved_phase = e->phase;
                    e->phase = 0xC8;
                    break;
                }
                goto read_pad;
            }
read_pad:
                old = e->rec.buttons;
                r = Pad_Read(e, port, slot);
                if (r != 0) {
                    if (r == -1) {
                        e->phase = 0;
                    }
                    e->rec.pressed = e->rec.buttons & ~old;
                    Pad_StepRepeat(e);
                    if ((e->flags & 2) && e->state == 6) {
                        scePadSetActDirect(port, slot, e->act);
                    }
                }
                break;
            }
        }
    }
}
