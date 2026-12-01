#include "game/data.h"
#include "game/ee.h"
#include "sdk/libmc.h"

typedef struct {
    u8 pad[0x10];
    u32 fsize;
} Tbl;

extern Tbl mc_dir_buf_004B68C0[];

s32 sceMcGetDir(s32, s32, s32, s32, s32, Tbl *);

s32 Mc_StepWrite(void) {
    s32 i = mc_state_004B63B8.port;
    s32 j = mc_state_004B63B8.slot;
    s32 r;
    s32 n;
    s32 k;

    switch (mc_state_004B63B8.step) {
    case 0:
        mc_step_read_checked_bss_004B6474[0] = 0;
        mc_step_write_bss_004B639C[0] = 0;
        mc_state_004B63B8.step++;
        break;
    case 1: {
        s32 e;
        s32 e2;

        e = Mc_StepGetInfo(i, j, &mc_state_004B63B8.type[i * 4 + j],
                &mc_state_004B63B8.free[i * 4 + j], &mc_state_004B63B8.format[i * 4 + j],
                mc_state_004B63B8.x90);
        mc_state_004B63B8.x90 = e;
        if (e > 0) {
            break;
        }
        e2 = Mc_GetInfoStatus(e);
        mc_state_004B63B8.err = e2;
        if (e2 != 0) {
            if (e2 == 100) {
                mc_state_004B63B8.err = 0x3D;
            }
            mc_state_004B63B8.cmd = 0;
            return -10;
        }
        mc_state_004B63B8.step++;
        break;
    }
    case 2:
        if (mc_state_004B63B8.type[i * 4 + j] != 2) {
            mc_state_004B63B8.cmd = 0;
            mc_state_004B63B8.err = 0x3D;
            return -4;
        }
        mc_state_004B63B8.retry = 0;
        mc_state_004B63B8.step++;
        break;
    case 3:
        if (sceMcGetDir(i, j, mc_state_004B63B8.name, 0, 1, mc_dir_buf_004B68C0) != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.cmd = 0;
                mc_state_004B63B8.err = 100;
                return -1;
            }
            mc_state_004B63B8.retry++;
        } else {
            mc_state_004B63B8.step++;
        }
        break;
    case 4:
        if (sceMcSync(1, 0, &r) == 0) {
            break;
        }
        if (r < 0) {
            if (mc_state_004B63B8.retry == 2) {
                if (r == -2) {
                    mc_state_004B63B8.err = 3;
                } else if (r == -4) {
                    mc_step_write_checked_bss_004B68D0[0] = 0;
                    mc_state_004B63B8.step++;
                    break;
                } else {
                    mc_state_004B63B8.err = 100;
                }
                return r;
            }
            mc_state_004B63B8.retry++;
            mc_state_004B63B8.step--;
            break;
        }
        if (r == 0) {
            mc_step_write_checked_bss_004B68D0[0] = 0;
        }
        mc_state_004B63B8.step++;
        break;
    case 5:
        n = ((mc_dir_buf_004B68C0[0].fsize + 0x3FF) >> 10) + mc_state_004B63B8.free[i * 4 + j];
        if (mc_dir_buf_004B68C0[0].fsize == 0 && n < 3) {
            mc_state_004B63B8.cmd = 0;
            mc_state_004B63B8.err = 0x1F;
            return -6;
        }
        k = 2;
        if (mc_dir_buf_004B68C0[0].fsize != 0) {
            k = 0;
        }
        if ((u32)(n - k) < (mc_state_004B63B8.size + 0x3FF) >> 10) {
            mc_state_004B63B8.cmd = 0;
            mc_state_004B63B8.err = 0x3D;
            return -0x65;
        }
        mc_state_004B63B8.retry = 0;
        mc_state_004B63B8.step = 8;
        break;
    case 8:
        if (sceMcOpen(i, j, mc_state_004B63B8.name,
                    mc_step_write_checked_bss_004B68D0[0] == 0 ? 0x203 : 3) != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.cmd = 0;
                mc_state_004B63B8.err = 0x3D;
                return -11;
            }
            mc_state_004B63B8.retry++;
        } else {
            mc_state_004B63B8.step++;
        }
        break;
    case 9:
        if (sceMcSync(1, 0, &r) == 0) {
            break;
        }
        if (r < 0) {
            if (mc_state_004B63B8.retry == 2) {
                Mc_SetErrorStatus(r);
                if (mc_state_004B63B8.err == 100) {
                    mc_state_004B63B8.err = 0x3D;
                }
                mc_state_004B63B8.step = 100;
                mc_state_004B63B8.x90 = -1;
            } else {
                mc_state_004B63B8.retry++;
                mc_state_004B63B8.step--;
            }
            break;
        }
        mc_step_read_checked_bss_004B6474[0] = r;
        mc_state_004B63B8.step++;
        break;
    case 10:
        mc_step_write_bss_004B63A0[0] = mc_state_004B63B8.size - mc_step_write_bss_004B639C[0];
        if (mc_step_write_bss_004B63A0[0] > 0x400) {
            mc_step_write_bss_004B63A0[0] = 0x400;
        }
        mc_state_004B63B8.retry = 0;
        mc_state_004B63B8.step++;
        break;
    case 11:
        if (sceMcWrite(mc_step_read_checked_bss_004B6474[0],
                    mc_state_004B63B8.xB8 + mc_step_write_bss_004B639C[0],
                    mc_step_write_bss_004B63A0[0]) != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.x90 = -1;
                mc_state_004B63B8.step = 100;
            } else {
                mc_state_004B63B8.retry++;
            }
        } else {
            mc_state_004B63B8.step++;
        }
        break;
    case 12:
        if (sceMcSync(1, 0, &r) == 0) {
            break;
        }
        if (r < 0) {
            if (mc_state_004B63B8.retry == 2 || r == -8) {
                mc_state_004B63B8.x90 = -1;
                mc_state_004B63B8.step = 100;
            } else {
                mc_state_004B63B8.retry++;
                mc_state_004B63B8.step--;
            }
            break;
        }
        mc_state_004B63B8.retry = 0;
        mc_step_write_bss_004B639C[0] += r;
        if (mc_step_write_bss_004B639C[0] >= mc_state_004B63B8.size) {
            mc_state_004B63B8.step++;
        } else {
            mc_state_004B63B8.step = 10;
        }
        break;
    case 13:
        if (sceMcClose(mc_step_read_checked_bss_004B6474[0]) != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.x90 = -1;
                mc_state_004B63B8.step = 100;
            } else {
                mc_state_004B63B8.retry++;
            }
        } else {
            mc_state_004B63B8.step++;
        }
        break;
    case 14:
        if (sceMcSync(1, 0, &r) == 0) {
            break;
        }
        mc_state_004B63B8.cmd = 0;
        if (r < 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.err = 0x3D;
                return r;
            }
            mc_state_004B63B8.retry++;
            mc_state_004B63B8.step--;
            break;
        }
        mc_state_004B63B8.err = 0x3E;
        return 1;
    case 100:
        if (mc_step_read_checked_bss_004B6474[0] >= 0) {
            mc_state_004B63B8.retry = 0;
            mc_state_004B63B8.step++;
            break;
        }
        mc_state_004B63B8.err = 0x3D;
        mc_state_004B63B8.cmd = 0;
        return -999;
    case 101:
        if (sceMcClose(mc_step_read_checked_bss_004B6474[0]) != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.cmd = 0;
                mc_state_004B63B8.err = 0x3D;
                return -999;
            }
            mc_state_004B63B8.retry++;
        } else {
            mc_state_004B63B8.step++;
        }
        break;
    case 102:
        if (sceMcSync(1, 0, &r) == 0) {
            break;
        }
        mc_state_004B63B8.err = 0x3D;
        mc_state_004B63B8.cmd = 0;
        return -999;
    }
    return 0;
}
