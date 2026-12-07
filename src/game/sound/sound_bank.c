#include "game/sound.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"

s32 SndBank_LoadStep(StamBlock *block, u32 group) {
    StamBlock *block2;
    StamBlock *block3;
    s32 result;
    s32 step;
    SndBankLoad *load;
    s32 size0, size1, size2;

    load = &snd_bank_loads[group];
    block2 = (StamBlock *)((u8 *)block + block->next);
    block3 = (StamBlock *)((u8 *)block2 + block2->next);
    size0 = block->size;
    size1 = block2->size;
    size2 = block3->size;
    if (size0 == 0 || size1 == 0 || size2 == 0) {
        return -1;
    }

    result = -1;
    switch (load->state) {
    case 0:
        step = SndBank_IopTransferC(block, group);
        if (step == 1) {
            load->state = 1;
        } else if (step == 0) {
            result = 0;
            break;
        } else {
            break;
        }

    case 1:
        step = SndBank_IopTransferB(block2, group);
        if (step == 1) {
            load->state = 2;
        } else if (step == 0) {
            result = 0;
            break;
        } else {
            break;
        }

    case 2:
        if (Se_SetChannel(group, snd_state.bank[group], 0) == -1) {
            break;
        }

        load->state = 3;
    case 3:
        step = SndBank_IopTransferA(block3, group);
        if (step == 1) {
            load->state = 4;
        } else if (step == 0) {
            result = 0;
            break;
        } else {
            break;
        }

    case 4:
        if (Se_BindBank(snd_state.port[group], snd_state.bank[group]) == -1) {
            break;
        }

        load->state = 5;
    case 5:
        load->state = 0;
        result = 1;
        break;
    default:
        load->state = 0;
        break;
    }

    return result;
}

s32 SndBank_IopTransferA(StamBlock *block, u32 group) {
    s32 result;
    s32 step;
    s8 *data;

    result = -1;
    switch (snd_upload.state) {
    case SND_UPLOAD_SETUP:
        if (group >= 4) {
            break;
        }

        snd_state.port[group] = Se_FindFreePort();
        if (snd_state.port[group] == -1) {
            break;
        }

        if ((u32)block->size > 262144) {
            break;
        }

        snd_upload.remaining = block->size;
        snd_upload.state = SND_UPLOAD_COPY;
        snd_upload.offset = 0;
        snd_upload.size = 0;
    case SND_UPLOAD_COPY:
        data = (s8 *)Stam_GetData(block);
        snd_upload.size = snd_upload.remaining;
        memcpy(snd_upload_buf, data, snd_upload.size);
        FlushCache(0);
        snd_upload.state = SND_UPLOAD_TRANSFER;
    case SND_UPLOAD_TRANSFER:
        step = Se_UploadPort(snd_state.port[group], snd_upload_buf, snd_upload.size);
        if (step == 1) {
            snd_upload.state = SND_UPLOAD_DONE;
        } else if (step == 0) {
            result = 0;
            break;
        } else {
            snd_upload.state = SND_UPLOAD_SETUP;
            break;
        }

    case SND_UPLOAD_DONE:
        snd_upload.state = SND_UPLOAD_SETUP;
        result = 1;
        break;
    default:
        snd_upload.state = SND_UPLOAD_SETUP;
        break;
    }

    FlushCache(0);

    return result;
}

s32 SndBank_IopTransferB(StamBlock *block, u32 group) {
    s32 step;
    s32 result;
    u32 size;
    s8 *data;

    result = -1;
    switch (snd_upload.state) {
    case SND_UPLOAD_SETUP:
        if (group >= 4 || snd_state.bank[group] == -1) {
            break;
        }

        snd_upload.remaining = block->size;
        snd_upload.state = SND_UPLOAD_COPY;
        snd_upload.offset = 0;
        snd_upload.size = 0;
    case SND_UPLOAD_COPY:
        data = (s8 *)Stam_GetData(block) + snd_upload.offset;
        snd_upload.size = (snd_upload.remaining > 262144) ? 0x40000 : snd_upload.remaining;
        Se_SetBankSlot(snd_state.bank[group], snd_state.spu_addr[group] + snd_upload.offset);
        if (snd_upload.size > 4096) {
            FlushCache(0);
            Dma_SprCopy(snd_upload_buf, data, ((snd_upload.size + 0xF) & ~0xF) >> 4);
        } else {
            memcpy(snd_upload_buf, data, snd_upload.size);
        }

        FlushCache(0);
        result = 0;
        snd_upload.state = SND_UPLOAD_TRANSFER;
        break;
    case SND_UPLOAD_TRANSFER:
        step = Se_TransferBank(snd_state.bank[group], snd_upload_buf, snd_upload.size);
        if (step == 1) {
            snd_upload.state = SND_UPLOAD_DONE;
            goto three;
        }

        if (step == 0) {
            result = 0;
            break;
        }

        snd_upload.state = SND_UPLOAD_SETUP;
        break;
    case SND_UPLOAD_DONE:
three:
        snd_upload.remaining = snd_upload.remaining - (size = snd_upload.size);
        snd_upload.offset += size;
        if (snd_upload.remaining != 0) {
            result = 0;
            snd_upload.state = SND_UPLOAD_COPY;
        } else {
            snd_upload.state = SND_UPLOAD_SETUP;
            result = 1;
            Se_SetBankSlot(snd_state.bank[group], snd_state.spu_addr[group]);
        }

        break;
    default:
        snd_upload.state = SND_UPLOAD_SETUP;
        break;
    }

    FlushCache(0);

    return result;
}
