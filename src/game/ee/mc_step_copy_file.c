#include "game/data.h"
#include "game/ee.h"
#include "sdk/string.h"
#include "sdk/sifdev.h"
#include "sdk/libmc.h"

typedef struct {
    u8 p[0x10];
    u32 x10;
} DE;

extern DE mc_dir_buf_004B68C0[];

s32 sceMcGetDir(s32, s32, s32, s32, s32, DE *);

s32 Mc_StepCopyFile(void) {
    s32 step = mc_state_004B63B8.step;
    s32 j = mc_state_004B63B8.slot;
    s32 i = mc_state_004B63B8.port;
    s8 buf[0x40];
    s32 r;
    s32 e;
    s32 n;
    s32 fd;
    s32 w;
    s32 k;

    switch (step) {
    case 0:
        mc_step_read_checked_bss_004B6474[0] = 0;
        mc_step_copy_file_bss_004B63AC[0] = 0;
        mc_step_copy_file_bss_004B63B0[0] = 0;
        mc_state_004B63B8.step++;
        mc_state_004B63B8.retry = 0;
        break;
    case 1:
        mc_state_004B63B8.status =
                Mc_StepGetInfo(i, j, &mc_state_004B63B8.type[i][j], &mc_state_004B63B8.free[i][j],
                        &mc_state_004B63B8.format[i][j], mc_state_004B63B8.status);
        if (mc_state_004B63B8.status > 0) {
            break;
        }
        e = Mc_GetInfoStatus(mc_state_004B63B8.status);
        mc_state_004B63B8.err = e;
        if (e != 0) {
            mc_state_004B63B8.cmd = 0;
            return -10;
        }
        mc_state_004B63B8.step++;
        break;
    case 2:
        if (mc_state_004B63B8.type[i][j] != 2) {
            mc_state_004B63B8.cmd = 0;
            mc_state_004B63B8.err = 0x3D;
            return -4;
        }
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
            break;
        }
        mc_state_004B63B8.step++;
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
        n = (mc_dir_buf_004B68C0[0].x10 + 0x3FF) / 1024 + mc_state_004B63B8.free[i][j];
        if (mc_dir_buf_004B68C0[0].x10 == 0 && n < 3) {
            mc_state_004B63B8.cmd = 0;
            mc_state_004B63B8.err = 0x1F;
            return -6;
        }
        strcpy(buf, mc_state_004B63B8.xA4);
        fd = sceOpen(buf, 1);
        mc_step_copy_file_bss_004B63A4[0] = fd;
        if (fd < 0) {
            mc_state_004B63B8.cmd = 0;
            mc_state_004B63B8.err = 0x3D;
            return fd;
        }
        if (mc_state_004B63B8.xAC != 0) {
            mc_step_copy_file_bss_004B63AC[0] = mc_state_004B63B8.xAC;
        } else {
            mc_step_copy_file_bss_004B63AC[0] = sceLseek(fd, 0, 2);
            sceLseek(mc_step_copy_file_bss_004B63A4[0], 0, 0);
        }
        k = mc_dir_buf_004B68C0[0].x10 != 0 ? 0 : 2;
        if (n - k < (mc_step_copy_file_bss_004B63AC[0] + 0x3FF) / 1024) {
            mc_state_004B63B8.err = 0x3D;
            mc_state_004B63B8.cmd = 0;
            return -0x65;
        }
        mc_state_004B63B8.step = 8;
        mc_state_004B63B8.retry = 0;
        break;
    case 8:
        if (sceMcOpen(i, j, mc_state_004B63B8.name,
                    mc_step_write_checked_bss_004B68D0[0] == 0 ? 0x203 : 3) != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.cmd = 0;
                mc_state_004B63B8.err = 0x3D;
                return -0xB;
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
        if (r < 0) {
            if (mc_state_004B63B8.retry == 2) {
                Mc_SetErrorStatus(r);
                if (mc_state_004B63B8.err == 100) {
                    mc_state_004B63B8.err = 0x3D;
                }
                mc_state_004B63B8.step = 100;
                mc_state_004B63B8.status = -1;
                break;
            }
            mc_state_004B63B8.retry++;
            mc_state_004B63B8.step--;
            break;
        }
        mc_step_read_checked_bss_004B6474[0] = r;
        mc_state_004B63B8.step++;
        break;
    case 10:
        if ((mc_step_copy_file_bss_004B63A8[0] =
                            sceRead(mc_step_copy_file_bss_004B63A4[0], D_004B6478, 0x400)) <= 0) {
            mc_state_004B63B8.step = 13;
            break;
        }
        mc_state_004B63B8.retry = 0;
        mc_state_004B63B8.step++;
        break;
    case 11:
        w = sceMcWrite(mc_step_read_checked_bss_004B6474[0], D_004B6478,
                mc_step_copy_file_bss_004B63A8[0]);
        if (w != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.status = -1;
                mc_state_004B63B8.step = 100;
                break;
            }
            mc_state_004B63B8.retry++;
            break;
        }
        mc_state_004B63B8.step++;
        break;
    case 12:
        if (sceMcSync(1, 0, &r) == 0) {
            break;
        }
        if (r < 0) {
            if (mc_state_004B63B8.retry != 2 && r != -8) {
                mc_state_004B63B8.retry++;
                mc_state_004B63B8.step--;
                break;
            }
            mc_state_004B63B8.status = -1;
            mc_state_004B63B8.step = 100;
            break;
        }
        mc_state_004B63B8.retry = 0;
        mc_step_copy_file_bss_004B63B0[0] += mc_step_copy_file_bss_004B63A8[0];
        if (mc_step_copy_file_bss_004B63B0[0] < mc_step_copy_file_bss_004B63AC[0]) {
            mc_state_004B63B8.step -= 2;
            break;
        }
        mc_state_004B63B8.step++;
        break;
    case 13:
        sceClose(mc_step_copy_file_bss_004B63A4[0]);
        mc_state_004B63B8.step++;
        break;
    case 14:
        w = sceMcClose(mc_step_read_checked_bss_004B6474[0]);
        if (w != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.status = -1;
                mc_state_004B63B8.step = 100;
                break;
            }
            mc_state_004B63B8.retry++;
            break;
        }
        mc_state_004B63B8.step++;
        break;
    case 15:
        if (sceMcSync(1, 0, &r) == 0) {
            break;
        }
        if (r < 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.cmd = 0;
                mc_state_004B63B8.err = 0x3D;
                return r;
            }
            mc_state_004B63B8.retry++;
            mc_state_004B63B8.step--;
            break;
        }
        mc_state_004B63B8.err = 0x3E;
        mc_state_004B63B8.cmd = 0;
        return 1;
    case 100:
        if (mc_step_copy_file_bss_004B63A4[0] != 0) {
            sceClose(mc_step_copy_file_bss_004B63A4[0]);
        }
        if (mc_step_read_checked_bss_004B6474[0] < 0) {
            mc_state_004B63B8.err = 0x3D;
            mc_state_004B63B8.cmd = 0;
            return -999;
        }
        mc_state_004B63B8.retry = 0;
        break;
    case 101:
        if (sceMcClose(mc_step_read_checked_bss_004B6474[0]) != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.cmd = 0;
                mc_state_004B63B8.err = 0x3D;
                return -999;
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
        mc_state_004B63B8.err = 0x3D;
        mc_state_004B63B8.cmd = 0;
        return -999;
    }
    return 0;
}
