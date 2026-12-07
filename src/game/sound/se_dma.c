#include "game/sound.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"
#include "sdk/sifdev.h"

/* PORTING: this va_list walks the EE calling convention's argument area (Se_QueueCommand). A host
   uses <stdarg.h> va_start/va_arg. */
typedef char *va_list;

sceSifDmaData se_sif_dma;
SeUpload se_upload;
SeOutput se_output;
SeSpuHeap se_spu_heap;
s32 se_bank_upload_state;
s32 se_port_upload_state;
u8 *se_cmd_ptr;

s16 se_sine_table[] = { 0, 0xca, 0x195, 0x25f, 0x32a, 0x3f4, 0x4be, 0x588, 0x652, 0x71c, 0x7e5,
    0x8ae, 0x976, 0xa3f, 0xb06, 0xbce, 0xc95, 0xd5b, 0xe21, 0xee6, 0xfab, 0x106f, 0x1133, 0x11f6,
    0x12b8, 0x1379, 0x143a, 0x14fa, 0x15b9, 0x1677, 0x1734, 0x17f1, 0x18ac, 0x1967, 0x1a20, 0x1ad9,
    0x1b90, 0x1c46, 0x1cfc, 0x1db0, 0x1e63, 0x1f14, 0x1fc5, 0x2074, 0x2122, 0x21cf, 0x227a, 0x2324,
    0x23cd, 0x2474, 0x251a, 0x25bf, 0x2661, 0x2703, 0x27a3, 0x2841, 0x28de, 0x2979, 0x2a12, 0x2aaa,
    0x2b41, 0x2bd5, 0x2c68, 0x2cf9, 0x2d88, 0x2e16, 0x2ea1, 0x2f2b, 0x2fb3, 0x3039, 0x30be, 0x3140,
    0x31c1, 0x323f, 0x32bc, 0x3336, 0x33af, 0x3425, 0x349a, 0x350c, 0x357c, 0x35ea, 0x3657, 0x36c1,
    0x3728, 0x378e, 0x37f2, 0x3853, 0x38b2, 0x390f, 0x396a, 0x39c2, 0x3a18, 0x3a6c, 0x3abe, 0x3b0d,
    0x3b5a, 0x3ba4, 0x3bed, 0x3c33, 0x3c76, 0x3cb8, 0x3cf6, 0x3d33, 0x3d6d, 0x3da5, 0x3dda, 0x3e0d,
    0x3e3d, 0x3e6b, 0x3e97, 0x3ec0, 0x3ee6, 0x3f0a, 0x3f2c, 0x3f4b, 0x3f68, 0x3f82, 0x3f9a, 0x3faf,
    0x3fc2, 0x3fd2, 0x3fe0, 0x3feb, 0x3ff4, 0x3ffa, 0x3ffe, 0x3fff };

s32 Se_UploadBank(s32 bank, void *buf, u32 size) {
    SeBank *entry;
    s32 result = -1;

    if (bank < 0 || bank >= 16) {
        return -1;
    }

    entry = &se_state.banks[bank];
    switch (se_bank_upload_state) {
    case SE_UPLOAD_SETUP:
        size = (size + 15) & ~15;
        if (entry->iop_addr == 0) {
            entry->iop_addr = sceSifAllocIopHeap(size);
            if (entry->iop_addr == 0) {
                break;
            }

            if (entry->iop_addr + size > 0x1FFFFF) {
                break;
            }
        } else if (entry->iop_size != size) {
            break;
        }

        entry->iop_size = size;
        se_bank_upload_state = SE_UPLOAD_WAIT_DMA;
    case SE_UPLOAD_WAIT_DMA:
        if (Se_DmaStep() != 0) {
            se_bank_upload_state = SE_UPLOAD_BEGIN;
        } else {
            result = 0;
            break;
        }

    case SE_UPLOAD_BEGIN:
        if (Se_DmaBegin(entry->iop_addr, buf, entry->iop_size) < 0) {
            se_bank_upload_state = SE_UPLOAD_SETUP;
            break;
        }

        se_bank_upload_state = SE_UPLOAD_WAIT_DONE;
    case SE_UPLOAD_WAIT_DONE:
        if (Se_DmaStep() != 0) {
            se_bank_upload_state = SE_UPLOAD_SETUP;
            result = 1;
        } else {
            result = 0;
        }
    }

    FlushCache(0);

    return result;
}

s32 Se_FindFreeBank(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (se_state.banks[i].iop_addr == 0) {
            break;
        }
    }

    if (i >= 16) {
        return -1;
    }

    return i;
}

void Se_SendCommand(u32 core, u32 voice) {
    u32 mask[2] = { 0 };

    mask[core & 1] = 1 << (voice % 24);
    SndDrv_CallArgs(SND_TARGET_SE, 1, SE_CMD_SEND, mask[0], mask[1]);
}

void Se_Stop(void) {
    if (se_output.enabled != 0) {
        SndDrv_Call(SND_TARGET_SE, 1, SE_CMD_OUTPUT_OFF);
    }

    se_output.unk_04 = 0;
    SndDrv_Call1(SND_TARGET_SE, 1, SE_CMD_RESET, 0);
    if (se_output.enabled != 0) {
        SndDrv_Call(SND_TARGET_SE, 1, SE_CMD_OUTPUT_ON);
    }
}

void Se_Start(void) {
    if (se_output.enabled != 1) {
        SndDrv_Call(SND_TARGET_SE, 1, SE_CMD_OUTPUT_ON);
        se_output.enabled = 1;
    }
}

s32 Se_DmaStep(void) {
    if (se_upload.busy == 0) {
        return 1;
    }

    if (sceSifDmaStat(se_upload.dma_id) >= 0) {
        return 0;
    }

    SndDrv_CallArgs(SND_TARGET_SE, 1, SE_CMD_DMA_STEP, se_upload.iop_addr, se_upload.size);
    se_upload.remaining -= se_upload.size;
    if (se_upload.remaining <= 0) {
        se_upload.busy = 0;

        return 1;
    }

    se_upload.src += 0x4000;
    se_upload.iop_addr += 0x4000;
    if (se_upload.remaining > 0x4000) {
        se_upload.size_aligned = 0x4000;
        se_upload.size = 0x4000;
    } else {
        se_upload.size_aligned = se_upload.remaining;
        se_upload.size = se_upload.remaining;
        se_upload.size_aligned = (se_upload.size_aligned + 0xF) & ~0xF;
    }

    se_sif_dma.u.attr = 0;
    se_sif_dma.src = se_upload.src;
    se_sif_dma.dest = se_spu_heap.iop_buf;
    se_sif_dma.size = se_upload.size_aligned;
    FlushCache(0);
    se_upload.dma_id = sceSifSetDma(&se_sif_dma, 1);

    return 0;
}

s32 Se_DmaBegin(u32 iop_addr, void *src, s32 size) {
    se_upload.src = (sptr)src;
    se_upload.iop_addr = iop_addr;
    se_upload.busy = 1;
    se_upload.remaining = size;
    if ((u32)size > 16384) {
        se_upload.size_aligned = 0x4000;
        se_upload.size = 0x4000;
    } else {
        se_upload.size_aligned = size;
        se_upload.size = size;
        se_upload.size_aligned = (se_upload.size_aligned + 0xF) & ~0xF;
    }

    se_sif_dma.u.attr = 0;
    se_sif_dma.src = se_upload.src;
    se_sif_dma.dest = se_spu_heap.iop_buf;
    se_sif_dma.size = se_upload.size_aligned;
    FlushCache(0);
    se_upload.dma_id = sceSifSetDma(&se_sif_dma, 1);
    if (se_upload.dma_id == 0) {
        return -1;
    }

    return 0;
}

s32 Se_Init(void) {
    SeEffectAttr *effect;
    s32 i;
    SeBank *bank;
    SePort *port;
    SeVoice *voice;
    s8(*map_row)[32];
    s32 j;

    SndDrv_Call(SND_TARGET_SE, 1, SE_CMD_INIT);
    se_output.volume = 0x3FFF;
    SndDrv_CallArgs(SND_TARGET_SE, 1, SE_CMD_SET_VOLUME, se_output.volume, se_output.volume);
    se_spu_heap.unk_00 = 0;
    se_spu_heap.iop_buf = SndDrv_CallArgs(SND_TARGET_SE, 1, SE_CMD_ALLOC_HEAP);
    se_spu_heap.next = 0x5010;
    se_spu_heap.start = 0x5010;
    se_output.unk_04 = 1;
    se_output.enabled = 0;
    bank = se_state.banks;
    i = 16;
    while (i--) {
        bank->iop_addr = bank->unk_04 = bank->spu_addr = 0;
        bank->spu_size = 0;
        bank->channel = 15 - i;
        bank++;
    }

    port = se_state.ports;
    i = 8;
    while (i--) {
        port->iop_addr = 0;
        port->size = port->channel = 7 - i;
        port->bank = -1;
        port++;
    }

    voice = se_state.voices;
    i = 64;
    while (i--) {
        voice->bit = voice->port = voice->state = SE_VOICE_FREE;
        voice++;
    }

    effect = se_state.effects;
    i = 4;
    while (i--) {
        effect->id = -1;
        effect->feedback = 0;
        effect->delay = 0;
        effect->mode = effect->depth_l = effect->depth_r = 0;
        effect++;
    }

    map_row = se_state.voice_map;
    i = 8;
    while (i--) {
        for (j = 0; j < 32; j++) {
            (*map_row)[j] = -1;
        }

        map_row++;
    }

    se_upload.busy = 0;
    bzero(&se_bank_dma, 0x1C);
    se_cmd_ptr = &se_cmd_queue[1];
    se_bank_upload_state = SE_UPLOAD_SETUP;
    se_port_upload_state = SE_UPLOAD_SETUP;
    se_cmd_queue[0] = 0;
    FlushCache(0);

    return 0;
}

void Se_ParseVoiceMap(u8 *data) {
    s32 count = *data;
    u8 *p = data + 1;

    while (count--) {
        u8 voice = p[0];
        u8 port = p[1];
        s8 bit = p[2];
        SeVoice *entry = &se_state.voices[voice];

        p += 3;
        if (bit >= 0) {
            entry->port = port;
            entry->bit = bit;
            entry->state = SE_VOICE_PLAYING;
            se_state.voice_map[port][entry->bit] = voice;
        } else {
            entry->state = SE_VOICE_FREE;
            entry->port = -1;
        }
    }
}

void Se_QueueCommand(u8 cmd, s32 count, ...) {
    s32 i;
    va_list ap;

    ap = (char *)__builtin_next_arg(count) -
         (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    *se_cmd_ptr++ = cmd;
    if (cmd == 1) {
        se_cmd_reply_size += 3;
    }

    {
        i = count;
        while (i--) {
            if (se_cmd_ptr >= &se_cmd_queue[512]) {
                break;
            }

            ap += 8;
            *se_cmd_ptr++ = *(s32 *)(ap - 8);
        }
    }
    se_cmd_queue[0]++;
}

s16 Se_Cos(s32 angle) {
    s32 pos;
    s32 idx;
    s32 weight;
    s16 base;

    angle += 0x200;
    if (angle > 0x7FF) {
        angle -= 0x800;
    }

    pos = angle & 0x1FF;
    idx = pos >> 2;
    weight = 4 - pos % 4;
    switch (angle / 0x200) {
    case 0:
        if (idx < 0x7F) {
            base = se_sine_table[idx + 1];

            return base + weight * (se_sine_table[idx] - base) / 4;
        }

        return se_sine_table[127];
    case 1:
        if (idx > 0) {
            base = se_sine_table[0x7F - idx];

            return base + weight * (se_sine_table[0x80 - idx] - base) / 4;
        }

        return se_sine_table[127];
    case 2:
        if (idx < 0x7F) {
            base = se_sine_table[idx + 1];

            return -(base + weight * (se_sine_table[idx] - base) / 4);
        }

        return -se_sine_table[127];
    case 3:
        if (idx > 0) {
            base = se_sine_table[0x7F - idx];

            return -(base + weight * (se_sine_table[0x80 - idx] - base) / 4);
        }

        return -se_sine_table[127];
    }

    return 0;
}

s16 Se_Sin(s32 angle) {
    s32 pos = angle & 0x1FF;
    s32 idx = pos >> 2;
    s32 weight = 4 - pos % 4;
    s16 base;

    switch (angle / 512) {
    case 0:
        if (idx < 0x7F) {
            base = se_sine_table[idx + 1];

            return base + weight * (se_sine_table[idx] - base) / 4;
        }

        return se_sine_table[127];
    case 1:
        if (idx > 0) {
            base = se_sine_table[0x7F - idx];

            return base + weight * (se_sine_table[0x80 - idx] - base) / 4;
        }

        return se_sine_table[127];
    case 2:
        if (idx < 0x7F) {
            base = se_sine_table[idx + 1];

            return -(base + weight * (se_sine_table[idx] - base) / 4);
        }

        return -se_sine_table[127];
    case 3:
        if (idx > 0) {
            base = se_sine_table[0x7F - idx];

            return -(base + weight * (se_sine_table[0x80 - idx] - base) / 4);
        }

        return -se_sine_table[127];
    }

    return 0;
}
