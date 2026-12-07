#include "game/sound.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"
#include "sdk/sifdev.h"

extern u8 se_cmd_queue[512];
extern SeDriverStatus se_driver_status;
extern u32 se_voice_status[16];
extern s32 se_cmd_reply_size;

void Se_FlushQueue(void) {
    s32 n = se_cmd_ptr - se_cmd_queue;

    if (n > 1) {
        SndDrv_CallWithData(SND_TARGET_SE, 1, n, se_cmd_reply_size, SE_CMD_QUEUE, se_cmd_queue);
        Se_ParseVoiceMap((u8 *)SndDrv_GetRecvBuffer());
    }

    se_cmd_queue[0] = 0;
    se_cmd_ptr = se_cmd_queue + 1;
    se_cmd_reply_size = 1;
}

void Se_SetSpuBase(s32 addr) {
    se_spu_heap.next = addr;
    se_spu_heap.start = addr;
}

void Se_SetMasterVolume(s32 volume) {
    SndDrv_Call1(SND_TARGET_SE, 1, SE_CMD_SET_VOLUME, volume & 0xFFFF);
}

void Se_StopGroup(s32 group) {
    SndDrv_Call1(SND_TARGET_SE, 1, SE_CMD_STOP_GROUP, group);
}

s32 Se_GetFlag(void) {
    return se_driver_status.unk_04;
}

s32 Se_ReadStatus(void) {
    s32 result;
    u8 *src;
    s32 i;
    u8 *dst;

    result = SndDrv_CallWithData(SND_TARGET_SE, 1, 0, 0xA0, SE_CMD_READ_STATUS, NULL);
    src = (u8 *)(u8 *)SndDrv_GetRecvBuffer();
    dst = (u8 *)&se_driver_status;
    for (i = 0; i < 160; i++) {
        *dst = *src;
        src = src + 1;
        dst = dst + 1;
    }

    return result;
}

/* The driver's reply: eight status words, one bit per sounding voice. */
#define SE_STATUS_SIZE (8 * sizeof(u32))

void Se_UpdateStatus(void) {
    s32 *reply;
    s32 bit;
    s32 i;
    s8 voice;
    SeVoice *entry;

    reply = SndDrv_GetRecvBuffer();
    SndDrv_CallWithData(SND_TARGET_SE, 1, 0, 0x20, SE_CMD_UPDATE_STATUS, NULL);
    /* One counter for all three loops: a copy helper with its own changes the registers. */
    for (i = 0; i < SE_STATUS_SIZE; i++) {
        ((u8 *)se_voice_status)[i] = ((u8 *)reply)[i];
    }

    for (i = 0; i < 8; i++) {
        for (bit = 0; bit < 32; bit++) {
            voice = se_state.voice_map[i][bit];
            if (!(0 > voice) && voice < 0x40) {
                if (se_state.voices[voice].state == SE_VOICE_PLAYING &&
                        !((1 << bit) & se_voice_status[se_state.ports[i].channel])) {
                    se_state.voices[voice].state = SE_VOICE_FREE;
                    se_state.voice_map[i][bit] = -1;
                }
            }
        }
    }

    for (i = 0; i < 64; i++) {
        entry = &se_state.voices[i];
        if (entry->state == SE_VOICE_PLAYING &&
                !((1 << entry->bit) & se_voice_status[se_state.ports[entry->port].channel])) {
            entry->state = SE_VOICE_FREE;
        }
    }
}

static void Se_CalcVoiceParam(s32 *out_a, s32 *out_b, s32 volume, s32 pan, s32 lim);

SeState se_state;
SeVoiceBatch se_voice_batch;
SeBankDma se_bank_dma;
s32 se_calc_vol_r;
s32 se_calc_vol_l;
u8 se_cmd_queue[512];
SeDriverStatus se_driver_status;
u32 se_voice_status[16];
s32 se_cmd_reply_size = 1;

void Se_SendVoiceParams(s32 count_in, SeVoiceParam *params) {
    SeVoiceParam *param;
    s32 left;
    s32 count;
    SeVoice *voice;
    SeVoice *voice_base;
    s16 *out;

    param = params;
    left = count_in;
    if (count_in > 0) {
        voice_base = se_state.voices - 0xA0;
        do {
            count = 0;
            memset(&se_voice_batch, 0, 0x1FC);
            out = se_voice_batch.param[0];
            while (count < 63 && left > 0) {
                voice = voice_base + 0xA0;
                if (voice->state == SE_VOICE_PLAYING) {
                    Se_CalcVoiceParam(
                            &se_calc_vol_l, &se_calc_vol_r, param->volume, -param->pan, 0x7FF);
                    count++;
                    out[0] = se_calc_vol_l;
                    out[63] = se_calc_vol_r;
                    out[126] = ((u16)voice->bit << 8) | (u16)se_state.ports[voice->port].channel;
                    out[189] = param->pitch;
                    se_voice_batch.count = count;
                    out++;
                }

                param++;
                voice_base++;
                left--;
            }

            if (count > 0) {
                SndDrv_CallWithData(SND_TARGET_SE, 0, 0x1FC, 0, SE_CMD_VOICES, &se_voice_batch);
            }
        } while (left > 0);
    }
}

static void Se_CalcVoiceParam(s32 *out_a, s32 *out_b, s32 volume, s32 pan, s32 lim) {
    s16 (*cos_fn)(s32);
    s16 (*sin_fn)(s32);

    if (volume > SE_VOLUME_MAX) {
        volume = SE_VOLUME_MAX;
    }

    if (volume < 0) {
        volume = 0;
    }

    if (pan > lim) {
        pan = lim;
    }

    if (pan < -lim) {
        pan = -lim;
    }

    sin_fn = Se_Sin;
    cos_fn = Se_Cos;
    if (pan >= 0) {
        *out_a = volume * cos_fn(pan) / 127;
        *out_b = volume * sin_fn(pan) / 127;
    } else {
        pan = -pan;
        *out_a = volume * cos_fn(pan) / 127;
        *out_b = -volume * sin_fn(pan) / 127;
    }
}

s32 Se_IsVoiceActive(s32 voice) {
    if (!(0 > voice) && voice < 0x40) {
        return ~se_state.voices[voice].state != 0;
    }

    return -1;
}

s32 Se_StopVoice(s32 voice) {
    SeVoice *entry;

    if (se_output.enabled == 0) {
        return -1;
    }

    if (voice < 0 || voice >= 64) {
        return -1;
    }

    entry = &se_state.voices[voice];
    if (entry->state != -1 && !(0 > entry->port) && entry->port < 8 && entry->bit >= 0) {
        Se_QueueCommand(2, 2, entry->bit, se_state.ports[entry->port].channel);
        entry->state = SE_VOICE_FREE;
        se_state.voice_map[entry->port][entry->bit] = -1;
    }

    return 0;
}

s32 Se_SetVoiceParams(s32 voice, s32 port, u8 param_a, u8 param_b, u8 loop) {
    SeVoice *entry;
    SePort *port_entry;

    if (se_output.enabled == 0) {
        return -1;
    }

    if (!(0 > voice) && voice < 0x40 && !(0 > port) && port < 8) {
        entry = &se_state.voices[voice];
        port_entry = &se_state.ports[port];
        if (port_entry->iop_addr == 0) {
            return -1;
        }

        Se_QueueCommand(
                1, 5, voice, port, param_a, param_b, (loop << 4) | ((u8)port_entry->channel & 0xF));
        entry->bit = -1;
        entry->port = port;
        entry->state = SE_VOICE_ALLOCATED;
    } else {
        return -1;
    }

    return voice;
}

s32 Se_ApplyEffect(s32 slot) {
    if (slot < 0 || slot > 4) {
        return 0;
    }

    se_state.effects[4] = se_state.effects[slot];

    return SndDrv_CallWithData(SND_TARGET_SE, 1, 0x20, 4, SE_CMD_EFFECT, &se_state.effects[4]);
}

s32 Se_FreeEffect(s32 slot) {
    SeEffectAttr *entry;

    if (slot < 0 || slot > 4) {
        return -1;
    }

    entry = &se_state.effects[slot];
    if (entry->id == -1) {
        return -1;
    }

    entry->id = -1;
    FlushCache(0);

    return 0;
}

s32 Se_RegisterEffect(s32 mode, s16 depth_l, s16 depth_r, s16 delay, s16 feedback, s32 id) {
    SeEffectAttr *entry = se_state.effects;
    s32 i;
    s32 slot;

    for (i = 0; i < 4; i++, entry++) {
        if (entry->id == -1) {
            slot = i;
            break;
        }
    }

    if (i >= 4) {
        return -2;
    }

    entry->id = id;
    entry->mode = mode | 0x100;
    entry->depth_l = depth_l;
    entry->depth_r = depth_r;
    entry->delay = delay;
    entry->feedback = feedback;
    entry->unk_14 = depth_l;
    entry->unk_16 = depth_r;
    FlushCache(0);

    return slot;
}

void Se_SetPortVolume(s32 port, s16 volume) {
    SndDrv_CallArgs(SND_TARGET_SE, 0, SE_CMD_PORT_VOLUME, se_state.ports[port].channel, volume);
}

s32 Se_FreePort(s32 port) {
    SePort *entry = &se_state.ports[port];

    if (entry->iop_addr != 0) {
        if (sceSifFreeSysMemory(entry->iop_addr) != 0) {
            return -1;
        }

        entry->iop_addr = 0;
        entry->size = 0;
    } else {
        return -1;
    }

    FlushCache(0);

    return 0;
}

s32 Se_BindBank(s32 port, s32 bank) {
    SeBank *bank_entry;
    SePort *port_entry;

    if (bank < 0 || bank >= 16) {
        return -1;
    }

    if (port < 0 || port >= 8) {
        return -1;
    }

    bank_entry = &se_state.banks[bank];
    if (bank_entry->channel < 0 || bank_entry->channel >= 8) {
        return -1;
    }

    port_entry = &se_state.ports[port];
    port_entry->bank = bank;
    port_entry->channel = bank_entry->channel;

    return -(SndDrv_CallArgs(SND_TARGET_SE, 1, SE_CMD_BIND_BANK, port_entry->channel,
                     port_entry->iop_addr) != 0);
}

s32 Se_PollTransfer(void) {
    if (Se_DmaStep() != 0) {
        se_port_upload_state = SE_UPLOAD_SETUP;

        return 0;
    }

    return 1;
}

s32 Se_UploadPort(s32 port, void *buf, u32 size) {
    SePort *entry;
    s32 result;

    result = -1;
    if (port < 0 || port >= 8) {
        return -1;
    }

    entry = &se_state.ports[port];
    switch (se_port_upload_state) {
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
        } else if (entry->size != size) {
            break;
        }

        entry->size = size;
        se_port_upload_state = SE_UPLOAD_WAIT_DMA;
    case SE_UPLOAD_WAIT_DMA:
        if (Se_DmaStep() != 0) {
            se_port_upload_state = SE_UPLOAD_BEGIN;
        } else {
            result = 0;
            break;
        }

    case SE_UPLOAD_BEGIN:
        if (Se_DmaBegin(entry->iop_addr, buf, entry->size) < 0) {
            se_port_upload_state = SE_UPLOAD_SETUP;
            break;
        }

        se_port_upload_state = SE_UPLOAD_WAIT_DONE;
    case SE_UPLOAD_WAIT_DONE:
        if (Se_DmaStep() != 0) {
            se_port_upload_state = SE_UPLOAD_SETUP;
            result = 1;
        } else {
            result = 0;
        }
    }

    FlushCache(0);

    return result;
}

s32 Se_FindFreePort(void) {
    SePort *entry = se_state.ports;
    s32 result = -1;
    s32 i;

    for (i = 0; i < 8; i++, entry++) {
        if (entry->iop_addr == 0) {
            result = i;
            break;
        }
    }

    return result;
}

s32 Se_SetBankSlot(s32 bank, s32 spu_addr) {
    SeBank *entry;

    if (bank < 0 || bank >= 16) {
        return -1;
    }

    entry = &se_state.banks[bank];
    entry->spu_addr = spu_addr;

    return 0;
}

s32 Se_UnloadBank(s32 bank) {
    u32 addr;
    s8 port;
    s32 count;
    SeVoice *voice;
    SeBank *entry;
    s32 i;

    if (bank < 0 || bank >= 16) {
        return -1;
    }

    voice = se_state.voices;
    count = 0x40;
    while (count--) {
        if (voice->state != -1) {
            port = voice->port;
            if (0 > port) {
            } else if (port < 8 && se_state.ports[port].bank == bank) {
                se_state.voice_map[port][voice->bit] = -1;
                voice->state = SE_VOICE_FREE;
                voice->port = -1;
                voice->bit = -1;
            }
        }

        voice++;
    }

    count = 8;
    while (count--) {
        if (se_state.ports[count].bank == bank) {
            se_state.ports[count].bank = -1;
        }
    }

    entry = &se_state.banks[bank];
    SndDrv_Call1(SND_TARGET_SE, 1, SE_CMD_STOP_GROUP, entry->channel);
    SndDrv_CallArgs(SND_TARGET_SE, 0, SE_CMD_UNLOAD, entry->channel, 0);
    if (se_spu_heap.next == entry->spu_addr + entry->spu_size) {
        se_spu_heap.next = entry->spu_addr;
    }

    entry->spu_addr = 0;
    entry->spu_size = 0;
    if (entry->unk_04 != 0) {
        if (sceSifFreeSysMemory(entry->unk_04) != 0) {
            return -1;
        }

        entry->unk_04 = 0;
    }

    if (entry->iop_addr != 0) {
        if (sceSifFreeSysMemory(entry->iop_addr) != 0) {
            return -1;
        }

        entry->iop_addr = 0;
    }

    se_spu_heap.next = 0x5010;
    entry = se_state.banks;
    i = 0;
    do {
        addr = entry->spu_addr;
        if (se_spu_heap.next <= addr) {
            se_spu_heap.next = addr + entry->spu_size;
        }

        i++;
        entry++;
    } while (i < 16);

    FlushCache(0);

    return 0;
}

s32 Se_SetChannel(s32 channel, s32 bank, s32 param) {
    SeBank *entry;

    if (channel < 0 || channel >= 16) {
        return -1;
    }

    if (bank < 0 || bank >= 16) {
        return -1;
    }

    entry = &se_state.banks[bank];
    entry->channel = channel;

    return -(SndDrv_CallArgs(SND_TARGET_SE, 1, SE_CMD_SET_CHANNEL, entry->channel, entry->spu_addr,
                     entry->iop_addr, param) != 0);
}

s32 Se_WaitDma(void) {
    if (sceSifDmaStat(se_bank_dma.dma_id) >= 0) {
        return 1;
    }

    if (!SndDrv_CallArgs(SND_TARGET_SE, 1, SE_CMD_DMA_WAIT, 0, 0)) {
        return 1;
    }

    if (!SndDrv_CallArgs(SND_TARGET_SE, 1, SE_CMD_DMA_WAIT, 1, 0)) {
        return 1;
    }

    se_bank_dma.state = SE_BANK_DMA_SETUP;

    return 0;
}

s32 Se_TransferBank(s32 bank, void *buf, u32 size) {
    u32 chunk;
    SeBank *entry;
    s32 result;
    u32 addr;
    u32 next;
    s32 written;

    result = -1;
    if (se_bank_dma.iop_buf[0] == 0) {
        return result;
    }

    if (bank < 0 || bank >= 0x10) {
        return -1;
    }

    entry = &se_state.banks[bank];
    switch (se_bank_dma.state) {
    case SE_BANK_DMA_SETUP:
        size = (size + 0xF) & ~0xF;
        se_bank_dma.remaining = size;
        entry->spu_size += size;
        if (entry->spu_addr == 0) {
            entry->spu_addr = se_spu_heap.next;
        }

        addr = entry->spu_addr;
        next = se_spu_heap.next;
        if ((u32)next <= addr) {
            se_spu_heap.next = addr;
            se_spu_heap.next += size;
        } else if (next < addr + size) {
            se_spu_heap.next = addr + size;
        }

        se_bank_dma.spu_addr = entry->spu_addr;
        if (0x1F8800 - entry->spu_addr >= (u32)size) {
            se_sif_dma.src = (uptr)buf;
            se_sif_dma.u.attr = 0;
            se_bank_dma.state = SE_BANK_DMA_SET_CHUNK;
            result = 0;
        }

        break;
    case SE_BANK_DMA_SET_CHUNK:
        se_sif_dma.size = (se_bank_dma.remaining > se_bank_dma.chunk) ? se_bank_dma.chunk
                                                                      : se_bank_dma.remaining;
        se_sif_dma.dest = se_bank_dma.iop_buf[entry->dma_index];
        se_bank_dma.state = SE_BANK_DMA_WAIT_IOP_BUF;
    case SE_BANK_DMA_WAIT_IOP_BUF:
        switch (SndDrv_CallArgs(SND_TARGET_SE, 1, SE_CMD_DMA_WAIT, entry->dma_index, 0)) {
        case 1:
            se_bank_dma.state = SE_BANK_DMA_START;
            break;
        case 0:
            return 0;
        }

    case SE_BANK_DMA_START:
        se_bank_dma.dma_id = sceSifSetDma(&se_sif_dma, 1);
        if (se_bank_dma.dma_id == 0) {
            se_bank_dma.state = SE_BANK_DMA_SETUP;
            break;
        }

        se_bank_dma.state = SE_BANK_DMA_WAIT_SIF;
    case SE_BANK_DMA_WAIT_SIF:
        if (sceSifDmaStat(se_bank_dma.dma_id) >= 0) {
            result = 0;
            break;
        }

        se_bank_dma.state = SE_BANK_DMA_TRANSFER;
    case SE_BANK_DMA_TRANSFER:
        chunk = se_sif_dma.size;
        written = SndDrv_CallArgs(SND_TARGET_SE, 1, SE_CMD_TRANSFER, entry->dma_index, 0,
                se_bank_dma.iop_buf[entry->dma_index], se_bank_dma.spu_addr, chunk);
        if (-(written != ((chunk + 0x3F) & ~0x3F)) < 0) {
            se_bank_dma.state = SE_BANK_DMA_SETUP;
            break;
        }

        se_sif_dma.src = (s32)se_sif_dma.src + se_sif_dma.size;
        se_bank_dma.spu_addr += se_sif_dma.size;
        se_bank_dma.remaining -= se_sif_dma.size;
        if ((s32)se_bank_dma.remaining > 0) {
            result = 0;
            se_bank_dma.state = SE_BANK_DMA_SET_CHUNK;
            break;
        }

        se_bank_dma.state = SE_BANK_DMA_WAIT_DRIVER;
    case SE_BANK_DMA_WAIT_DRIVER:
        switch (SndDrv_CallArgs(SND_TARGET_SE, 1, SE_CMD_DMA_WAIT, entry->dma_index, 0)) {
        case 1:
            se_bank_dma.state = SE_BANK_DMA_DONE;
            break;
        case 0:
            return 0;
        }

    case SE_BANK_DMA_DONE:
    case SE_BANK_DMA_DONE_B:
        se_bank_dma.state = SE_BANK_DMA_SETUP;
        result = 1;
        break;
    }

    FlushCache(0);

    return result;
}

s32 Se_AllocIopHeap(void) {
    if (se_bank_dma.iop_buf[0] != 0) {
        return -1;
    }

    se_bank_dma.chunk = 0x80000;
loop_3:
    se_bank_dma.chunk = se_bank_dma.chunk >> 1;
    se_bank_dma.iop_buf[0] = sceSifAllocIopHeap(se_bank_dma.chunk);
    if ((se_bank_dma.iop_buf[0] == 0) && (se_bank_dma.chunk < 0x4000U)) {
        return -1;
    }

    if (se_bank_dma.iop_buf[0] != 0) {
        se_bank_dma.iop_buf[1] = 0;
        se_bank_dma.dma_id = -1;
        se_bank_dma.state = SE_BANK_DMA_SETUP;
        se_bank_dma.spu_addr = 0;

        return 0;
    }

    goto loop_3;
}

s32 Se_PollTransferB(void) {
    if (Se_DmaStep() != 0) {
        se_bank_upload_state = SE_UPLOAD_SETUP;

        return 0;
    }

    return 1;
}
