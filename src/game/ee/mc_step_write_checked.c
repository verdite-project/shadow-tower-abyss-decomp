#include "game/ee.h"
#include "../../sce/libmc/libmc.h"

extern sceMcTblGetDir gMcDirBuf_004B68C0[];
#ifndef NONMATCHING
extern u32 gMcStepWriteCheckedBss_004B6380[];
extern u32 gMcStepWriteCheckedBss_004B6384[];
extern s32 gMcStepWriteCheckedBss_004B6388[];
#else
/* data twins (src/game/data/pad_get_connected_bss_004B5DD0.c): gMcStepWriteCheckedBss_004B6380 */
static u32 gMcStepWriteCheckedBss_004B6380[0x1];
/* data twins (src/game/data/pad_get_connected_bss_004B5DD0.c): gMcStepWriteCheckedBss_004B6384 */
static u32 gMcStepWriteCheckedBss_004B6384[0x1];
/* data twins (src/game/data/pad_get_connected_bss_004B5DD0.c): gMcStepWriteCheckedBss_004B6388 */
static s32 gMcStepWriteCheckedBss_004B6388[0x1];
#endif
extern s32 gMcStepWriteCheckedBss_004B68D0[];

s32 Mc_StepGetInfo_3_001D3BF0(s32, s32, s32 *, s32 *, s32 *, s32);
void *memcpy(void *, const void *, u32);
void *memset(void *, s32, u32);

#define t (&gMcState_004B63B8)

s32 Mc_StepWriteChecked_3_001D4170(void)
{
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
    s32 port = t->port;
    s32 slot = t->slot;

    switch (t->step) {
    case 0:
        gMcStepReadCheckedBss_004B6474[0] = 0;
        gMcStepWriteCheckedBss_004B6384[0] = 0;
        t->step++;
        t->retry = 0;
        gMcStepWriteCheckedBss_004B6388[0] = 0;
        break;
    case 1:
        t->x90 = Mc_StepGetInfo_3_001D3BF0(port, slot, &t->type[port * 4 + slot], &t->free[port * 4 + slot], &t->format[port * 4 + slot], t->x90);
        if (t->x90 > 0) break;
        t->err = Mc_GetInfoStatus_2_001D3CE0(t->x90);
        if (t->err != 0) {
            t->cmd = 0;
            return -1;
        }
        t->step++;
        break;
    case 2:
        if (t->type[port * 4 + slot] != 2) {
            /* Both unsupported card types use the same error, as in Mc_StepReadChecked. */
            if (t->type[port * 4 + slot] == 3) {
                t->err = 1;
            } else {
                t->err = 1;
            }
            t->cmd = 0;
            return -4;
        }
        t->retry = 0;
        t->step++;
        break;
    case 3:
        if (sceMcGetDir(port, slot, (char *)t->name, 0, 1, gMcDirBuf_004B68C0) != 0) {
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
    case 4:
        if (sceMcSync(1, 0, &result) == 0) break;
        if (result < 0) {
            if (t->retry == 2) {
                if (result == -2) t->err = 3;
                else if (result == -4) {
                    gMcStepWriteCheckedBss_004B68D0[0] = 0;
                    t->step++;
                    break;
                } else t->err = 100;
                return result;
            }
            t->retry++;
            t->step--;
            break;
        }
        if (result == 0) gMcStepWriteCheckedBss_004B68D0[0] = 0;
        t->step++;
        break;
case 5: {
        u32 fileSize;
        s32 reservedClusters;

        k = t->size;
        fileSize = gMcDirBuf_004B68C0[0].FileSizeByte;
        freeClusters = ((fileSize + 0x3FF) >> 10) + t->free[port * 4 + slot];
        if (fileSize == 0 && freeClusters < 3) {
            t->err = 0x1F;
            t->cmd = 0;
            return -6;
        }
        /* First block: 4-byte length and 1,019 data bytes. Each later
         * block holds 1,023 data bytes and another checksum byte. */
        gMcStepWriteCheckedBss_004B6380[0] = t->size + 6;
        k -= 0x3FB;
        if (k > 0) {
            gMcStepWriteCheckedBss_004B6380[0] += (k + 0x3FE) / 0x3FF;
        }
        gMcStepWriteCheckedBss_004B6380[0] = (gMcStepWriteCheckedBss_004B6380[0] + 31) & ~31;
        k = (gMcStepWriteCheckedBss_004B6380[0] + 1023) / 1024;
        reservedClusters = gMcDirBuf_004B68C0[0].FileSizeByte ? 0 : 2;
        if (k > freeClusters - reservedClusters) {
            t->cmd = 0;
            t->err = 0x1F;
            return -6;
        }
        t->step = 9;
        break;
    }
    case 9:
        t->retry = 0;
        t->step++;
    case 10:
        if (sceMcOpen(port, slot, (char *)t->name, gMcStepWriteCheckedBss_004B68D0[0] == 0 ? 0x203 : 3) != 0) {
            if (t->retry == 2) {
                t->cmd = 0;
                t->err = 0x3D;
                return -10;
            }
            t->retry++;
        } else {
            t->step++;
        }
        break;
    case 11:
        if (sceMcSync(1, 0, &result) == 0) break;
        if (result < 0) {
            if (t->retry == 2) {
                Mc_SetErrorStatus_4_001D3DA8(result);
                if (t->err == 100) t->err = 0x3D;
                t->cmd = 0;
                return -5;
            }
            t->retry++;
            t->step--;
            break;
        }
        gMcStepReadCheckedBss_004B6474[0] = result;
        t->retry = 0;
        t->step++;
        break;
    case 12:
        status = sceMcSeek(gMcStepReadCheckedBss_004B6474[0], gMcStepWriteCheckedBss_004B6380[0] - 0x20, 0);
        if (status != 0) {
            if (t->retry == 2) {
                t->err = 0x3D;
                t->step = 100;
            } else {
                t->retry++;
            }
        } else {
            t->step++;
        }
        break;
    case 13:
        if (sceMcSync(1, 0, &result) == 0) break;
        if (result < 0) {
            if (t->retry == 2) {
                t->err = 0x3D;
                t->step = 100;
                break;
            }
            t->retry++;
            t->step--;
            break;
        }
        t->step++;
        break;
    case 14:
        t->retry = 0;
        memset(D_004B6478, 0, 0x20);
        t->step++;
    case 15:
        status = sceMcWrite(gMcStepReadCheckedBss_004B6474[0], D_004B6478, 0x20);
        if (status != 0) {
            if (t->retry == 2) {
                t->err = 0x3D;
                t->step = 100;
            } else {
                t->retry++;
            }
        } else {
            t->step++;
        }
        break;
    case 16:
        if (sceMcSync(1, 0, &result) == 0) break;
        if (result < 0) {
            if (t->retry != 2 && result != -8) {
                t->retry++;
                t->step--;
            } else {
                t->err = 0x3D;
                t->step = 100;
            }
            break;
        }
        t->retry = 0;
        t->step++;
        break;
    case 17:
        status = sceMcSeek(gMcStepReadCheckedBss_004B6474[0], 0, 0);
        if (status != 0) {
            if (t->retry == 2) {
                t->err = 0x3D;
                t->step = 100;
            } else {
                t->retry++;
            }
        } else {
            t->step++;
        }
        break;
    case 18:
        if (sceMcSync(1, 0, &result) == 0) break;
        if (result < 0) {
            if (t->retry == 2) {
                t->err = 0x3D;
                t->step = 100;
                break;
            }
            t->retry++;
            t->step--;
            break;
        }
        t->step++;
        break;
    case 19:
        if ((u32)t->size >= gMcStepWriteCheckedBss_004B6384[0]) {
            memset(D_004B6478, 0, 0x420);
            bytes = t->size - gMcStepWriteCheckedBss_004B6384[0];
            if (gMcStepWriteCheckedBss_004B6384[0] == 0) {
                *(u32 *)D_004B6478 = t->size;
                if (bytes > 0x3FA) bytes = 0x3FB;
                dataStart = 4;
            } else {
                dataStart = 0;
                if (bytes > 0x3FE) bytes = 0x3FF;
            }
            used = bytes + dataStart;
            checksum = 0;
            if (bytes != 0) {
                sourceOffset = gMcStepWriteCheckedBss_004B6384[0];
                source = (u8 *)t->xB8;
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
            if (gMcStepWriteCheckedBss_004B6384[0] == 0) {
                if (bytes < 0x3FB) {
                    D_004B6478[used++] = 1;
                    gMcStepWriteCheckedBss_004B6384[0] = 1;
                }
            } else if (bytes < 0x3FF) {
                D_004B6478[used++] = 1;
                gMcStepWriteCheckedBss_004B6384[0]++;
            }
            gMcStepWriteCheckedBss_004B6384[0] += bytes;
            if (used & 0x1F) used = (used & ~0x1F) + 0x20;
            gMcStepWriteCheckedBss_004B6388[0] = used;
            t->retry = 0;
            t->step++;
        } else {
            t->step = 0x16;
        }
        break;
    case 20:
        status = sceMcWrite(gMcStepReadCheckedBss_004B6474[0], D_004B6478, gMcStepWriteCheckedBss_004B6388[0]);
        if (status != 0) {
            if (t->retry == 2) {
                t->err = 0x3D;
                t->step = 100;
            } else {
                t->retry++;
            }
        } else {
            t->step++;
        }
        break;
    case 21:
        if (sceMcSync(1, 0, &result) == 0) break;
        if (result < 0) {
            if (t->retry != 2 && result != -8) {
                t->retry++;
                t->step--;
            } else {
                t->err = 0x3D;
                t->step = 100;
            }
            break;
        }
        t->step = 0x13;
        t->retry = 0;
        break;
    case 22:
        status = sceMcClose(gMcStepReadCheckedBss_004B6474[0]);
        if (status != 0) {
            if (t->retry == 2) {
                t->err = 0x3D;
                t->step = 100;
            } else {
                t->retry++;
            }
        } else {
            t->step++;
        }
        break;
    case 23:
        if (sceMcSync(1, 0, &result) == 0) break;
        t->cmd = 0;
        if (result < 0) {
            if (t->retry == 2) {
                t->err = 0x3D;
                return -8;
            }
            t->retry++;
            t->step--;
            break;
        }
        t->err = 0x3E;
        return 1;
    case 100:
        if (sceMcSync(1, 0, &result) == 0) break;
        if (gMcStepReadCheckedBss_004B6474[0] < 0) goto fail;
        t->retry = 0;
        t->step++;
        break;
    case 101:
        if (sceMcClose(gMcStepReadCheckedBss_004B6474[0]) != 0) {
            if (t->retry == 2) {
                t->cmd = 0;
                t->err = 0x3D;
                return -999;
            }
            t->retry++;
        } else {
            t->step++;
        }
        break;
    case 102:
        if (sceMcSync(1, 0, &result) == 0) break;
    fail:
        status = t->x90;
        t->err = 0x3D;
        t->cmd = 0;
        if (status >= 0) status = -999;
        return status;
    }
    return 0;
}

#ifdef NONMATCHING
#pragma explicit_zero_data on
/* data group (src/game/data/pad_get_connected_bss_004B5DD0.c): gMcDirBuf_004B68C0__grp: gMcDirBuf_004B68C0@0x0, gMcStepWriteCheckedBss_004B68D0@0x10 */
u8 gMcDirBuf_004B68C0__grp[0x40] __attribute__((aligned(16)));
/* data group (src/game/data/mc_step_get_dir_rodata.c): D_001FDE58__grp: gMcStepWriteCheckedRodata_001FDE58@0x0 */
int D_001FDE58__grp[0x2] __attribute__((aligned(8))) = { 0, 0 };
#endif
