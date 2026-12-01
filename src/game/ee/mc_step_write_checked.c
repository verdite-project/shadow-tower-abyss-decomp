#include "game/ee.h"
#include "../../sce/libmc/libmc.h"
#include "game/data.h"
#include "sdk/string.h"

extern sceMcTblGetDir mc_dir_buf_004B68C0[];

s32 Mc_StepWriteChecked(void) {
    u8 *source;
    u32 sourceOffset;
    s32 result;
    s32 status;
    s32 freeClusters;
    s32 bytes;
    s32 dataStart;
    s32 used;
    u8 checksum;
    u8 *data;
    u8 *cursor;
    s32 k;
    s32 count;
    s32 port = mc_state_004B63B8.port;
    s32 slot = mc_state_004B63B8.slot;

    switch (mc_state_004B63B8.step) {
    case 0:
        mc_step_read_checked_bss_004B6474[0] = 0;
        mc_step_write_checked_bss_004B6384[0] = 0;
        mc_state_004B63B8.step++;
        mc_state_004B63B8.retry = 0;
        mc_step_write_checked_bss_004B6388[0] = 0;
        break;
    case 1:
        mc_state_004B63B8.status = Mc_StepGetInfo(port, slot, &mc_state_004B63B8.type[port][slot],
                &mc_state_004B63B8.free[port][slot], &mc_state_004B63B8.format[port][slot],
                mc_state_004B63B8.status);
        if (mc_state_004B63B8.status > 0) {
            break;
        }
        mc_state_004B63B8.err = Mc_GetInfoStatus(mc_state_004B63B8.status);
        if (mc_state_004B63B8.err != 0) {
            mc_state_004B63B8.cmd = 0;
            return -1;
        }
        mc_state_004B63B8.step++;
        break;
    case 2:
        if (mc_state_004B63B8.type[port][slot] != 2) {
            /* Both unsupported card types use the same error, as in Mc_StepReadChecked. */
            if (mc_state_004B63B8.type[port][slot] == 3) {
                mc_state_004B63B8.err = 1;
            } else {
                mc_state_004B63B8.err = 1;
            }
            mc_state_004B63B8.cmd = 0;
            return -4;
        }
        mc_state_004B63B8.retry = 0;
        mc_state_004B63B8.step++;
        break;
    case 3:
        if (sceMcGetDir(port, slot, (char *)mc_state_004B63B8.name, 0, 1, mc_dir_buf_004B68C0) !=
                0) {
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
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }
        if (result < 0) {
            if (mc_state_004B63B8.retry == 2) {
                if (result == -2) {
                    mc_state_004B63B8.err = 3;
                } else if (result == -4) {
                    mc_step_write_checked_bss_004B68D0[0] = 0;
                    mc_state_004B63B8.step++;
                    break;
                } else {
                    mc_state_004B63B8.err = 100;
                }
                return result;
            }
            mc_state_004B63B8.retry++;
            mc_state_004B63B8.step--;
            break;
        }
        if (result == 0) {
            mc_step_write_checked_bss_004B68D0[0] = 0;
        }
        mc_state_004B63B8.step++;
        break;
    case 5: {
        u32 fileSize;
        s32 reservedClusters;

        k = mc_state_004B63B8.size;
        fileSize = mc_dir_buf_004B68C0[0].FileSizeByte;
        freeClusters = ((fileSize + 0x3FF) >> 10) + mc_state_004B63B8.free[port][slot];
        if (fileSize == 0 && freeClusters < 3) {
            mc_state_004B63B8.err = 0x1F;
            mc_state_004B63B8.cmd = 0;
            return -6;
        }
        /* First block: 4-byte length and 1,019 data bytes. Each later
         * block holds 1,023 data bytes and another checksum byte. */
        mc_step_write_checked_bss_004B6380[0] = mc_state_004B63B8.size + 6;
        k -= 0x3FB;
        if (k > 0) {
            mc_step_write_checked_bss_004B6380[0] += (k + 0x3FE) / 0x3FF;
        }
        mc_step_write_checked_bss_004B6380[0] = (mc_step_write_checked_bss_004B6380[0] + 31) & ~31;
        k = (mc_step_write_checked_bss_004B6380[0] + 1023) / 1024;
        reservedClusters = mc_dir_buf_004B68C0[0].FileSizeByte ? 0 : 2;
        if (k > freeClusters - reservedClusters) {
            mc_state_004B63B8.cmd = 0;
            mc_state_004B63B8.err = 0x1F;
            return -6;
        }
        mc_state_004B63B8.step = 9;
        break;
    }
    case 9:
        mc_state_004B63B8.retry = 0;
        mc_state_004B63B8.step++;
    case 10:
        if (sceMcOpen(port, slot, (char *)mc_state_004B63B8.name,
                    mc_step_write_checked_bss_004B68D0[0] == 0 ? 0x203 : 3) != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.cmd = 0;
                mc_state_004B63B8.err = 0x3D;
                return -10;
            }
            mc_state_004B63B8.retry++;
        } else {
            mc_state_004B63B8.step++;
        }
        break;
    case 11:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }
        if (result < 0) {
            if (mc_state_004B63B8.retry == 2) {
                Mc_SetErrorStatus(result);
                if (mc_state_004B63B8.err == 100) {
                    mc_state_004B63B8.err = 0x3D;
                }
                mc_state_004B63B8.cmd = 0;
                return -5;
            }
            mc_state_004B63B8.retry++;
            mc_state_004B63B8.step--;
            break;
        }
        mc_step_read_checked_bss_004B6474[0] = result;
        mc_state_004B63B8.retry = 0;
        mc_state_004B63B8.step++;
        break;
    case 12:
        status = sceMcSeek(mc_step_read_checked_bss_004B6474[0],
                mc_step_write_checked_bss_004B6380[0] - 0x20, 0);
        if (status != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.err = 0x3D;
                mc_state_004B63B8.step = 100;
            } else {
                mc_state_004B63B8.retry++;
            }
        } else {
            mc_state_004B63B8.step++;
        }
        break;
    case 13:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }
        if (result < 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.err = 0x3D;
                mc_state_004B63B8.step = 100;
                break;
            }
            mc_state_004B63B8.retry++;
            mc_state_004B63B8.step--;
            break;
        }
        mc_state_004B63B8.step++;
        break;
    case 14:
        mc_state_004B63B8.retry = 0;
        memset(D_004B6478, 0, 0x20);
        mc_state_004B63B8.step++;
    case 15:
        status = sceMcWrite(mc_step_read_checked_bss_004B6474[0], D_004B6478, 0x20);
        if (status != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.err = 0x3D;
                mc_state_004B63B8.step = 100;
            } else {
                mc_state_004B63B8.retry++;
            }
        } else {
            mc_state_004B63B8.step++;
        }
        break;
    case 16:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }
        if (result < 0) {
            if (mc_state_004B63B8.retry != 2 && result != -8) {
                mc_state_004B63B8.retry++;
                mc_state_004B63B8.step--;
            } else {
                mc_state_004B63B8.err = 0x3D;
                mc_state_004B63B8.step = 100;
            }
            break;
        }
        mc_state_004B63B8.retry = 0;
        mc_state_004B63B8.step++;
        break;
    case 17:
        status = sceMcSeek(mc_step_read_checked_bss_004B6474[0], 0, 0);
        if (status != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.err = 0x3D;
                mc_state_004B63B8.step = 100;
            } else {
                mc_state_004B63B8.retry++;
            }
        } else {
            mc_state_004B63B8.step++;
        }
        break;
    case 18:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }
        if (result < 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.err = 0x3D;
                mc_state_004B63B8.step = 100;
                break;
            }
            mc_state_004B63B8.retry++;
            mc_state_004B63B8.step--;
            break;
        }
        mc_state_004B63B8.step++;
        break;
    case 19:
        if ((u32)mc_state_004B63B8.size >= mc_step_write_checked_bss_004B6384[0]) {
            memset(D_004B6478, 0, 0x420);
            bytes = mc_state_004B63B8.size - mc_step_write_checked_bss_004B6384[0];
            if (mc_step_write_checked_bss_004B6384[0] == 0) {
                *(u32 *)D_004B6478 = mc_state_004B63B8.size;
                if (bytes > 0x3FA) {
                    bytes = 0x3FB;
                }
                dataStart = 4;
            } else {
                dataStart = 0;
                if (bytes > 0x3FE) {
                    bytes = 0x3FF;
                }
            }
            used = bytes + dataStart;
            checksum = 0;
            if (bytes != 0) {
                sourceOffset = mc_step_write_checked_bss_004B6384[0];
                source = (u8 *)mc_state_004B63B8.xB8;
                data = D_004B6478 + dataStart;
                memcpy(data, source + sourceOffset, bytes);
                if (bytes > 0) {
                    cursor = data;
                    count = bytes;
                    do {
                        checksum += ~*cursor;
                        cursor++;
                        count--;
                    } while (count != 0);
                }
                D_004B6478[used++] = checksum;
            }
            if (mc_step_write_checked_bss_004B6384[0] == 0) {
                if (bytes < 0x3FB) {
                    D_004B6478[used++] = 1;
                    mc_step_write_checked_bss_004B6384[0] = 1;
                }
            } else if (bytes < 0x3FF) {
                D_004B6478[used++] = 1;
                mc_step_write_checked_bss_004B6384[0]++;
            }
            mc_step_write_checked_bss_004B6384[0] += bytes;
            if (used & 0x1F) {
                used = (used & ~0x1F) + 0x20;
            }
            mc_step_write_checked_bss_004B6388[0] = used;
            mc_state_004B63B8.retry = 0;
            mc_state_004B63B8.step++;
        } else {
            mc_state_004B63B8.step = 0x16;
        }
        break;
    case 20:
        status = sceMcWrite(mc_step_read_checked_bss_004B6474[0], D_004B6478,
                mc_step_write_checked_bss_004B6388[0]);
        if (status != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.err = 0x3D;
                mc_state_004B63B8.step = 100;
            } else {
                mc_state_004B63B8.retry++;
            }
        } else {
            mc_state_004B63B8.step++;
        }
        break;
    case 21:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }
        if (result < 0) {
            if (mc_state_004B63B8.retry != 2 && result != -8) {
                mc_state_004B63B8.retry++;
                mc_state_004B63B8.step--;
            } else {
                mc_state_004B63B8.err = 0x3D;
                mc_state_004B63B8.step = 100;
            }
            break;
        }
        mc_state_004B63B8.step = 0x13;
        mc_state_004B63B8.retry = 0;
        break;
    case 22:
        status = sceMcClose(mc_step_read_checked_bss_004B6474[0]);
        if (status != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.err = 0x3D;
                mc_state_004B63B8.step = 100;
            } else {
                mc_state_004B63B8.retry++;
            }
        } else {
            mc_state_004B63B8.step++;
        }
        break;
    case 23:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }
        mc_state_004B63B8.cmd = 0;
        if (result < 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.err = 0x3D;
                return -8;
            }
            mc_state_004B63B8.retry++;
            mc_state_004B63B8.step--;
            break;
        }
        mc_state_004B63B8.err = 0x3E;
        return 1;
    case 100:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }
        if (mc_step_read_checked_bss_004B6474[0] < 0) {
            goto fail;
        }
        mc_state_004B63B8.retry = 0;
        mc_state_004B63B8.step++;
        break;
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
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }
fail:
        status = mc_state_004B63B8.status;
        mc_state_004B63B8.err = 0x3D;
        mc_state_004B63B8.cmd = 0;
        if (status >= 0) {
            status = -999;
        }
        return status;
    }
    return 0;
}
