#include "game/ee.h"
#include "game/data.h"
#include "sdk/string.h"
#include "sdk/libmc.h"

s32 sceMcSeek(s32, s32, s32);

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
        mc_step_read_checked_bss_004B6474[0] = -1;
        mc_state_004B63B8.step++;
        mc_state_004B63B8.retry = 0;
        mc_step_read_checked_bss_004B638C[0] = 0;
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
                mc_step_read_checked_bss_004B6474[0] = r;
                mc_state_004B63B8.retry = 0;
                mc_state_004B63B8.step++;
            }
        }
        break;
    case 4:
        v = sceMcRead(mc_step_read_checked_bss_004B6474[0], mc_step_read_checked_bss_004B6390, 4);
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
        x = mc_step_read_checked_bss_004B6390[0];
        mc_step_read_checked_bss_004B6398[0] = x + 6;
        x -= 0x3FB;
        if (x > 0) {
            mc_step_read_checked_bss_004B6398[0] += (x + 0x3FE) / 0x3FF;
        }
        a = (mc_step_read_checked_bss_004B6398[0] + 0x1F) & ~0x1F;
        d = mc_step_read_checked_bss_004B6398[0] - 1;
        mc_state_004B63B8.step++;
        mc_step_read_checked_bss_004B6398[0] = a;
        mc_step_read_checked_bss_004B6394[0] = d - a + 0x20;
        mc_state_004B63B8.retry = 0;
        break;
    case 7:
        v = sceMcSeek(mc_step_read_checked_bss_004B6474[0],
                mc_step_read_checked_bss_004B6398[0] - 0x20, 0);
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
        v = sceMcRead(mc_step_read_checked_bss_004B6474[0], D_004B6478, 0x20);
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
                if (D_004B6478[mc_step_read_checked_bss_004B6394[0]] != 1) {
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
        v = sceMcSeek(mc_step_read_checked_bss_004B6474[0], 4, 0);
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
        len = mc_step_read_checked_bss_004B638C[0] == 0 ? 0x3FC : 0x400;
        v = sceMcRead(mc_step_read_checked_bss_004B6474[0], D_004B6478, len);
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
                max = mc_step_read_checked_bss_004B638C[0] ? 0x3FF : 0x3FB;
                len = mc_step_read_checked_bss_004B6390[0] - mc_step_read_checked_bss_004B638C[0];
                if (max < len) {
                    len = max;
                }
                if (len != 0) {
                    sum = 0;
                    for (i = 0; i < len; i++) {
                        sum += ~D_004B6478[i];
                    }
                    if (sum == D_004B6478[len]) {
                        if (mc_state_004B63B8.size < (u32)mc_step_read_checked_bss_004B6390[0]) {
                            len = mc_state_004B63B8.size - mc_step_read_checked_bss_004B638C[0];
                        } else {
                            len = mc_step_read_checked_bss_004B6390[0] -
                                  mc_step_read_checked_bss_004B638C[0];
                        }
                        if (max < len) {
                            len = max;
                        }
                        memcpy((void *)(mc_state_004B63B8.buf +
                                        mc_step_read_checked_bss_004B638C[0]),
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
                mc_step_read_checked_bss_004B638C[0] += len;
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
        if (sceMcClose(mc_step_read_checked_bss_004B6474[0]) != 0) {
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
        if (mc_step_read_checked_bss_004B6474[0] < 0) {
            mc_state_004B63B8.cmd = 0;
            return -100;
        }
        mc_state_004B63B8.retry = 0;
        mc_state_004B63B8.step++;
        break;
    case 101:
        if (sceMcClose(mc_step_read_checked_bss_004B6474[0]) != 0) {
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
