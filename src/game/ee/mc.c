#include "game/ee.h"
#include "sdk/libmc.h"
#include "game/data.h"
#include "sdk/string.h"
#include "sdk/sifdev.h"

/* .bss, in address order */
static u32 mc_step_write_checked_bss_004B6380;
static u32 mc_step_write_checked_bss_004B6384;
static s32 mc_step_write_checked_bss_004B6388;
static s32 mc_step_read_checked_bss_004B638C;
static s32 mc_step_read_checked_bss_004B6390;
static s32 mc_step_read_checked_bss_004B6394;
static s32 mc_step_read_checked_bss_004B6398;
static u32 mc_step_write_bss_004B639C;
static s32 mc_step_write_bss_004B63A0;
static s32 mc_step_copy_file_bss_004B63A4;
static s32 mc_step_copy_file_bss_004B63A8;
static s32 mc_step_copy_file_bss_004B63AC;
static s32 mc_step_copy_file_bss_004B63B0;
static s32 mc_step_read_bss_004B63B4;
static McState mc_state_004B63B8;
static s32 mc_step_read_checked_bss_004B6474;
static u8 D_004B6478[0x448];
static sceMcTblGetDir mc_dir_buf_004B68C0[1];

s32 Mc_StepGetInfo(s32 a0, s32 a1, s32 *type, s32 *free, s32 *format, u32 st) {
    s32 v;

    switch (st) {
    case 0:
    case 2:
    case 4:
        if (sceMcGetInfo(a0, a1, type, free, format) != 0) {
            if (st == 4) {
                return -100;
            }
            st += 2;
        } else {
            st += 1;
        }
        break;
    case 1:
    case 3:
        if (sceMcSync(1, 0, &v) != 0) {
            if (v == 0) {
                st += 1;
            } else {
                return v;
            }
        }
        break;
    case 5:
        if (sceMcSync(1, 0, &v) != 0) {
            mc_state_004B63B8.res[a0][a1] = v;
            return v;
        }
        break;
    }
    return st;
}

s32 Mc_GetInfoStatus(s32 n) {
    McState *t = &mc_state_004B63B8;
    s32 i = t->port;
    s32 j = t->slot;
    s32 r;

    if (n >= 0) {
        if (t->format[i][j] == 0) {
            return t->type[i][j] != 3 ? 3 : 1;
        }
        return t->type[i][j] == 3;
    }
    if (n == -1) {
        return t->type[i][j] == 3 ? 1 : 2;
    }
    if (n == -2) {
        return t->type[i][j] == 3 ? 1 : 4;
    }
    if (n < -10 || n == -5) {
        return 1;
    }
    return 100;
}

void Mc_SetErrorStatus(s32 a) {
    if (a >= 0) {
        mc_state_004B63B8.err = 0;
    } else if (a == -2) {
        mc_state_004B63B8.err = 3;
    } else if (a == -3) {
        mc_state_004B63B8.err = 30;
    } else if (a == -4) {
        mc_state_004B63B8.err = 100;
    } else if (a == -5) {
        mc_state_004B63B8.err = 100;
    } else if (a == -7) {
        mc_state_004B63B8.err = 100;
    } else if (a < -10) {
        mc_state_004B63B8.err = 1;
    } else {
        mc_state_004B63B8.err = 100;
    }
}

s32 Mc_StepCheck(void) {
    McState *t = &mc_state_004B63B8;
    s32 step = t->step;
    s32 i = t->port;
    s32 j = t->slot;
    s32 r;
    s32 e;

    switch (step) {
    case 0:
        t->step = 1;
        t->retry = 0;
        break;
    case 1:
        if (sceMcGetInfo(i, j, &mc_state_004B63B8.type[i][j], &mc_state_004B63B8.free[i][j],
                    &mc_state_004B63B8.format[i][j]) != 0) {
            if (t->retry == 2) {
                t->err = 100;
                return -10;
            }
            t->retry++;
            break;
        }
        t->step++;
        break;
    case 2:
        if (sceMcSync(1, 0, &r) == 0) {
            break;
        }
        t->res[i][j] = r;
        if (r < 0) {
            if (t->retry == 2) {
                t->err = Mc_GetInfoStatus(r);
                return -10;
            }
        } else {
            t->cmd = 0;
            e = Mc_GetInfoStatus(r);
            t->err = e;
            return e == 0 ? 1 : -10;
        }
        t->retry++;
        t->step--;
        break;
    default:
        if (sceMcSync(1, 0, &r) == 0) {
            break;
        }
        mc_state_004B63B8.err = 100;
        mc_state_004B63B8.cmd = 0;
        return -10;
    }
    return 0;
}

s32 Mc_StepGetDir(void) {
    McState *t = &mc_state_004B63B8;
    s32 r;
    s32 port = t->port;
    s32 slot = t->slot;

    switch (t->step) {
    case 0:
        t->step = 1;
        t->retry = 0;
        break;
    case 1:
        if (sceMcGetDir(port, slot, t->name, t->size, t->xAC, t->xB0) != 0) {
            if (t->retry == 2) {
                t->cmd = 0;
                t->err = 100;
                return -1;
            }
            t->retry++;
        } else {
            t->step++;
        }
        break;
    case 2:
        if (sceMcSync(1, 0, &r) != 0) {
            if (r >= 0) {
                t->result = r;
                t->err = 0;
                t->cmd = 0;
                return 1;
            }
            if (t->retry == 2) {
                if (r == -2) {
                    t->err = 3;
                } else if (r == -4) {
                    t->err = 100;
                } else {
                    t->err = 100;
                }
                return r;
            }
            t->retry++;
            t->step--;
        }
        break;
    default:
        if (sceMcSync(1, 0, &r) != 0) {
            mc_state_004B63B8.err = 100;
            mc_state_004B63B8.cmd = 0;
            return -1;
        }
        break;
    }
    return 0;
}

const s32 mc_step_write_checked_rodata_001FDE58[0x2] = { 0, 0 };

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
        mc_step_read_checked_bss_004B6474 = 0;
        mc_step_write_checked_bss_004B6384 = 0;
        mc_state_004B63B8.step++;
        mc_state_004B63B8.retry = 0;
        mc_step_write_checked_bss_004B6388 = 0;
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
                    mc_dir_buf_004B68C0[0].FileSizeByte = 0;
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
            mc_dir_buf_004B68C0[0].FileSizeByte = 0;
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
        mc_step_write_checked_bss_004B6380 = mc_state_004B63B8.size + 6;
        k -= 0x3FB;
        if (k > 0) {
            mc_step_write_checked_bss_004B6380 += (k + 0x3FE) / 0x3FF;
        }
        mc_step_write_checked_bss_004B6380 = (mc_step_write_checked_bss_004B6380 + 31) & ~31;
        k = (mc_step_write_checked_bss_004B6380 + 1023) / 1024;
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
                    mc_dir_buf_004B68C0[0].FileSizeByte == 0 ? 0x203 : 3) != 0) {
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
        mc_step_read_checked_bss_004B6474 = result;
        mc_state_004B63B8.retry = 0;
        mc_state_004B63B8.step++;
        break;
    case 12:
        status = sceMcSeek(
                mc_step_read_checked_bss_004B6474, mc_step_write_checked_bss_004B6380 - 0x20, 0);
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
        status = sceMcWrite(mc_step_read_checked_bss_004B6474, D_004B6478, 0x20);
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
        status = sceMcSeek(mc_step_read_checked_bss_004B6474, 0, 0);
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
        if ((u32)mc_state_004B63B8.size >= mc_step_write_checked_bss_004B6384) {
            memset(D_004B6478, 0, 0x420);
            bytes = mc_state_004B63B8.size - mc_step_write_checked_bss_004B6384;
            if (mc_step_write_checked_bss_004B6384 == 0) {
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
                sourceOffset = mc_step_write_checked_bss_004B6384;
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
            if (mc_step_write_checked_bss_004B6384 == 0) {
                if (bytes < 0x3FB) {
                    D_004B6478[used++] = 1;
                    mc_step_write_checked_bss_004B6384 = 1;
                }
            } else if (bytes < 0x3FF) {
                D_004B6478[used++] = 1;
                mc_step_write_checked_bss_004B6384++;
            }
            mc_step_write_checked_bss_004B6384 += bytes;
            if (used & 0x1F) {
                used = (used & ~0x1F) + 0x20;
            }
            mc_step_write_checked_bss_004B6388 = used;
            mc_state_004B63B8.retry = 0;
            mc_state_004B63B8.step++;
        } else {
            mc_state_004B63B8.step = 0x16;
        }
        break;
    case 20:
        status = sceMcWrite(
                mc_step_read_checked_bss_004B6474, D_004B6478, mc_step_write_checked_bss_004B6388);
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
        status = sceMcClose(mc_step_read_checked_bss_004B6474);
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
        if (mc_step_read_checked_bss_004B6474 < 0) {
            goto fail;
        }
        mc_state_004B63B8.retry = 0;
        mc_state_004B63B8.step++;
        break;
    case 101:
        if (sceMcClose(mc_step_read_checked_bss_004B6474) != 0) {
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

s32 Mc_StepReadChecked(void) {
    s32 r;
    s32 v;
    s32 port = mc_state_004B63B8.port;
    s32 slot = mc_state_004B63B8.slot;
    s32 max;
    s32 len;
    s32 i;
    u8 sum;
    s32 d;
    s32 a;
    s32 x;

    switch (mc_state_004B63B8.step) {
    case 0:
        mc_step_read_checked_bss_004B6474 = -1;
        mc_state_004B63B8.step++;
        mc_state_004B63B8.retry = 0;
        mc_step_read_checked_bss_004B638C = 0;
    case 1:
        v = Mc_StepGetInfo(port, slot, &mc_state_004B63B8.type[port][slot],
                &mc_state_004B63B8.free[port][slot], &mc_state_004B63B8.format[port][slot],
                mc_state_004B63B8.status);
        mc_state_004B63B8.status = v;
        if (v > 0) {
            break;
        }
        v = Mc_GetInfoStatus(v);
        mc_state_004B63B8.err = v;
        if (v != 0) {
            mc_state_004B63B8.cmd = 0;
            return -10;
        }
        if (mc_state_004B63B8.type[port][slot] != 2) {
            if (mc_state_004B63B8.type[port][slot] == 3) {
                mc_state_004B63B8.err = 1;
            } else {
                mc_state_004B63B8.err = 1;
            }
            mc_state_004B63B8.cmd = 0;
            return -10;
        }
        mc_state_004B63B8.retry = 0;
        mc_state_004B63B8.step++;
        break;
    case 2:
        if (sceMcOpen(port, slot, mc_state_004B63B8.name, 1) != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.cmd = 0;
                mc_state_004B63B8.err = 0x47;
                return -10;
            }
            mc_state_004B63B8.retry++;
        } else {
            mc_state_004B63B8.step++;
        }
        break;
    case 3:
        if (sceMcSync(1, 0, &r) != 0) {
            if (r < 0) {
                if (mc_state_004B63B8.retry == 2) {
                    Mc_SetErrorStatus(r);
                    if (mc_state_004B63B8.err == 100) {
                        mc_state_004B63B8.err = 0x47;
                    }
                    mc_state_004B63B8.cmd = 0;
                    return r;
                } else {
                    mc_state_004B63B8.retry++;
                    mc_state_004B63B8.step--;
                }
            } else {
                mc_step_read_checked_bss_004B6474 = r;
                mc_state_004B63B8.retry = 0;
                mc_state_004B63B8.step++;
            }
        }
        break;
    case 4:
        v = sceMcRead(mc_step_read_checked_bss_004B6474, &mc_step_read_checked_bss_004B6390, 4);
        if (v != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.err = 0x47;
                mc_state_004B63B8.step = 100;
            } else {
                mc_state_004B63B8.retry++;
            }
        } else {
            mc_state_004B63B8.step++;
        }
        break;
    case 5:
        if (sceMcSync(1, 0, &r) != 0) {
            if (r < 0) {
                if (mc_state_004B63B8.retry == 2) {
                    mc_state_004B63B8.err = 0x47;
                    mc_state_004B63B8.step = 100;
                } else {
                    mc_state_004B63B8.retry++;
                    mc_state_004B63B8.step--;
                }
            } else {
                mc_state_004B63B8.step++;
            }
        }
        break;
    case 6:
        x = mc_step_read_checked_bss_004B6390;
        mc_step_read_checked_bss_004B6398 = x + 6;
        x -= 0x3FB;
        if (x > 0) {
            mc_step_read_checked_bss_004B6398 += (x + 0x3FE) / 0x3FF;
        }
        a = (mc_step_read_checked_bss_004B6398 + 0x1F) & ~0x1F;
        d = mc_step_read_checked_bss_004B6398 - 1;
        mc_state_004B63B8.step++;
        mc_step_read_checked_bss_004B6398 = a;
        mc_step_read_checked_bss_004B6394 = d - a + 0x20;
        mc_state_004B63B8.retry = 0;
        break;
    case 7:
        v = sceMcSeek(
                mc_step_read_checked_bss_004B6474, mc_step_read_checked_bss_004B6398 - 0x20, 0);
        if (v != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.err = 0x47;
                mc_state_004B63B8.step = 100;
            } else {
                mc_state_004B63B8.retry++;
            }
        } else {
            mc_state_004B63B8.step++;
        }
        break;
    case 8:
        if (sceMcSync(1, 0, &r) != 0) {
            if (r < 0) {
                if (mc_state_004B63B8.retry == 2) {
                    mc_state_004B63B8.err = 0x47;
                    mc_state_004B63B8.step = 100;
                } else {
                    mc_state_004B63B8.retry++;
                    mc_state_004B63B8.step--;
                }
            } else {
                mc_state_004B63B8.retry = 0;
                mc_state_004B63B8.step++;
            }
        }
        break;
    case 9:
        v = sceMcRead(mc_step_read_checked_bss_004B6474, D_004B6478, 0x20);
        if (v != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.err = 0x47;
                mc_state_004B63B8.step = 100;
            } else {
                mc_state_004B63B8.retry++;
            }
        } else {
            mc_state_004B63B8.step++;
        }
        break;
    case 10:
        if (sceMcSync(1, 0, &r) != 0) {
            if (r < 0) {
                if (mc_state_004B63B8.retry == 2) {
                    mc_state_004B63B8.err = 0x47;
                    mc_state_004B63B8.step = 100;
                } else {
                    mc_state_004B63B8.retry++;
                    mc_state_004B63B8.step--;
                }
            } else {
                if (D_004B6478[mc_step_read_checked_bss_004B6394] != 1) {
                    mc_state_004B63B8.err = 0x47;
                    mc_state_004B63B8.step = 100;
                } else {
                    mc_state_004B63B8.retry = 0;
                    mc_state_004B63B8.step++;
                }
            }
        }
        break;
    case 11:
        v = sceMcSeek(mc_step_read_checked_bss_004B6474, 4, 0);
        if (v != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.err = 0x47;
                mc_state_004B63B8.step = 100;
            } else {
                mc_state_004B63B8.retry++;
            }
        } else {
            mc_state_004B63B8.step++;
        }
        break;
    case 12:
        if (sceMcSync(1, 0, &r) != 0) {
            if (r < 0) {
                if (mc_state_004B63B8.retry == 2) {
                    mc_state_004B63B8.err = 0x47;
                    mc_state_004B63B8.step = 100;
                } else {
                    mc_state_004B63B8.retry++;
                    mc_state_004B63B8.step--;
                }
            } else {
                mc_state_004B63B8.step++;
                memset(D_004B6478, 0, 0x400);
                mc_state_004B63B8.retry = 0;
            }
        }
        break;
    case 13:
        len = mc_step_read_checked_bss_004B638C == 0 ? 0x3FC : 0x400;
        v = sceMcRead(mc_step_read_checked_bss_004B6474, D_004B6478, len);
        if (v != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.err = 0x47;
                mc_state_004B63B8.step = 100;
            } else {
                mc_state_004B63B8.retry++;
            }
        } else {
            mc_state_004B63B8.step++;
        }
        break;
    case 14:
        if (sceMcSync(1, 0, &r) != 0) {
            if (r < 0) {
                if (mc_state_004B63B8.retry == 2) {
                    if (r == -2) {
                        mc_state_004B63B8.err = 3;
                    } else if (r < -10) {
                        mc_state_004B63B8.err = 1;
                    } else {
                        mc_state_004B63B8.err = 0x47;
                    }
                    mc_state_004B63B8.status = r;
                    mc_state_004B63B8.step = 100;
                } else {
                    mc_state_004B63B8.retry++;
                    mc_state_004B63B8.step--;
                }
            } else {
                max = mc_step_read_checked_bss_004B638C ? 0x3FF : 0x3FB;
                len = mc_step_read_checked_bss_004B6390 - mc_step_read_checked_bss_004B638C;
                if (max < len) {
                    len = max;
                }
                if (len != 0) {
                    sum = 0;
                    for (i = 0; i < len; i++) {
                        sum += ~D_004B6478[i];
                    }
                    if (sum == D_004B6478[len]) {
                        if (mc_state_004B63B8.size < (u32)mc_step_read_checked_bss_004B6390) {
                            len = mc_state_004B63B8.size - mc_step_read_checked_bss_004B638C;
                        } else {
                            len = mc_step_read_checked_bss_004B6390 -
                                  mc_step_read_checked_bss_004B638C;
                        }
                        if (max < len) {
                            len = max;
                        }
                        memcpy((void *)(mc_state_004B63B8.buf + mc_step_read_checked_bss_004B638C),
                                D_004B6478, len);
                        if (len < max) {
                            mc_state_004B63B8.step++;
                            break;
                        }
                    } else {
                        mc_state_004B63B8.status = -399;
                        mc_state_004B63B8.err = 0x47;
                        mc_state_004B63B8.step = 100;
                        break;
                    }
                }
                mc_step_read_checked_bss_004B638C += len;
                mc_state_004B63B8.retry = 0;
                mc_state_004B63B8.step--;
            }
        }
        break;
    case 15:
        mc_state_004B63B8.retry = 0;
        mc_state_004B63B8.step++;
        break;
    case 16:
        if (sceMcClose(mc_step_read_checked_bss_004B6474) != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.cmd = 0;
                mc_state_004B63B8.err = 0x47;
                return -100;
            }
            mc_state_004B63B8.retry++;
        } else {
            mc_state_004B63B8.step++;
        }
        break;
    case 17:
        if (sceMcSync(1, 0, &r) != 0) {
            if (r < 0) {
                if (mc_state_004B63B8.retry == 2) {
                    mc_state_004B63B8.cmd = 0;
                    mc_state_004B63B8.err = 0x47;
                    return r;
                }
                mc_state_004B63B8.retry++;
                mc_state_004B63B8.step--;
            } else {
                mc_state_004B63B8.err = 0x48;
                mc_state_004B63B8.cmd = 0;
                return 1;
            }
        }
        break;
    case 100:
        if (mc_step_read_checked_bss_004B6474 < 0) {
            mc_state_004B63B8.cmd = 0;
            return -100;
        }
        mc_state_004B63B8.retry = 0;
        mc_state_004B63B8.step++;
        break;
    case 101:
        if (sceMcClose(mc_step_read_checked_bss_004B6474) != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.err = 0x47;
                return -1;
            }
            mc_state_004B63B8.retry++;
        } else {
            mc_state_004B63B8.step++;
        }
        break;
    case 102:
        if (sceMcSync(1, 0, &r) != 0) {
            mc_state_004B63B8.cmd = 0;
            return -200;
        }
        break;
    }
    return 0;
}

s32 Mc_StepWrite(void) {
    s32 i = mc_state_004B63B8.port;
    s32 j = mc_state_004B63B8.slot;
    s32 r;
    s32 n;
    s32 k;

    switch (mc_state_004B63B8.step) {
    case 0:
        mc_step_read_checked_bss_004B6474 = 0;
        mc_step_write_bss_004B639C = 0;
        mc_state_004B63B8.step++;
        break;
    case 1: {
        s32 e;
        s32 e2;

        e = Mc_StepGetInfo(i, j, &mc_state_004B63B8.type[i][j], &mc_state_004B63B8.free[i][j],
                &mc_state_004B63B8.format[i][j], mc_state_004B63B8.status);
        mc_state_004B63B8.status = e;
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
        if (mc_state_004B63B8.type[i][j] != 2) {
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
                    mc_dir_buf_004B68C0[0].FileSizeByte = 0;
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
            mc_dir_buf_004B68C0[0].FileSizeByte = 0;
        }
        mc_state_004B63B8.step++;
        break;
    case 5:
        n = ((mc_dir_buf_004B68C0[0].FileSizeByte + 0x3FF) >> 10) + mc_state_004B63B8.free[i][j];
        if (mc_dir_buf_004B68C0[0].FileSizeByte == 0 && n < 3) {
            mc_state_004B63B8.cmd = 0;
            mc_state_004B63B8.err = 0x1F;
            return -6;
        }
        k = 2;
        if (mc_dir_buf_004B68C0[0].FileSizeByte != 0) {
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
                    mc_dir_buf_004B68C0[0].FileSizeByte == 0 ? 0x203 : 3) != 0) {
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
                mc_state_004B63B8.status = -1;
            } else {
                mc_state_004B63B8.retry++;
                mc_state_004B63B8.step--;
            }
            break;
        }
        mc_step_read_checked_bss_004B6474 = r;
        mc_state_004B63B8.step++;
        break;
    case 10:
        mc_step_write_bss_004B63A0 = mc_state_004B63B8.size - mc_step_write_bss_004B639C;
        if (mc_step_write_bss_004B63A0 > 0x400) {
            mc_step_write_bss_004B63A0 = 0x400;
        }
        mc_state_004B63B8.retry = 0;
        mc_state_004B63B8.step++;
        break;
    case 11:
        if (sceMcWrite(mc_step_read_checked_bss_004B6474,
                    mc_state_004B63B8.xB8 + mc_step_write_bss_004B639C,
                    mc_step_write_bss_004B63A0) != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.status = -1;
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
                mc_state_004B63B8.status = -1;
                mc_state_004B63B8.step = 100;
            } else {
                mc_state_004B63B8.retry++;
                mc_state_004B63B8.step--;
            }
            break;
        }
        mc_state_004B63B8.retry = 0;
        mc_step_write_bss_004B639C += r;
        if (mc_step_write_bss_004B639C >= mc_state_004B63B8.size) {
            mc_state_004B63B8.step++;
        } else {
            mc_state_004B63B8.step = 10;
        }
        break;
    case 13:
        if (sceMcClose(mc_step_read_checked_bss_004B6474) != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.status = -1;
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
        if (mc_step_read_checked_bss_004B6474 >= 0) {
            mc_state_004B63B8.retry = 0;
            mc_state_004B63B8.step++;
            break;
        }
        mc_state_004B63B8.err = 0x3D;
        mc_state_004B63B8.cmd = 0;
        return -999;
    case 101:
        if (sceMcClose(mc_step_read_checked_bss_004B6474) != 0) {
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
        mc_step_read_checked_bss_004B6474 = 0;
        mc_step_copy_file_bss_004B63AC = 0;
        mc_step_copy_file_bss_004B63B0 = 0;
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
                    mc_dir_buf_004B68C0[0].FileSizeByte = 0;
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
            mc_dir_buf_004B68C0[0].FileSizeByte = 0;
        }
        mc_state_004B63B8.step++;
        break;
    case 5:
        n = (mc_dir_buf_004B68C0[0].FileSizeByte + 0x3FF) / 1024 + mc_state_004B63B8.free[i][j];
        if (mc_dir_buf_004B68C0[0].FileSizeByte == 0 && n < 3) {
            mc_state_004B63B8.cmd = 0;
            mc_state_004B63B8.err = 0x1F;
            return -6;
        }
        strcpy(buf, mc_state_004B63B8.xA4);
        fd = sceOpen(buf, 1);
        mc_step_copy_file_bss_004B63A4 = fd;
        if (fd < 0) {
            mc_state_004B63B8.cmd = 0;
            mc_state_004B63B8.err = 0x3D;
            return fd;
        }
        if (mc_state_004B63B8.xAC != 0) {
            mc_step_copy_file_bss_004B63AC = mc_state_004B63B8.xAC;
        } else {
            mc_step_copy_file_bss_004B63AC = sceLseek(fd, 0, 2);
            sceLseek(mc_step_copy_file_bss_004B63A4, 0, 0);
        }
        k = mc_dir_buf_004B68C0[0].FileSizeByte != 0 ? 0 : 2;
        if (n - k < (mc_step_copy_file_bss_004B63AC + 0x3FF) / 1024) {
            mc_state_004B63B8.err = 0x3D;
            mc_state_004B63B8.cmd = 0;
            return -0x65;
        }
        mc_state_004B63B8.step = 8;
        mc_state_004B63B8.retry = 0;
        break;
    case 8:
        if (sceMcOpen(i, j, mc_state_004B63B8.name,
                    mc_dir_buf_004B68C0[0].FileSizeByte == 0 ? 0x203 : 3) != 0) {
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
        mc_step_read_checked_bss_004B6474 = r;
        mc_state_004B63B8.step++;
        break;
    case 10:
        if ((mc_step_copy_file_bss_004B63A8 =
                            sceRead(mc_step_copy_file_bss_004B63A4, D_004B6478, 0x400)) <= 0) {
            mc_state_004B63B8.step = 13;
            break;
        }
        mc_state_004B63B8.retry = 0;
        mc_state_004B63B8.step++;
        break;
    case 11:
        w = sceMcWrite(
                mc_step_read_checked_bss_004B6474, D_004B6478, mc_step_copy_file_bss_004B63A8);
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
        mc_step_copy_file_bss_004B63B0 += mc_step_copy_file_bss_004B63A8;
        if (mc_step_copy_file_bss_004B63B0 < mc_step_copy_file_bss_004B63AC) {
            mc_state_004B63B8.step -= 2;
            break;
        }
        mc_state_004B63B8.step++;
        break;
    case 13:
        sceClose(mc_step_copy_file_bss_004B63A4);
        mc_state_004B63B8.step++;
        break;
    case 14:
        w = sceMcClose(mc_step_read_checked_bss_004B6474);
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
        if (mc_step_copy_file_bss_004B63A4 != 0) {
            sceClose(mc_step_copy_file_bss_004B63A4);
        }
        if (mc_step_read_checked_bss_004B6474 < 0) {
            mc_state_004B63B8.err = 0x3D;
            mc_state_004B63B8.cmd = 0;
            return -999;
        }
        mc_state_004B63B8.retry = 0;
        break;
    case 101:
        if (sceMcClose(mc_step_read_checked_bss_004B6474) != 0) {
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

s32 Mc_StepRead(void) {
    s32 step = mc_state_004B63B8.step;
    s32 j = mc_state_004B63B8.slot;
    s32 i = mc_state_004B63B8.port;
    s32 r;
    s32 e;

    switch (step) {
    case 0:
        mc_step_read_checked_bss_004B6474 = 0;
        mc_step_read_bss_004B63B4 = 0;
        mc_state_004B63B8.step++;
        mc_state_004B63B8.retry = 0;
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
        if (mc_state_004B63B8.type[i][j] != 2) {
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
                mc_state_004B63B8.status = -1;
                mc_state_004B63B8.cmd = 0;
                return r;
            }
            mc_state_004B63B8.retry++;
            mc_state_004B63B8.step--;
            break;
        }
        mc_step_read_checked_bss_004B6474 = r;
        mc_state_004B63B8.step++;
        break;
    case 4:
        memset(D_004B6478, 0, 0x400);
        mc_state_004B63B8.retry = 0;
        mc_state_004B63B8.step++;
        break;
    case 5:
        if (sceMcRead(mc_step_read_checked_bss_004B6474, D_004B6478, 0x400) != 0) {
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
                mc_state_004B63B8.status = r;
                mc_state_004B63B8.step = 100;
                break;
            }
            mc_state_004B63B8.retry++;
            mc_state_004B63B8.step--;
            break;
        }
        mc_state_004B63B8.retry = 0;
        if (mc_state_004B63B8.size < mc_step_read_bss_004B63B4 + r) {
            r = mc_state_004B63B8.size - mc_step_read_bss_004B63B4;
            memcpy(mc_state_004B63B8.buf + mc_step_read_bss_004B63B4, D_004B6478, r);
            mc_state_004B63B8.step--;
            break;
        }
        memcpy(mc_state_004B63B8.buf + mc_step_read_bss_004B63B4, D_004B6478, r);
        mc_step_read_bss_004B63B4 += r;
        mc_state_004B63B8.step++;
        break;
    case 7:
        mc_state_004B63B8.retry = 0;
        mc_state_004B63B8.step++;
        break;
    case 8:
        if (sceMcClose(mc_step_read_checked_bss_004B6474) != 0) {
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
        if (mc_step_read_checked_bss_004B6474 < 0) {
            mc_state_004B63B8.err = 0x47;
            mc_state_004B63B8.cmd = 0;
            return mc_state_004B63B8.status;
        }
        mc_state_004B63B8.retry = 0;
        mc_state_004B63B8.step++;
        break;
    case 101:
        if (sceMcClose(mc_step_read_checked_bss_004B6474) != 0) {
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

s32 Mc_StepFormat(void) {
    McState *p = &mc_state_004B63B8;
    s32 a = p->port;
    s32 b = p->slot;
    s32 res;

    switch (p->step) {
    case 0:
        p->step = 1;
        p->retry = 0;
        break;
    case 1:
        if (sceMcFormat(a, b) != 0) {
            if (p->retry == 2) {
                p->err = 0x32;
                return -10;
            }
            p->retry++;
        } else {
            p->step++;
        }
        break;
    case 2:
        if (sceMcSync(1, 0, &res) != 0) {
            if (res == 0) {
                p->cmd = 0;
                p->err = 0x34;
                return 1;
            }
            if (p->retry == 2) {
                p->cmd = 0;
                p->err = 0x32;
                return res;
            }
            p->retry++;
            p->step--;
        }
        break;
    default:
        return 0;
    }
    return 0;
}

s32 Mc_StepChdir(void) {
    s32 r;
    s32 port = mc_state_004B63B8.port;
    s32 slot = mc_state_004B63B8.slot;

    switch (mc_state_004B63B8.step) {
    case 0:
        mc_state_004B63B8.step = 1;
        mc_state_004B63B8.retry = 0;
        break;
    case 1:
        if (sceMcChdir(port, slot, mc_state_004B63B8.name, mc_state_004B63B8.xA4) != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.err = 100;
                return -10;
            }
            mc_state_004B63B8.retry++;
        } else {
            mc_state_004B63B8.step++;
        }
        break;
    case 2:
        if (sceMcSync(1, 0, &r) == 0) {
            break;
        }
        if (r == 0) {
            mc_state_004B63B8.cmd = 0;
            mc_state_004B63B8.err = 0;
            return 1;
        }
        if (mc_state_004B63B8.retry == 2) {
            mc_state_004B63B8.cmd = 0;
            if (r == -2) {
                mc_state_004B63B8.err = 3;
            } else {
                mc_state_004B63B8.err = 100;
            }
            return r;
        }
        mc_state_004B63B8.retry++;
        mc_state_004B63B8.step--;
        break;
    }
    return 0;
}

s32 Mc_StepMkdir(void) {
    McState *m = &mc_state_004B63B8;
    s32 res;
    s32 a = m->port;
    s32 b = m->slot;

    switch (m->step) {
    case 0:
        m->step = 1;
        m->retry = 0;
        break;
    case 1:
        if (sceMcMkdir(a, b, m->name) != 0) {
            if (m->retry == 2) {
                m->err = 100;
                return -10;
            }
            m->retry++;
        } else {
            m->step++;
        }
        break;
    case 2:
        if (sceMcSync(1, 0, &res) != 0) {
            if (res == 0) {
                m->err = 0;
                m->cmd = 0;
                return 1;
            }
            if (m->retry == 2) {
                m->cmd = 0;
                m->err = 100;
                return res;
            }
            m->retry++;
            m->step--;
        }
        break;
    }
    return 0;
}

s32 Mc_StepFindFile(void) {
    McState *m;
    s32 st;
    s32 res;
    s32 x, y;

    m = &mc_state_004B63B8;
    st = m->step;
    x = m->port;
    y = m->slot;
    switch (st) {
    case 0:
        m->step = 1;
        m->retry = 0;
        break;
    case 1:
        if (sceMcGetDir(x, y, m->name, 0, 1, mc_dir_buf_004B68C0) != 0) {
            if (m->retry == 2) {
                m->cmd = 0;
                m->err = 100;
                return -1;
            }
            m->retry++;
            break;
        }
        m->step++;
        break;
    case 2:
        if (sceMcSync(1, 0, &res) == 0) {
            break;
        }
        if (res < 0) {
            if (m->retry == 2) {
                if (res == -2) {
                    m->err = 3;
                } else if (res == -4) {
                    m->err = 100;
                } else {
                    m->err = 100;
                }
                return res;
            }
            m->retry++;
            m->step--;
            break;
        }
        if (res > 0) {
            m->err = 0x2E;
        }
        if (res == 0) {
            m->err = 0x2D;
        }
        m->cmd = 0;
        return 1;
    default:
        return 0;
    }
    return 0;
}

s32 Mc_StartFormat(u32 a, u32 b) {
    if (mc_state_004B63B8.cmd != 0) {
        return 1;
    }
    if (a >= 3) {
        return -1;
    }
    if (b >= 5) {
        return -1;
    }
    mc_state_004B63B8.slot = b;
    mc_state_004B63B8.port = a;
    mc_state_004B63B8.step = 0;
    mc_state_004B63B8.cmd = 3;
    return 0;
}

s32 Mc_StartRead(u32 a, u32 b, const void *c, s32 d, s32 e, const void *f) {
    if (mc_state_004B63B8.cmd != 0) {
        return 1;
    }
    if (a >= 3) {
        return -1;
    }
    if (b >= 5) {
        return -1;
    }
    mc_state_004B63B8.xB0 = f;
    mc_state_004B63B8.port = a;
    mc_state_004B63B8.slot = b;
    mc_state_004B63B8.name = c;
    mc_state_004B63B8.size = d;
    mc_state_004B63B8.cmd = 4;
    mc_state_004B63B8.xAC = e;
    mc_state_004B63B8.step = 0;
    return 0;
}

s32 Mc_StartWriteChecked(s32 a_in, s32 b_in, char *c_in, s32 d, u32 e_in) {
    u32 a = (u32)a_in;
    u32 b = (u32)b_in;
    s32 c = (s32)c_in;
    s32 e = (s32)e_in;

    if (mc_state_004B63B8.cmd != 0) {
        return 1;
    }
    if (a >= 3) {
        return -1;
    }
    if (b >= 5) {
        return -1;
    }
    mc_state_004B63B8.cmd = 5;
    mc_state_004B63B8.step = 0;
    mc_state_004B63B8.status = 0;
    mc_state_004B63B8.port = a;
    mc_state_004B63B8.slot = b;
    mc_state_004B63B8.name = c;
    mc_state_004B63B8.xB8 = d;
    mc_state_004B63B8.size = e;
    mc_state_004B63B8.err = 0x3C;
    return 0;
}

s32 Mc_StartReadChecked(u32 a, u32 b, s32 c, s32 d, s32 e) {
    if (mc_state_004B63B8.cmd != 0) {
        return 1;
    }
    if (a >= 3) {
        return -1;
    }
    if (b >= 5) {
        return -1;
    }
    mc_state_004B63B8.cmd = 6;
    mc_state_004B63B8.status = 0;
    mc_state_004B63B8.step = 0;
    mc_state_004B63B8.port = a;
    mc_state_004B63B8.slot = b;
    mc_state_004B63B8.name = c;
    mc_state_004B63B8.buf = d;
    mc_state_004B63B8.size = e;
    mc_state_004B63B8.err = 0x46;
    return 0;
}

s32 Mc_StartWrite(s32 a_in, s32 b_in, char *c_in, void *d_in, u32 e_in) {
    u32 a = (u32)a_in;
    u32 b = (u32)b_in;
    s32 c = (s32)c_in;
    s32 d = (s32)d_in;
    s32 e = (s32)e_in;

    if (mc_state_004B63B8.cmd != 0) {
        return 1;
    }
    if (a >= 3) {
        return -1;
    }
    if (b >= 5) {
        return -1;
    }
    mc_state_004B63B8.cmd = 7;
    mc_state_004B63B8.status = 0;
    mc_state_004B63B8.step = 0;
    mc_state_004B63B8.port = a;
    mc_state_004B63B8.slot = b;
    mc_state_004B63B8.name = c;
    mc_state_004B63B8.xB8 = d;
    mc_state_004B63B8.size = e;
    mc_state_004B63B8.err = 0x3C;
    return 0;
}

s32 Mc_StartCopyFile(u32 a, u32 b, s32 c, s32 d, s32 e) {
    if (mc_state_004B63B8.cmd != 0) {
        return 1;
    }
    if (a >= 3) {
        return -1;
    }
    if (b >= 5) {
        return -1;
    }
    mc_state_004B63B8.cmd = 8;
    mc_state_004B63B8.status = 0;
    mc_state_004B63B8.step = 0;
    mc_state_004B63B8.port = a;
    mc_state_004B63B8.slot = b;
    mc_state_004B63B8.name = c;
    mc_state_004B63B8.xA4 = d;
    mc_state_004B63B8.xAC = e;
    mc_state_004B63B8.err = 0x3C;
    return 0;
}

s32 Mc_StartReadB(u32 a, u32 b, s32 c, s32 d, s32 e) {
    if (mc_state_004B63B8.cmd != 0) {
        return 1;
    }
    if (a >= 3) {
        return -1;
    }
    if (b >= 5) {
        return -1;
    }
    mc_state_004B63B8.cmd = 0xC;
    mc_state_004B63B8.status = 0;
    mc_state_004B63B8.step = 0;
    mc_state_004B63B8.port = a;
    mc_state_004B63B8.slot = b;
    mc_state_004B63B8.name = c;
    mc_state_004B63B8.buf = d;
    mc_state_004B63B8.size = e;
    mc_state_004B63B8.err = 0x46;
    return 0;
}

s32 Mc_StartCheck(u32 a, u32 b) {
    if (mc_state_004B63B8.cmd != 0) {
        return 1;
    }
    if (a >= 3) {
        return -1;
    }
    if (b >= 5) {
        return -1;
    }
    mc_state_004B63B8.port = a;
    mc_state_004B63B8.slot = b;
    mc_state_004B63B8.step = 0;
    mc_state_004B63B8.cmd = 9;
    mc_state_004B63B8.err = 0x33;
    return 0;
}

s32 Mc_StartGetDir(u32 a, u32 b, s32 c, s32 d) {
    if (mc_state_004B63B8.cmd != 0) {
        return 1;
    }
    if (a >= 3) {
        return -1;
    }
    if (b >= 5) {
        return -1;
    }
    mc_state_004B63B8.xA4 = d;
    mc_state_004B63B8.port = a;
    mc_state_004B63B8.slot = b;
    mc_state_004B63B8.name = c;
    mc_state_004B63B8.cmd = 10;
    mc_state_004B63B8.step = 0;
    return 0;
}

s32 Mc_StartChdir(u32 a, u32 b, char *c) {
    if (mc_state_004B63B8.cmd != 0) {
        return 1;
    }
    if (a >= 3) {
        return -1;
    }
    if (b >= 5) {
        return -1;
    }
    mc_state_004B63B8.name = c;
    mc_state_004B63B8.slot = b;
    mc_state_004B63B8.port = a;
    mc_state_004B63B8.step = 0;
    mc_state_004B63B8.cmd = 0xB;
    return 0;
}

s32 Mc_StartMkdir(u32 a, u32 b, s32 c) {
    if (mc_state_004B63B8.cmd != 0) {
        return 1;
    }
    if (a >= 3) {
        return -1;
    }
    if (b >= 5) {
        return -1;
    }
    mc_state_004B63B8.name = c;
    mc_state_004B63B8.slot = b;
    mc_state_004B63B8.port = a;
    mc_state_004B63B8.step = 0;
    mc_state_004B63B8.cmd = 0xD;
    return 0;
}

s32 Mc_Update(void) {
    s32 r = -1;
    s32 s;

    switch (mc_state_004B63B8.cmd) {
    case 3:
        r = Mc_StepCheck();
        break;
    case 4:
        r = Mc_StepGetDir();
        break;
    case 5:
        r = Mc_StepWriteChecked();
        break;
    case 6:
        r = Mc_StepReadChecked();
        break;
    case 7:
        r = Mc_StepWrite();
        break;
    case 8:
        r = Mc_StepCopyFile();
        break;
    case 9:
        r = Mc_StepFormat();
        break;
    case 10:
        r = Mc_StepChdir();
        break;
    case 11:
        r = Mc_StepMkdir();
        break;
    case 12:
        r = Mc_StepRead();
        break;
    case 13:
        r = Mc_StepFindFile();
        break;
    case 0:
        return 0;
    case 1:
    case 2:
        r = -1;
        break;
    }
    if (r < 0) {
        r = -mc_state_004B63B8.cmd;
        mc_state_004B63B8.step = 0;
        mc_state_004B63B8.cmd = 0;
        s = -100;
        if (r != 0) {
            s = r;
        }
        return s;
    }
    if (r > 0) {
        mc_state_004B63B8.cmd = 0;
        mc_state_004B63B8.step = 0;
        return 0;
    }
    return mc_state_004B63B8.cmd;
}

s32 Mc_GetCardStatus(s32 a, s32 b) {
    s32 s;
    s32 r;
    s32 n;

    s = mc_state_004B63B8.type[a][b];
    if (s == 1) {
        mc_state_004B63B8.err = 1;
        return -1;
    }
    r = mc_state_004B63B8.res[a][b];
    if (r < -2) {
        mc_state_004B63B8.err = 1;
        return -2;
    }
    if (s != 2 && s != 3) {
        mc_state_004B63B8.err = 1;
        return -5;
    }
    n = -r;
    if (s == 3) {
        switch (n) {
        case 3:
            mc_state_004B63B8.err = 0x14;
            break;
        case 4:
            mc_state_004B63B8.err = 0x16;
            break;
        case 5:
            mc_state_004B63B8.err = 0x15;
            break;
        default:
            mc_state_004B63B8.err = 1;
            break;
        }
    } else {
        switch (n) {
        case 0:
            mc_state_004B63B8.err = 0;
            break;
        case 1:
            mc_state_004B63B8.err = 2;
            break;
        case 2:
            mc_state_004B63B8.err = 3;
            break;
        default:
            mc_state_004B63B8.err = 1;
            break;
        }
    }
    if (mc_state_004B63B8.err == 1) {
        return -6;
    }
    return n;
}

s32 Mc_Init(void) {
    s32 r = sceMcInit();
    s32 i;

    if (r == 0) {
        mc_state_004B63B8.cmd = 0;
        mc_state_004B63B8.step = 0;
        for (i = 0; i < 4; i++) {
            mc_state_004B63B8.res[0][i] = 0;
            mc_state_004B63B8.res[1][i] = 0;
        }
    }
    return r;
}

int Mc_GetCardTypeRaw(int a, int b) {
    return mc_state_004B63B8.res[a][b];
}

s32 Mc_GetFreeClusters(s32 i, s32 j) {
    s32 r;

    if (mc_state_004B63B8.free[i][j] == 0 && mc_state_004B63B8.type[i][j] == 0) {
        mc_state_004B63B8.err = 1;
        return -1;
    }
    r = mc_state_004B63B8.free[i][j] - 2;
    if (r <= 0) {
        r = 0;
        mc_state_004B63B8.err = 30;
    }
    mc_state_004B63B8.err = 0;
    return r;
}

int Mc_GetFormatRaw(int a, int b) {
    return mc_state_004B63B8.type[a][b];
}

s32 Mc_GetResult(void) {
    return mc_state_004B63B8.result;
}

s32 Mc_GetState(void) {
    return mc_state_004B63B8.err;
}

s32 Mc_CheckRoom(s32 i, s32 j, u32 k) {
    s32 v = mc_state_004B63B8.free[i][j] - 2;

    if (v <= 0) {
        mc_state_004B63B8.err = 30;
        return -1;
    }
    if ((u32)v < k) {
        mc_state_004B63B8.err = 31;
        return -2;
    }
    return k;
}

const s32 pad_get_connected_rodata_001FE6B8[0x2] = { 0, 0 };
