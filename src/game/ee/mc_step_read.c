#include "game/ee.h"
#include "sdk/string.h"
#include "sdk/libmc.h"

extern s32 mc_step_read_bss_004B63B4[];

s32 Mc_StepRead(void) {
    s32 step = mc_state_004B63B8.step;
    s32 j = mc_state_004B63B8.slot;
    s32 i = mc_state_004B63B8.port;
    s32 r;
    s32 e;

    switch (step) {
    case 0:
        mc_step_read_checked_bss_004B6474[0] = 0;
        mc_step_read_bss_004B63B4[0] = 0;
        mc_state_004B63B8.step++;
        mc_state_004B63B8.retry = 0;
    case 1:
        mc_state_004B63B8.x90 = Mc_StepGetInfo(i, j, &mc_state_004B63B8.type[i * 4 + j],
                &mc_state_004B63B8.free[i * 4 + j], &mc_state_004B63B8.format[i * 4 + j],
                mc_state_004B63B8.x90);
        if (mc_state_004B63B8.x90 > 0) {
            break;
        }
        e = Mc_GetInfoStatus(mc_state_004B63B8.x90);
        mc_state_004B63B8.err = e;
        if (e != 0) {
            mc_state_004B63B8.cmd = 0;
            return -10;
        }
        if (mc_state_004B63B8.type[i * 4 + j] != 2) {
            mc_state_004B63B8.step = 100;
            break;
        }
        mc_state_004B63B8.step++;
        break;
    case 2:
        if (sceMcOpen(i, j, mc_state_004B63B8.name, 1) != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.step = 100;
                break;
            }
            mc_state_004B63B8.retry++;
            break;
        }
        mc_state_004B63B8.step++;
        break;
    case 3:
        if (sceMcSync(1, 0, &r) == 0) {
            break;
        }
        if (r < 0) {
            if (mc_state_004B63B8.retry == 2) {
                Mc_SetErrorStatus(r);
                if (mc_state_004B63B8.err == 100) {
                    mc_state_004B63B8.err = 0x47;
                }
                mc_state_004B63B8.step = 100;
                mc_state_004B63B8.x90 = -1;
                mc_state_004B63B8.cmd = 0;
                return r;
            }
            mc_state_004B63B8.retry++;
            mc_state_004B63B8.step--;
            break;
        }
        mc_step_read_checked_bss_004B6474[0] = r;
        mc_state_004B63B8.step++;
        break;
    case 4:
        memset(D_004B6478, 0, 0x400);
        mc_state_004B63B8.retry = 0;
        mc_state_004B63B8.step++;
        break;
    case 5:
        if (sceMcRead(mc_step_read_checked_bss_004B6474[0], D_004B6478, 0x400) != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.step = 100;
                break;
            }
            mc_state_004B63B8.retry++;
            break;
        }
        mc_state_004B63B8.step++;
        break;
    case 6:
        if (sceMcSync(1, 0, &r) == 0) {
            break;
        }
        if (r < 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.x90 = r;
                mc_state_004B63B8.step = 100;
                break;
            }
            mc_state_004B63B8.retry++;
            mc_state_004B63B8.step--;
            break;
        }
        mc_state_004B63B8.retry = 0;
        if (mc_state_004B63B8.size < mc_step_read_bss_004B63B4[0] + r) {
            r = mc_state_004B63B8.size - mc_step_read_bss_004B63B4[0];
            memcpy(mc_state_004B63B8.buf + mc_step_read_bss_004B63B4[0], D_004B6478, r);
            mc_state_004B63B8.step--;
            break;
        }
        memcpy(mc_state_004B63B8.buf + mc_step_read_bss_004B63B4[0], D_004B6478, r);
        mc_step_read_bss_004B63B4[0] += r;
        mc_state_004B63B8.step++;
        break;
    case 7:
        mc_state_004B63B8.retry = 0;
        mc_state_004B63B8.step++;
        break;
    case 8:
        if (sceMcClose(mc_step_read_checked_bss_004B6474[0]) != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.cmd = 0;
                mc_state_004B63B8.err = 0x47;
                return -1;
            }
            mc_state_004B63B8.retry++;
            break;
        }
        mc_state_004B63B8.step++;
        break;
    case 9:
        if (sceMcSync(1, 0, &r) == 0) {
            break;
        }
        mc_state_004B63B8.cmd = 0;
        if (r < 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.err = 0x47;
                return r;
            }
            mc_state_004B63B8.retry++;
            mc_state_004B63B8.step--;
            break;
        }
        mc_state_004B63B8.err = 0x48;
        return 1;
    case 100:
        if (mc_step_read_checked_bss_004B6474[0] < 0) {
            mc_state_004B63B8.err = 0x47;
            mc_state_004B63B8.cmd = 0;
            return mc_state_004B63B8.x90;
        }
        mc_state_004B63B8.retry = 0;
        mc_state_004B63B8.step++;
        break;
    case 101:
        if (sceMcClose(mc_step_read_checked_bss_004B6474[0]) != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.cmd = 0;
                mc_state_004B63B8.err = 0x47;
            }
            mc_state_004B63B8.retry++;
            break;
        }
        mc_state_004B63B8.step++;
        break;
    case 102:
        if (sceMcSync(1, 0, &r) == 0) {
            break;
        }
        mc_state_004B63B8.err = 0x47;
        mc_state_004B63B8.cmd = 0;
        return -100;
    }
    return 0;
}
