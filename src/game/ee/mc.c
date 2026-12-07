#include "game/ee.h"
#include "sdk/libmc.h"
#include "sdk/string.h"
#include "sdk/sifdev.h"

/* Declared in address order (ee-gcc keeps it). */
static u32 mc_write_file_size;
static u32 mc_write_pos;
static s32 mc_write_block_len;
static s32 mc_read_pos;
static s32 mc_read_size;
static s32 mc_read_end_index;
static s32 mc_read_file_size;
static u32 mc_write_raw_pos;
static s32 mc_write_raw_len;
static s32 mc_copy_host_fd;
static s32 mc_copy_chunk_len;
static s32 mc_copy_total;
static s32 mc_copy_done;
static s32 mc_read_raw_pos;
static McState mc_state;
static s32 mc_fd;
static u8 mc_block_buf[1096];
static sceMcTblGetDir mc_file_entry[1];

s32 Mc_PollGetInfo(s32 port, s32 slot, s32 *type, s32 *free, s32 *format, u32 step) {
    s32 result;

    switch (step) {
    case 0:
    case 2:
    case 4:
        if (sceMcGetInfo(port, slot, type, free, format) != 0) {
            if (step == 4) {
                return -100;
            }

            step += 2;
        } else {
            step += 1;
        }

        break;
    case 1:
    case 3:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result == 0) {
                step += 1;
            } else {
                return result;
            }
        }

        break;
    case 5:
        if (sceMcSync(1, 0, &result) != 0) {
            mc_state.res[port][slot] = result;

            return result;
        }

        break;
    }

    return step;
}

s32 Mc_GetInfoStatus(s32 result) {
    McState *mc = &mc_state;
    s32 port = mc->port;
    s32 slot = mc->slot;
    s32 unused;

    if (result >= 0) {
        if (mc->format[port][slot] == 0) {
            return mc->type[port][slot] != MC_CARD_POCKETSTATION ? 3 : 1;
        }

        return mc->type[port][slot] == MC_CARD_POCKETSTATION;
    }

    if (result == -1) {
        return mc->type[port][slot] == MC_CARD_POCKETSTATION ? 1 : 2;
    }

    if (result == -2) {
        return mc->type[port][slot] == MC_CARD_POCKETSTATION ? 1 : 4;
    }

    if (result < -10 || result == -5) {
        return 1;
    }

    return 100;
}

void Mc_SetErrorStatus(s32 result) {
    if (result >= 0) {
        mc_state.err = 0;
    } else if (result == -2) {
        mc_state.err = 3;
    } else if (result == -3) {
        mc_state.err = 30;
    } else if (result == -4) {
        mc_state.err = 100;
    } else if (result == -5) {
        mc_state.err = 100;
    } else if (result == -7) {
        mc_state.err = 100;
    } else if (result < -10) {
        mc_state.err = 1;
    } else {
        mc_state.err = 100;
    }
}

s32 Mc_StepGetInfo(void) {
    McState *mc = &mc_state;
    s32 step = mc->step;
    s32 port = mc->port;
    s32 slot = mc->slot;
    s32 result;
    s32 err;

    switch (step) {
    case 0:
        mc->step = 1;
        mc->retry = 0;
        break;
    case 1:
        if (sceMcGetInfo(port, slot, &mc_state.type[port][slot], &mc_state.free[port][slot],
                    &mc_state.format[port][slot]) != 0) {
            if (mc->retry == 2) {
                mc->err = 100;

                return -10;
            }

            mc->retry++;
            break;
        }

        mc->step++;
        break;
    case 2:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        mc->res[port][slot] = result;
        if (result < 0) {
            if (mc->retry == 2) {
                mc->err = Mc_GetInfoStatus(result);

                return -10;
            }
        } else {
            mc->cmd = MC_CMD_NONE;
            err = Mc_GetInfoStatus(result);
            mc->err = err;

            return err == 0 ? 1 : -10;
        }

        mc->retry++;
        mc->step--;
        break;
    default:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        mc_state.err = 100;
        mc_state.cmd = MC_CMD_NONE;

        return -10;
    }

    return 0;
}

s32 Mc_StepGetDir(void) {
    McState *mc = &mc_state;
    s32 result;
    s32 port = mc->port;
    s32 slot = mc->slot;

    switch (mc->step) {
    case 0:
        mc->step = 1;
        mc->retry = 0;
        break;
    case 1:
        if (sceMcGetDir(port, slot, mc->name, mc->size, mc->count, mc->dir_table) != 0) {
            if (mc->retry == 2) {
                mc->cmd = MC_CMD_NONE;
                mc->err = 100;

                return -1;
            }

            mc->retry++;
        } else {
            mc->step++;
        }

        break;
    case 2:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result >= 0) {
                mc->result = result;
                mc->err = 0;
                mc->cmd = MC_CMD_NONE;

                return 1;
            }

            if (mc->retry == 2) {
                if (result == -2) {
                    mc->err = 3;
                } else if (result == -4) {
                    mc->err = 100;
                } else {
                    mc->err = 100;
                }

                return result;
            }

            mc->retry++;
            mc->step--;
        }

        break;
    default:
        if (sceMcSync(1, 0, &result) != 0) {
            mc_state.err = 100;
            mc_state.cmd = MC_CMD_NONE;

            return -1;
        }

        break;
    }

    return 0;
}

const s32 mc_unused[] = { 0, 0 };

s32 Mc_StepWriteChecked(void) {
    u8 *source;
    u32 source_offset;
    s32 result;
    s32 status;
    s32 free_clusters;
    s32 bytes;
    s32 data_start;
    s32 used;
    u8 checksum;
    u8 *data;
    u8 *cursor;
    s32 k;
    s32 count;
    s32 port = mc_state.port;
    s32 slot = mc_state.slot;

    switch (mc_state.step) {
    case 0:
        mc_fd = 0;
        mc_write_pos = 0;
        mc_state.step++;
        mc_state.retry = 0;
        mc_write_block_len = 0;
        break;
    case 1:
        mc_state.status = Mc_PollGetInfo(port, slot, &mc_state.type[port][slot],
                &mc_state.free[port][slot], &mc_state.format[port][slot], mc_state.status);
        if (mc_state.status > 0) {
            break;
        }

        mc_state.err = Mc_GetInfoStatus(mc_state.status);
        if (mc_state.err != 0) {
            mc_state.cmd = MC_CMD_NONE;

            return -1;
        }

        mc_state.step++;
        break;
    case 2:
        if (mc_state.type[port][slot] != MC_CARD_PS2) {
            /* Both unsupported card types use the same error, as in Mc_StepReadChecked. */
            if (mc_state.type[port][slot] == MC_CARD_POCKETSTATION) {
                mc_state.err = 1;
            } else {
                mc_state.err = 1;
            }

            mc_state.cmd = MC_CMD_NONE;

            return -4;
        }

        mc_state.retry = 0;
        mc_state.step++;
        break;
    case 3:
        if (sceMcGetDir(port, slot, mc_state.name, 0, 1, mc_file_entry) != 0) {
            if (mc_state.retry == 2) {
                mc_state.cmd = MC_CMD_NONE;
                mc_state.err = 100;

                return -1;
            }

            mc_state.retry++;
        } else {
            mc_state.step++;
        }

        break;
    case 4:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        if (result < 0) {
            if (mc_state.retry == 2) {
                if (result == -2) {
                    mc_state.err = 3;
                } else if (result == -4) {
                    mc_file_entry[0].FileSizeByte = 0;
                    mc_state.step++;
                    break;
                } else {
                    mc_state.err = 100;
                }

                return result;
            }

            mc_state.retry++;
            mc_state.step--;
            break;
        }

        if (result == 0) {
            mc_file_entry[0].FileSizeByte = 0;
        }

        mc_state.step++;
        break;
    case 5: {
        u32 file_size;
        s32 reserved_clusters;

        k = mc_state.size;
        file_size = mc_file_entry[0].FileSizeByte;
        free_clusters = ((file_size + 0x3FF) >> 10) + mc_state.free[port][slot];
        if (file_size == 0 && free_clusters < 3) {
            mc_state.err = 0x1F;
            mc_state.cmd = MC_CMD_NONE;

            return -6;
        }

        /* First block: 4-byte length and 1,019 data bytes. Each later
         * block holds 1,023 data bytes and another checksum byte. */
        mc_write_file_size = mc_state.size + 6;
        k -= 0x3FB;
        if (k > 0) {
            mc_write_file_size += (k + 0x3FE) / 0x3FF;
        }

        mc_write_file_size = (mc_write_file_size + 31) & ~31;
        k = (mc_write_file_size + 1023) / 1024;
        reserved_clusters = mc_file_entry[0].FileSizeByte ? 0 : 2;
        if (k > free_clusters - reserved_clusters) {
            mc_state.cmd = MC_CMD_NONE;
            mc_state.err = 0x1F;

            return -6;
        }

        mc_state.step = 9;
        break;
    }
    case 9:
        mc_state.retry = 0;
        mc_state.step++;
    case 10:
        if (sceMcOpen(port, slot, mc_state.name, mc_file_entry[0].FileSizeByte == 0 ? 0x203 : 3) !=
                0) {
            if (mc_state.retry == 2) {
                mc_state.cmd = MC_CMD_NONE;
                mc_state.err = 0x3D;

                return -10;
            }

            mc_state.retry++;
        } else {
            mc_state.step++;
        }

        break;
    case 11:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        if (result < 0) {
            if (mc_state.retry == 2) {
                Mc_SetErrorStatus(result);
                if (mc_state.err == 100) {
                    mc_state.err = 0x3D;
                }

                mc_state.cmd = MC_CMD_NONE;

                return -5;
            }

            mc_state.retry++;
            mc_state.step--;
            break;
        }

        mc_fd = result;
        mc_state.retry = 0;
        mc_state.step++;
        break;
    case 12:
        status = sceMcSeek(mc_fd, mc_write_file_size - 0x20, 0);
        if (status != 0) {
            if (mc_state.retry == 2) {
                mc_state.err = 0x3D;
                mc_state.step = 100;
            } else {
                mc_state.retry++;
            }
        } else {
            mc_state.step++;
        }

        break;
    case 13:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        if (result < 0) {
            if (mc_state.retry == 2) {
                mc_state.err = 0x3D;
                mc_state.step = 100;
                break;
            }

            mc_state.retry++;
            mc_state.step--;
            break;
        }

        mc_state.step++;
        break;
    case 14:
        mc_state.retry = 0;
        memset(mc_block_buf, 0, 0x20);
        mc_state.step++;
    case 15:
        status = sceMcWrite(mc_fd, mc_block_buf, 0x20);
        if (status != 0) {
            if (mc_state.retry == 2) {
                mc_state.err = 0x3D;
                mc_state.step = 100;
            } else {
                mc_state.retry++;
            }
        } else {
            mc_state.step++;
        }

        break;
    case 16:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        if (result < 0) {
            if (mc_state.retry != 2 && result != -8) {
                mc_state.retry++;
                mc_state.step--;
            } else {
                mc_state.err = 0x3D;
                mc_state.step = 100;
            }

            break;
        }

        mc_state.retry = 0;
        mc_state.step++;
        break;
    case 17:
        status = sceMcSeek(mc_fd, 0, 0);
        if (status != 0) {
            if (mc_state.retry == 2) {
                mc_state.err = 0x3D;
                mc_state.step = 100;
            } else {
                mc_state.retry++;
            }
        } else {
            mc_state.step++;
        }

        break;
    case 18:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        if (result < 0) {
            if (mc_state.retry == 2) {
                mc_state.err = 0x3D;
                mc_state.step = 100;
                break;
            }

            mc_state.retry++;
            mc_state.step--;
            break;
        }

        mc_state.step++;
        break;
    case 19:
        if ((u32)mc_state.size >= mc_write_pos) {
            memset(mc_block_buf, 0, 0x420);
            bytes = mc_state.size - mc_write_pos;
            if (mc_write_pos == 0) {
                *(u32 *)mc_block_buf = mc_state.size;
                if (bytes > 0x3FA) {
                    bytes = 0x3FB;
                }

                data_start = 4;
            } else {
                data_start = 0;
                if (bytes > 0x3FE) {
                    bytes = 0x3FF;
                }
            }

            used = bytes + data_start;
            checksum = 0;
            if (bytes != 0) {
                source_offset = mc_write_pos;
                source = mc_state.data;
                data = mc_block_buf + data_start;
                memcpy(data, source + source_offset, bytes);
                if (bytes > 0) {
                    cursor = data;
                    count = bytes;
                    do {
                        checksum += ~*cursor;
                        cursor++;
                        count--;
                    } while (count != 0);
                }

                mc_block_buf[used++] = checksum;
            }

            if (mc_write_pos == 0) {
                if (bytes < 0x3FB) {
                    mc_block_buf[used++] = 1;
                    mc_write_pos = 1;
                }
            } else if (bytes < 0x3FF) {
                mc_block_buf[used++] = 1;
                mc_write_pos++;
            }

            mc_write_pos += bytes;
            if (used & 0x1F) {
                used = (used & ~0x1F) + 0x20;
            }

            mc_write_block_len = used;
            mc_state.retry = 0;
            mc_state.step++;
        } else {
            mc_state.step = 0x16;
        }

        break;
    case 20:
        status = sceMcWrite(mc_fd, mc_block_buf, mc_write_block_len);
        if (status != 0) {
            if (mc_state.retry == 2) {
                mc_state.err = 0x3D;
                mc_state.step = 100;
            } else {
                mc_state.retry++;
            }
        } else {
            mc_state.step++;
        }

        break;
    case 21:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        if (result < 0) {
            if (mc_state.retry != 2 && result != -8) {
                mc_state.retry++;
                mc_state.step--;
            } else {
                mc_state.err = 0x3D;
                mc_state.step = 100;
            }

            break;
        }

        mc_state.step = 0x13;
        mc_state.retry = 0;
        break;
    case 22:
        status = sceMcClose(mc_fd);
        if (status != 0) {
            if (mc_state.retry == 2) {
                mc_state.err = 0x3D;
                mc_state.step = 100;
            } else {
                mc_state.retry++;
            }
        } else {
            mc_state.step++;
        }

        break;
    case 23:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        mc_state.cmd = MC_CMD_NONE;
        if (result < 0) {
            if (mc_state.retry == 2) {
                mc_state.err = 0x3D;

                return -8;
            }

            mc_state.retry++;
            mc_state.step--;
            break;
        }

        mc_state.err = 0x3E;

        return 1;
    case 100:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        if (mc_fd < 0) {
            goto fail;
        }

        mc_state.retry = 0;
        mc_state.step++;
        break;
    case 101:
        if (sceMcClose(mc_fd) != 0) {
            if (mc_state.retry == 2) {
                mc_state.cmd = MC_CMD_NONE;
                mc_state.err = 0x3D;

                return -999;
            }

            mc_state.retry++;
        } else {
            mc_state.step++;
        }

        break;
    case 102:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

fail:
        status = mc_state.status;
        mc_state.err = 0x3D;
        mc_state.cmd = MC_CMD_NONE;
        if (status >= 0) {
            status = -999;
        }

        return status;
    }

    return 0;
}

s32 Mc_StepReadChecked(void) {
    s32 result;
    s32 status;
    s32 port = mc_state.port;
    s32 slot = mc_state.slot;
    s32 max;
    s32 len;
    s32 i;
    u8 checksum;
    s32 last;
    s32 aligned;
    s32 rest;

    switch (mc_state.step) {
    case 0:
        mc_fd = -1;
        mc_state.step++;
        mc_state.retry = 0;
        mc_read_pos = 0;
    case 1:
        status = Mc_PollGetInfo(port, slot, &mc_state.type[port][slot], &mc_state.free[port][slot],
                &mc_state.format[port][slot], mc_state.status);
        mc_state.status = status;
        if (status > 0) {
            break;
        }

        status = Mc_GetInfoStatus(status);
        mc_state.err = status;
        if (status != 0) {
            mc_state.cmd = MC_CMD_NONE;

            return -10;
        }

        if (mc_state.type[port][slot] != MC_CARD_PS2) {
            if (mc_state.type[port][slot] == MC_CARD_POCKETSTATION) {
                mc_state.err = 1;
            } else {
                mc_state.err = 1;
            }

            mc_state.cmd = MC_CMD_NONE;

            return -10;
        }

        mc_state.retry = 0;
        mc_state.step++;
        break;
    case 2:
        if (sceMcOpen(port, slot, mc_state.name, 1) != 0) {
            if (mc_state.retry == 2) {
                mc_state.cmd = MC_CMD_NONE;
                mc_state.err = 0x47;

                return -10;
            }

            mc_state.retry++;
        } else {
            mc_state.step++;
        }

        break;
    case 3:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                if (mc_state.retry == 2) {
                    Mc_SetErrorStatus(result);
                    if (mc_state.err == 100) {
                        mc_state.err = 0x47;
                    }

                    mc_state.cmd = MC_CMD_NONE;

                    return result;
                } else {
                    mc_state.retry++;
                    mc_state.step--;
                }
            } else {
                mc_fd = result;
                mc_state.retry = 0;
                mc_state.step++;
            }
        }

        break;
    case 4:
        status = sceMcRead(mc_fd, &mc_read_size, 4);
        if (status != 0) {
            if (mc_state.retry == 2) {
                mc_state.err = 0x47;
                mc_state.step = 100;
            } else {
                mc_state.retry++;
            }
        } else {
            mc_state.step++;
        }

        break;
    case 5:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                if (mc_state.retry == 2) {
                    mc_state.err = 0x47;
                    mc_state.step = 100;
                } else {
                    mc_state.retry++;
                    mc_state.step--;
                }
            } else {
                mc_state.step++;
            }
        }

        break;
    case 6:
        rest = mc_read_size;
        mc_read_file_size = rest + 6;
        rest -= 0x3FB;
        if (rest > 0) {
            mc_read_file_size += (rest + 0x3FE) / 0x3FF;
        }

        aligned = (mc_read_file_size + 0x1F) & ~0x1F;
        last = mc_read_file_size - 1;
        mc_state.step++;
        mc_read_file_size = aligned;
        mc_read_end_index = last - aligned + 0x20;
        mc_state.retry = 0;
        break;
    case 7:
        status = sceMcSeek(mc_fd, mc_read_file_size - 0x20, 0);
        if (status != 0) {
            if (mc_state.retry == 2) {
                mc_state.err = 0x47;
                mc_state.step = 100;
            } else {
                mc_state.retry++;
            }
        } else {
            mc_state.step++;
        }

        break;
    case 8:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                if (mc_state.retry == 2) {
                    mc_state.err = 0x47;
                    mc_state.step = 100;
                } else {
                    mc_state.retry++;
                    mc_state.step--;
                }
            } else {
                mc_state.retry = 0;
                mc_state.step++;
            }
        }

        break;
    case 9:
        status = sceMcRead(mc_fd, mc_block_buf, 0x20);
        if (status != 0) {
            if (mc_state.retry == 2) {
                mc_state.err = 0x47;
                mc_state.step = 100;
            } else {
                mc_state.retry++;
            }
        } else {
            mc_state.step++;
        }

        break;
    case 10:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                if (mc_state.retry == 2) {
                    mc_state.err = 0x47;
                    mc_state.step = 100;
                } else {
                    mc_state.retry++;
                    mc_state.step--;
                }
            } else {
                if (mc_block_buf[mc_read_end_index] != 1) {
                    mc_state.err = 0x47;
                    mc_state.step = 100;
                } else {
                    mc_state.retry = 0;
                    mc_state.step++;
                }
            }
        }

        break;
    case 11:
        status = sceMcSeek(mc_fd, 4, 0);
        if (status != 0) {
            if (mc_state.retry == 2) {
                mc_state.err = 0x47;
                mc_state.step = 100;
            } else {
                mc_state.retry++;
            }
        } else {
            mc_state.step++;
        }

        break;
    case 12:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                if (mc_state.retry == 2) {
                    mc_state.err = 0x47;
                    mc_state.step = 100;
                } else {
                    mc_state.retry++;
                    mc_state.step--;
                }
            } else {
                mc_state.step++;
                memset(mc_block_buf, 0, 0x400);
                mc_state.retry = 0;
            }
        }

        break;
    case 13:
        len = mc_read_pos == 0 ? 0x3FC : 0x400;
        status = sceMcRead(mc_fd, mc_block_buf, len);
        if (status != 0) {
            if (mc_state.retry == 2) {
                mc_state.err = 0x47;
                mc_state.step = 100;
            } else {
                mc_state.retry++;
            }
        } else {
            mc_state.step++;
        }

        break;
    case 14:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                if (mc_state.retry == 2) {
                    if (result == -2) {
                        mc_state.err = 3;
                    } else if (result < -10) {
                        mc_state.err = 1;
                    } else {
                        mc_state.err = 0x47;
                    }

                    mc_state.status = result;
                    mc_state.step = 100;
                } else {
                    mc_state.retry++;
                    mc_state.step--;
                }
            } else {
                max = mc_read_pos ? 0x3FF : 0x3FB;
                len = mc_read_size - mc_read_pos;
                if (max < len) {
                    len = max;
                }

                if (len != 0) {
                    checksum = 0;
                    for (i = 0; i < len; i++) {
                        checksum += ~mc_block_buf[i];
                    }

                    if (checksum == mc_block_buf[len]) {
                        if (mc_state.size < (u32)mc_read_size) {
                            len = mc_state.size - mc_read_pos;
                        } else {
                            len = mc_read_size - mc_read_pos;
                        }

                        if (max < len) {
                            len = max;
                        }

                        memcpy(mc_state.buf + mc_read_pos, mc_block_buf, len);
                        if (len < max) {
                            mc_state.step++;
                            break;
                        }
                    } else {
                        mc_state.status = -399;
                        mc_state.err = 0x47;
                        mc_state.step = 100;
                        break;
                    }
                }

                mc_read_pos += len;
                mc_state.retry = 0;
                mc_state.step--;
            }
        }

        break;
    case 15:
        mc_state.retry = 0;
        mc_state.step++;
        break;
    case 16:
        if (sceMcClose(mc_fd) != 0) {
            if (mc_state.retry == 2) {
                mc_state.cmd = MC_CMD_NONE;
                mc_state.err = 0x47;

                return -100;
            }

            mc_state.retry++;
        } else {
            mc_state.step++;
        }

        break;
    case 17:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result < 0) {
                if (mc_state.retry == 2) {
                    mc_state.cmd = MC_CMD_NONE;
                    mc_state.err = 0x47;

                    return result;
                }

                mc_state.retry++;
                mc_state.step--;
            } else {
                mc_state.err = 0x48;
                mc_state.cmd = MC_CMD_NONE;

                return 1;
            }
        }

        break;
    case 100:
        if (mc_fd < 0) {
            mc_state.cmd = MC_CMD_NONE;

            return -100;
        }

        mc_state.retry = 0;
        mc_state.step++;
        break;
    case 101:
        if (sceMcClose(mc_fd) != 0) {
            if (mc_state.retry == 2) {
                mc_state.err = 0x47;

                return -1;
            }

            mc_state.retry++;
        } else {
            mc_state.step++;
        }

        break;
    case 102:
        if (sceMcSync(1, 0, &result) != 0) {
            mc_state.cmd = MC_CMD_NONE;

            return -200;
        }

        break;
    }

    return 0;
}

s32 Mc_StepWrite(void) {
    s32 port = mc_state.port;
    s32 slot = mc_state.slot;
    s32 result;
    s32 free_clusters;
    s32 reserved_clusters;

    switch (mc_state.step) {
    case 0:
        mc_fd = 0;
        mc_write_raw_pos = 0;
        mc_state.step++;
        break;
    case 1: {
        s32 info;
        s32 err;

        info = Mc_PollGetInfo(port, slot, &mc_state.type[port][slot], &mc_state.free[port][slot],
                &mc_state.format[port][slot], mc_state.status);
        mc_state.status = info;
        if (info > 0) {
            break;
        }

        err = Mc_GetInfoStatus(info);
        mc_state.err = err;
        if (err != 0) {
            if (err == 100) {
                mc_state.err = 0x3D;
            }

            mc_state.cmd = MC_CMD_NONE;

            return -10;
        }

        mc_state.step++;
        break;
    }
    case 2:
        if (mc_state.type[port][slot] != MC_CARD_PS2) {
            mc_state.cmd = MC_CMD_NONE;
            mc_state.err = 0x3D;

            return -4;
        }

        mc_state.retry = 0;
        mc_state.step++;
        break;
    case 3:
        if (sceMcGetDir(port, slot, mc_state.name, 0, 1, mc_file_entry) != 0) {
            if (mc_state.retry == 2) {
                mc_state.cmd = MC_CMD_NONE;
                mc_state.err = 100;

                return -1;
            }

            mc_state.retry++;
        } else {
            mc_state.step++;
        }

        break;
    case 4:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        if (result < 0) {
            if (mc_state.retry == 2) {
                if (result == -2) {
                    mc_state.err = 3;
                } else if (result == -4) {
                    mc_file_entry[0].FileSizeByte = 0;
                    mc_state.step++;
                    break;
                } else {
                    mc_state.err = 100;
                }

                return result;
            }

            mc_state.retry++;
            mc_state.step--;
            break;
        }

        if (result == 0) {
            mc_file_entry[0].FileSizeByte = 0;
        }

        mc_state.step++;
        break;
    case 5:
        free_clusters = ((mc_file_entry[0].FileSizeByte + 0x3FF) >> 10) + mc_state.free[port][slot];
        if (mc_file_entry[0].FileSizeByte == 0 && free_clusters < 3) {
            mc_state.cmd = MC_CMD_NONE;
            mc_state.err = 0x1F;

            return -6;
        }

        reserved_clusters = 2;
        if (mc_file_entry[0].FileSizeByte != 0) {
            reserved_clusters = 0;
        }

        if ((u32)(free_clusters - reserved_clusters) < (mc_state.size + 0x3FF) >> 10) {
            mc_state.cmd = MC_CMD_NONE;
            mc_state.err = 0x3D;

            return -0x65;
        }

        mc_state.retry = 0;
        mc_state.step = 8;
        break;
    case 8:
        if (sceMcOpen(port, slot, mc_state.name, mc_file_entry[0].FileSizeByte == 0 ? 0x203 : 3) !=
                0) {
            if (mc_state.retry == 2) {
                mc_state.cmd = MC_CMD_NONE;
                mc_state.err = 0x3D;

                return -11;
            }

            mc_state.retry++;
        } else {
            mc_state.step++;
        }

        break;
    case 9:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        if (result < 0) {
            if (mc_state.retry == 2) {
                Mc_SetErrorStatus(result);
                if (mc_state.err == 100) {
                    mc_state.err = 0x3D;
                }

                mc_state.step = 100;
                mc_state.status = -1;
            } else {
                mc_state.retry++;
                mc_state.step--;
            }

            break;
        }

        mc_fd = result;
        mc_state.step++;
        break;
    case 10:
        mc_write_raw_len = mc_state.size - mc_write_raw_pos;
        if (mc_write_raw_len > 1024) {
            mc_write_raw_len = 0x400;
        }

        mc_state.retry = 0;
        mc_state.step++;
        break;
    case 11:
        if (sceMcWrite(mc_fd, mc_state.data + mc_write_raw_pos, mc_write_raw_len) != 0) {
            if (mc_state.retry == 2) {
                mc_state.status = -1;
                mc_state.step = 100;
            } else {
                mc_state.retry++;
            }
        } else {
            mc_state.step++;
        }

        break;
    case 12:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        if (result < 0) {
            if (mc_state.retry == 2 || result == -8) {
                mc_state.status = -1;
                mc_state.step = 100;
            } else {
                mc_state.retry++;
                mc_state.step--;
            }

            break;
        }

        mc_state.retry = 0;
        mc_write_raw_pos += result;
        if (mc_write_raw_pos >= mc_state.size) {
            mc_state.step++;
        } else {
            mc_state.step = 10;
        }

        break;
    case 13:
        if (sceMcClose(mc_fd) != 0) {
            if (mc_state.retry == 2) {
                mc_state.status = -1;
                mc_state.step = 100;
            } else {
                mc_state.retry++;
            }
        } else {
            mc_state.step++;
        }

        break;
    case 14:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        mc_state.cmd = MC_CMD_NONE;
        if (result < 0) {
            if (mc_state.retry == 2) {
                mc_state.err = 0x3D;

                return result;
            }

            mc_state.retry++;
            mc_state.step--;
            break;
        }

        mc_state.err = 0x3E;

        return 1;
    case 100:
        if (mc_fd >= 0) {
            mc_state.retry = 0;
            mc_state.step++;
            break;
        }

        mc_state.err = 0x3D;
        mc_state.cmd = MC_CMD_NONE;

        return -999;
    case 101:
        if (sceMcClose(mc_fd) != 0) {
            if (mc_state.retry == 2) {
                mc_state.cmd = MC_CMD_NONE;
                mc_state.err = 0x3D;

                return -999;
            }

            mc_state.retry++;
        } else {
            mc_state.step++;
        }

        break;
    case 102:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        mc_state.err = 0x3D;
        mc_state.cmd = MC_CMD_NONE;

        return -999;
    }

    return 0;
}

s32 Mc_StepCopyFile(void) {
    s32 step = mc_state.step;
    s32 slot = mc_state.slot;
    s32 port = mc_state.port;
    char path[64];
    s32 result;
    s32 err;
    s32 free_clusters;
    s32 fd;
    s32 status;
    s32 reserved_clusters;

    switch (step) {
    case 0:
        mc_fd = 0;
        mc_copy_total = 0;
        mc_copy_done = 0;
        mc_state.step++;
        mc_state.retry = 0;
        break;
    case 1:
        mc_state.status = Mc_PollGetInfo(port, slot, &mc_state.type[port][slot],
                &mc_state.free[port][slot], &mc_state.format[port][slot], mc_state.status);
        if (mc_state.status > 0) {
            break;
        }

        err = Mc_GetInfoStatus(mc_state.status);
        mc_state.err = err;
        if (err != 0) {
            mc_state.cmd = MC_CMD_NONE;

            return -10;
        }

        mc_state.step++;
        break;
    case 2:
        if (mc_state.type[port][slot] != MC_CARD_PS2) {
            mc_state.cmd = MC_CMD_NONE;
            mc_state.err = 0x3D;

            return -4;
        }

        mc_state.step++;
        break;
    case 3:
        if (sceMcGetDir(port, slot, mc_state.name, 0, 1, mc_file_entry) != 0) {
            if (mc_state.retry == 2) {
                mc_state.cmd = MC_CMD_NONE;
                mc_state.err = 100;

                return -1;
            }

            mc_state.retry++;
            break;
        }

        mc_state.step++;
        break;
    case 4:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        if (result < 0) {
            if (mc_state.retry == 2) {
                if (result == -2) {
                    mc_state.err = 3;
                } else if (result == -4) {
                    mc_file_entry[0].FileSizeByte = 0;
                    mc_state.step++;
                    break;
                } else {
                    mc_state.err = 100;
                }

                return result;
            }

            mc_state.retry++;
            mc_state.step--;
            break;
        }

        if (result == 0) {
            mc_file_entry[0].FileSizeByte = 0;
        }

        mc_state.step++;
        break;
    case 5:
        free_clusters = (mc_file_entry[0].FileSizeByte + 0x3FF) / 1024 + mc_state.free[port][slot];
        if (mc_file_entry[0].FileSizeByte == 0 && free_clusters < 3) {
            mc_state.cmd = MC_CMD_NONE;
            mc_state.err = 0x1F;

            return -6;
        }

        strcpy(path, mc_state.path2);
        fd = sceOpen((u8 *)path, 1);
        mc_copy_host_fd = fd;
        if (fd < 0) {
            mc_state.cmd = MC_CMD_NONE;
            mc_state.err = 0x3D;

            return fd;
        }

        if (mc_state.count != 0) {
            mc_copy_total = mc_state.count;
        } else {
            mc_copy_total = sceLseek(fd, 0, 2);
            sceLseek(mc_copy_host_fd, 0, 0);
        }

        reserved_clusters = mc_file_entry[0].FileSizeByte != 0 ? 0 : 2;
        if (free_clusters - reserved_clusters < (mc_copy_total + 0x3FF) / 1024) {
            mc_state.err = 0x3D;
            mc_state.cmd = MC_CMD_NONE;

            return -0x65;
        }

        mc_state.step = 8;
        mc_state.retry = 0;
        break;
    case 8:
        if (sceMcOpen(port, slot, mc_state.name, mc_file_entry[0].FileSizeByte == 0 ? 0x203 : 3) !=
                0) {
            if (mc_state.retry == 2) {
                mc_state.cmd = MC_CMD_NONE;
                mc_state.err = 0x3D;

                return -0xB;
            }

            mc_state.retry++;
            break;
        }

        mc_state.step++;
        break;
    case 9:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        if (result < 0) {
            if (mc_state.retry == 2) {
                Mc_SetErrorStatus(result);
                if (mc_state.err == 100) {
                    mc_state.err = 0x3D;
                }

                mc_state.step = 100;
                mc_state.status = -1;
                break;
            }

            mc_state.retry++;
            mc_state.step--;
            break;
        }

        mc_fd = result;
        mc_state.step++;
        break;
    case 10:
        if ((mc_copy_chunk_len = sceRead(mc_copy_host_fd, mc_block_buf, 0x400)) <= 0) {
            mc_state.step = 13;
            break;
        }

        mc_state.retry = 0;
        mc_state.step++;
        break;
    case 11:
        status = sceMcWrite(mc_fd, mc_block_buf, mc_copy_chunk_len);
        if (status != 0) {
            if (mc_state.retry == 2) {
                mc_state.status = -1;
                mc_state.step = 100;
                break;
            }

            mc_state.retry++;
            break;
        }

        mc_state.step++;
        break;
    case 12:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        if (result < 0) {
            if (mc_state.retry != 2 && result != -8) {
                mc_state.retry++;
                mc_state.step--;
                break;
            }

            mc_state.status = -1;
            mc_state.step = 100;
            break;
        }

        mc_state.retry = 0;
        mc_copy_done += mc_copy_chunk_len;
        if (mc_copy_done < mc_copy_total) {
            mc_state.step -= 2;
            break;
        }

        mc_state.step++;
        break;
    case 13:
        sceClose(mc_copy_host_fd);
        mc_state.step++;
        break;
    case 14:
        status = sceMcClose(mc_fd);
        if (status != 0) {
            if (mc_state.retry == 2) {
                mc_state.status = -1;
                mc_state.step = 100;
                break;
            }

            mc_state.retry++;
            break;
        }

        mc_state.step++;
        break;
    case 15:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        if (result < 0) {
            if (mc_state.retry == 2) {
                mc_state.cmd = MC_CMD_NONE;
                mc_state.err = 0x3D;

                return result;
            }

            mc_state.retry++;
            mc_state.step--;
            break;
        }

        mc_state.err = 0x3E;
        mc_state.cmd = MC_CMD_NONE;

        return 1;
    case 100:
        if (mc_copy_host_fd != 0) {
            sceClose(mc_copy_host_fd);
        }

        if (mc_fd < 0) {
            mc_state.err = 0x3D;
            mc_state.cmd = MC_CMD_NONE;

            return -999;
        }

        mc_state.retry = 0;
        break;
    case 101:
        if (sceMcClose(mc_fd) != 0) {
            if (mc_state.retry == 2) {
                mc_state.cmd = MC_CMD_NONE;
                mc_state.err = 0x3D;

                return -999;
            }

            mc_state.retry++;
            break;
        }

        mc_state.step++;
        break;
    case 102:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        mc_state.err = 0x3D;
        mc_state.cmd = MC_CMD_NONE;

        return -999;
    }

    return 0;
}

s32 Mc_StepRead(void) {
    s32 step = mc_state.step;
    s32 slot = mc_state.slot;
    s32 port = mc_state.port;
    s32 result;
    s32 err;

    switch (step) {
    case 0:
        mc_fd = 0;
        mc_read_raw_pos = 0;
        mc_state.step++;
        mc_state.retry = 0;
    case 1:
        mc_state.status = Mc_PollGetInfo(port, slot, &mc_state.type[port][slot],
                &mc_state.free[port][slot], &mc_state.format[port][slot], mc_state.status);
        if (mc_state.status > 0) {
            break;
        }

        err = Mc_GetInfoStatus(mc_state.status);
        mc_state.err = err;
        if (err != 0) {
            mc_state.cmd = MC_CMD_NONE;

            return -10;
        }

        if (mc_state.type[port][slot] != MC_CARD_PS2) {
            mc_state.step = 100;
            break;
        }

        mc_state.step++;
        break;
    case 2:
        if (sceMcOpen(port, slot, mc_state.name, 1) != 0) {
            if (mc_state.retry == 2) {
                mc_state.step = 100;
                break;
            }

            mc_state.retry++;
            break;
        }

        mc_state.step++;
        break;
    case 3:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        if (result < 0) {
            if (mc_state.retry == 2) {
                Mc_SetErrorStatus(result);
                if (mc_state.err == 100) {
                    mc_state.err = 0x47;
                }

                mc_state.step = 100;
                mc_state.status = -1;
                mc_state.cmd = MC_CMD_NONE;

                return result;
            }

            mc_state.retry++;
            mc_state.step--;
            break;
        }

        mc_fd = result;
        mc_state.step++;
        break;
    case 4:
        memset(mc_block_buf, 0, 0x400);
        mc_state.retry = 0;
        mc_state.step++;
        break;
    case 5:
        if (sceMcRead(mc_fd, mc_block_buf, 0x400) != 0) {
            if (mc_state.retry == 2) {
                mc_state.step = 100;
                break;
            }

            mc_state.retry++;
            break;
        }

        mc_state.step++;
        break;
    case 6:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        if (result < 0) {
            if (mc_state.retry == 2) {
                mc_state.status = result;
                mc_state.step = 100;
                break;
            }

            mc_state.retry++;
            mc_state.step--;
            break;
        }

        mc_state.retry = 0;
        if (mc_state.size < mc_read_raw_pos + result) {
            result = mc_state.size - mc_read_raw_pos;
            memcpy(mc_state.buf + mc_read_raw_pos, mc_block_buf, result);
            mc_state.step--;
            break;
        }

        memcpy(mc_state.buf + mc_read_raw_pos, mc_block_buf, result);
        mc_read_raw_pos += result;
        mc_state.step++;
        break;
    case 7:
        mc_state.retry = 0;
        mc_state.step++;
        break;
    case 8:
        if (sceMcClose(mc_fd) != 0) {
            if (mc_state.retry == 2) {
                mc_state.cmd = MC_CMD_NONE;
                mc_state.err = 0x47;

                return -1;
            }

            mc_state.retry++;
            break;
        }

        mc_state.step++;
        break;
    case 9:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        mc_state.cmd = MC_CMD_NONE;
        if (result < 0) {
            if (mc_state.retry == 2) {
                mc_state.err = 0x47;

                return result;
            }

            mc_state.retry++;
            mc_state.step--;
            break;
        }

        mc_state.err = 0x48;

        return 1;
    case 100:
        if (mc_fd < 0) {
            mc_state.err = 0x47;
            mc_state.cmd = MC_CMD_NONE;

            return mc_state.status;
        }

        mc_state.retry = 0;
        mc_state.step++;
        break;
    case 101:
        if (sceMcClose(mc_fd) != 0) {
            if (mc_state.retry == 2) {
                mc_state.cmd = MC_CMD_NONE;
                mc_state.err = 0x47;
            }

            mc_state.retry++;
            break;
        }

        mc_state.step++;
        break;
    case 102:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        mc_state.err = 0x47;
        mc_state.cmd = MC_CMD_NONE;

        return -100;
    }

    return 0;
}

s32 Mc_StepFormat(void) {
    McState *mc = &mc_state;
    s32 port = mc->port;
    s32 slot = mc->slot;
    s32 result;

    switch (mc->step) {
    case 0:
        mc->step = 1;
        mc->retry = 0;
        break;
    case 1:
        if (sceMcFormat(port, slot) != 0) {
            if (mc->retry == 2) {
                mc->err = 0x32;

                return -10;
            }

            mc->retry++;
        } else {
            mc->step++;
        }

        break;
    case 2:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result == 0) {
                mc->cmd = MC_CMD_NONE;
                mc->err = 0x34;

                return 1;
            }

            if (mc->retry == 2) {
                mc->cmd = MC_CMD_NONE;
                mc->err = 0x32;

                return result;
            }

            mc->retry++;
            mc->step--;
        }

        break;
    default:
        return 0;
    }

    return 0;
}

s32 Mc_StepChdir(void) {
    s32 result;
    s32 port = mc_state.port;
    s32 slot = mc_state.slot;

    switch (mc_state.step) {
    case 0:
        mc_state.step = 1;
        mc_state.retry = 0;
        break;
    case 1:
        if (sceMcChdir(port, slot, mc_state.name, mc_state.path2) != 0) {
            if (mc_state.retry == 2) {
                mc_state.err = 100;

                return -10;
            }

            mc_state.retry++;
        } else {
            mc_state.step++;
        }

        break;
    case 2:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        if (result == 0) {
            mc_state.cmd = MC_CMD_NONE;
            mc_state.err = 0;

            return 1;
        }

        if (mc_state.retry == 2) {
            mc_state.cmd = MC_CMD_NONE;
            if (result == -2) {
                mc_state.err = 3;
            } else {
                mc_state.err = 100;
            }

            return result;
        }

        mc_state.retry++;
        mc_state.step--;
        break;
    }

    return 0;
}

s32 Mc_StepMkdir(void) {
    McState *mc = &mc_state;
    s32 result;
    s32 port = mc->port;
    s32 slot = mc->slot;

    switch (mc->step) {
    case 0:
        mc->step = 1;
        mc->retry = 0;
        break;
    case 1:
        if (sceMcMkdir(port, slot, mc->name) != 0) {
            if (mc->retry == 2) {
                mc->err = 100;

                return -10;
            }

            mc->retry++;
        } else {
            mc->step++;
        }

        break;
    case 2:
        if (sceMcSync(1, 0, &result) != 0) {
            if (result == 0) {
                mc->err = 0;
                mc->cmd = MC_CMD_NONE;

                return 1;
            }

            if (mc->retry == 2) {
                mc->cmd = MC_CMD_NONE;
                mc->err = 100;

                return result;
            }

            mc->retry++;
            mc->step--;
        }

        break;
    }

    return 0;
}

s32 Mc_StepFindFile(void) {
    McState *mc;
    s32 step;
    s32 result;
    s32 port, slot;

    mc = &mc_state;
    step = mc->step;
    port = mc->port;
    slot = mc->slot;
    switch (step) {
    case 0:
        mc->step = 1;
        mc->retry = 0;
        break;
    case 1:
        if (sceMcGetDir(port, slot, mc->name, 0, 1, mc_file_entry) != 0) {
            if (mc->retry == 2) {
                mc->cmd = MC_CMD_NONE;
                mc->err = 100;

                return -1;
            }

            mc->retry++;
            break;
        }

        mc->step++;
        break;
    case 2:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }

        if (result < 0) {
            if (mc->retry == 2) {
                if (result == -2) {
                    mc->err = 3;
                } else if (result == -4) {
                    mc->err = 100;
                } else {
                    mc->err = 100;
                }

                return result;
            }

            mc->retry++;
            mc->step--;
            break;
        }

        if (result > 0) {
            mc->err = MC_FILE_FOUND;
        }

        if (result == 0) {
            mc->err = MC_FILE_NOT_FOUND;
        }

        mc->cmd = MC_CMD_NONE;

        return 1;
    default:
        return 0;
    }

    return 0;
}

s32 Mc_StartGetInfo(u32 port, u32 slot) {
    if (mc_state.cmd != 0) {
        return 1;
    }

    if (port >= 3) {
        return -1;
    }

    if (slot >= 5) {
        return -1;
    }

    mc_state.slot = slot;
    mc_state.port = port;
    mc_state.step = 0;
    mc_state.cmd = MC_CMD_GET_INFO;

    return 0;
}

s32 Mc_StartGetDir(
        u32 port, u32 slot, char *name, s32 mode, s32 max_entries, sceMcTblGetDir *table) {
    if (mc_state.cmd != 0) {
        return 1;
    }

    if (port >= 3) {
        return -1;
    }

    if (slot >= 5) {
        return -1;
    }

    mc_state.dir_table = table;
    mc_state.port = port;
    mc_state.slot = slot;
    mc_state.name = name;
    mc_state.size = mode;
    mc_state.cmd = MC_CMD_GET_DIR;
    mc_state.count = max_entries;
    mc_state.step = 0;

    return 0;
}

/* Signed port and slot: the save code's calls convert only the size, so it is loaded first. */
s32 Mc_StartWriteChecked(s32 port_in, s32 slot_in, char *name, void *data, u32 size) {
    u32 port = (u32)port_in;
    u32 slot = (u32)slot_in;

    if (mc_state.cmd != 0) {
        return 1;
    }

    if (port >= 3) {
        return -1;
    }

    if (slot >= 5) {
        return -1;
    }

    mc_state.cmd = MC_CMD_WRITE_CHECKED;
    mc_state.step = 0;
    mc_state.status = 0;
    mc_state.port = port;
    mc_state.slot = slot;
    mc_state.name = name;
    mc_state.data = data;
    mc_state.size = size;
    mc_state.err = 0x3C;

    return 0;
}

s32 Mc_StartReadChecked(u32 port, u32 slot, char *name, void *buf, s32 size) {
    if (mc_state.cmd != 0) {
        return 1;
    }

    if (port >= 3) {
        return -1;
    }

    if (slot >= 5) {
        return -1;
    }

    mc_state.cmd = MC_CMD_READ_CHECKED;
    mc_state.status = 0;
    mc_state.step = 0;
    mc_state.port = port;
    mc_state.slot = slot;
    mc_state.name = name;
    mc_state.buf = buf;
    mc_state.size = size;
    mc_state.err = 0x46;

    return 0;
}

/* Signed port and slot: the save code's calls convert only the size, so it is loaded first. */
s32 Mc_StartWrite(s32 port_in, s32 slot_in, char *name, void *data, u32 size) {
    u32 port = (u32)port_in;
    u32 slot = (u32)slot_in;

    if (mc_state.cmd != 0) {
        return 1;
    }

    if (port >= 3) {
        return -1;
    }

    if (slot >= 5) {
        return -1;
    }

    mc_state.cmd = MC_CMD_WRITE;
    mc_state.status = 0;
    mc_state.step = 0;
    mc_state.port = port;
    mc_state.slot = slot;
    mc_state.name = name;
    mc_state.data = data;
    mc_state.size = size;
    mc_state.err = 0x3C;

    return 0;
}

s32 Mc_StartCopyFile(u32 port, u32 slot, char *name, char *host_path, s32 count) {
    if (mc_state.cmd != 0) {
        return 1;
    }

    if (port >= 3) {
        return -1;
    }

    if (slot >= 5) {
        return -1;
    }

    mc_state.cmd = MC_CMD_COPY_FILE;
    mc_state.status = 0;
    mc_state.step = 0;
    mc_state.port = port;
    mc_state.slot = slot;
    mc_state.name = name;
    mc_state.path2 = host_path;
    mc_state.count = count;
    mc_state.err = 0x3C;

    return 0;
}

s32 Mc_StartRead(u32 port, u32 slot, char *name, void *buf, s32 size) {
    if (mc_state.cmd != 0) {
        return 1;
    }

    if (port >= 3) {
        return -1;
    }

    if (slot >= 5) {
        return -1;
    }

    mc_state.cmd = MC_CMD_READ;
    mc_state.status = 0;
    mc_state.step = 0;
    mc_state.port = port;
    mc_state.slot = slot;
    mc_state.name = name;
    mc_state.buf = buf;
    mc_state.size = size;
    mc_state.err = 0x46;

    return 0;
}

s32 Mc_StartFormat(u32 port, u32 slot) {
    if (mc_state.cmd != 0) {
        return 1;
    }

    if (port >= 3) {
        return -1;
    }

    if (slot >= 5) {
        return -1;
    }

    mc_state.port = port;
    mc_state.slot = slot;
    mc_state.step = 0;
    mc_state.cmd = MC_CMD_FORMAT;
    mc_state.err = 0x33;

    return 0;
}

s32 Mc_StartChdir(u32 port, u32 slot, char *name, char *cur_dir) {
    if (mc_state.cmd != 0) {
        return 1;
    }

    if (port >= 3) {
        return -1;
    }

    if (slot >= 5) {
        return -1;
    }

    mc_state.path2 = cur_dir;
    mc_state.port = port;
    mc_state.slot = slot;
    mc_state.name = name;
    mc_state.cmd = MC_CMD_CHDIR;
    mc_state.step = 0;

    return 0;
}

s32 Mc_StartMkdir(u32 port, u32 slot, char *name) {
    if (mc_state.cmd != 0) {
        return 1;
    }

    if (port >= 3) {
        return -1;
    }

    if (slot >= 5) {
        return -1;
    }

    mc_state.name = name;
    mc_state.slot = slot;
    mc_state.port = port;
    mc_state.step = 0;
    mc_state.cmd = MC_CMD_MKDIR;

    return 0;
}

s32 Mc_StartFindFile(u32 port, u32 slot, char *name) {
    if (mc_state.cmd != 0) {
        return 1;
    }

    if (port >= 3) {
        return -1;
    }

    if (slot >= 5) {
        return -1;
    }

    mc_state.name = name;
    mc_state.slot = slot;
    mc_state.port = port;
    mc_state.step = 0;
    mc_state.cmd = MC_CMD_FIND_FILE;

    return 0;
}

s32 Mc_Update(void) {
    s32 result = -1;
    s32 ret;

    switch (mc_state.cmd) {
    case MC_CMD_GET_INFO:
        result = Mc_StepGetInfo();
        break;
    case MC_CMD_GET_DIR:
        result = Mc_StepGetDir();
        break;
    case MC_CMD_WRITE_CHECKED:
        result = Mc_StepWriteChecked();
        break;
    case MC_CMD_READ_CHECKED:
        result = Mc_StepReadChecked();
        break;
    case MC_CMD_WRITE:
        result = Mc_StepWrite();
        break;
    case MC_CMD_COPY_FILE:
        result = Mc_StepCopyFile();
        break;
    case MC_CMD_FORMAT:
        result = Mc_StepFormat();
        break;
    case MC_CMD_CHDIR:
        result = Mc_StepChdir();
        break;
    case MC_CMD_MKDIR:
        result = Mc_StepMkdir();
        break;
    case MC_CMD_READ:
        result = Mc_StepRead();
        break;
    case MC_CMD_FIND_FILE:
        result = Mc_StepFindFile();
        break;
    case MC_CMD_NONE:
        return 0;
    case MC_CMD_INVALID_1:
    case MC_CMD_INVALID_2:
        result = -1;
        break;
    }

    if (result < 0) {
        result = -mc_state.cmd;
        mc_state.step = 0;
        mc_state.cmd = MC_CMD_NONE;
        ret = -100;
        if (result != 0) {
            ret = result;
        }

        return ret;
    }

    if (result > 0) {
        mc_state.cmd = MC_CMD_NONE;
        mc_state.step = 0;

        return 0;
    }

    return mc_state.cmd;
}

s32 Mc_GetCardStatus(s32 port, s32 slot) {
    s32 type;
    s32 res;
    s32 code;

    type = mc_state.type[port][slot];
    if (type == 1) {
        mc_state.err = 1;

        return -1;
    }

    res = mc_state.res[port][slot];
    if (res < -2) {
        mc_state.err = 1;

        return -2;
    }

    if (type != MC_CARD_PS2 && type != MC_CARD_POCKETSTATION) {
        mc_state.err = 1;

        return -5;
    }

    code = -res;
    if (type == MC_CARD_POCKETSTATION) {
        switch (code) {
        case 3:
            mc_state.err = 0x14;
            break;
        case 4:
            mc_state.err = 0x16;
            break;
        case 5:
            mc_state.err = 0x15;
            break;
        default:
            mc_state.err = 1;
            break;
        }
    } else {
        switch (code) {
        case 0:
            mc_state.err = 0;
            break;
        case 1:
            mc_state.err = 2;
            break;
        case 2:
            mc_state.err = 3;
            break;
        default:
            mc_state.err = 1;
            break;
        }
    }

    if (mc_state.err == 1) {
        return -6;
    }

    return code;
}

s32 Mc_Init(void) {
    s32 result = sceMcInit();
    s32 i;

    if (result == 0) {
        mc_state.cmd = MC_CMD_NONE;
        mc_state.step = 0;
        for (i = 0; i < 4; i++) {
            mc_state.res[0][i] = 0;
            mc_state.res[1][i] = 0;
        }
    }

    return result;
}

s32 Mc_GetInfoResult(s32 port, s32 slot) {
    return mc_state.res[port][slot];
}

s32 Mc_GetFreeClusters(s32 port, s32 slot) {
    s32 free_clusters;

    if (mc_state.free[port][slot] == 0 && mc_state.type[port][slot] == 0) {
        mc_state.err = 1;

        return -1;
    }

    free_clusters = mc_state.free[port][slot] - 2;
    if (free_clusters <= 0) {
        free_clusters = 0;
        mc_state.err = 30;
    }

    mc_state.err = 0;

    return free_clusters;
}

s32 Mc_GetCardType(s32 port, s32 slot) {
    return mc_state.type[port][slot];
}

s32 Mc_GetResult(void) {
    return mc_state.result;
}

s32 Mc_GetError(void) {
    return mc_state.err;
}

s32 Mc_CheckRoom(s32 port, s32 slot, u32 need) {
    s32 free_clusters = mc_state.free[port][slot] - 2;

    if (free_clusters <= 0) {
        mc_state.err = 30;

        return -1;
    }

    if ((u32)free_clusters < need) {
        mc_state.err = 31;

        return -2;
    }

    return need;
}

const s32 pad_unused[] = { 0, 0 };
