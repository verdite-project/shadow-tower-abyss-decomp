#include "game/map.h"
#include "game/player.h"
#include "game/sound.h"
#include "obj3d.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"
#include "sdk/libsdr.h"
#include "game/file_hash.h"

u8 snd_upload_buf[0x40000];
SndBankUpload snd_upload;
SndBankLoad snd_bank_loads[4];
SeVoiceParam snd_voice_params[63];
SndLoadCtl snd_load;
SndState snd_state;
SndCh snd_channels[64];
SndSeDef snd_se_defs[SND_SE_MAX];
u8 snd_bank_loaded[4];
SndCh *snd_request;
s32 sound_unused_b;
s32 sound_unused_a;
f32 snd_default_inner_radius;
f32 snd_default_falloff;
StamChunk **snd_system_bank_file;

void Snd_LoadBankWrap(MapObjArea *area) {
    Snd_LoadBank(area);
}

s32 Snd_CountActiveVoices(void) {
    s32 i;
    s32 count = 0;

    for (i = 0; i < 64; i++) {
        if (Se_IsVoiceActive(i) == 1) {
            count++;
        }
    }

    return count;
}

void SndCh_StopAllUnlooped(void) {
    s32 i;

    for (i = 0; i < 63; i++) {
        if (snd_channels[i].active && !snd_channels[i].looped) {
            snd_channels[i].state = SND_CH_STOPPING;
        }
    }
}

void SndCh_ResumePaused(void) {
    s32 i;

    for (i = 0; i < 63; i++) {
        if (snd_channels[i].active && snd_channels[i].looped &&
                snd_channels[i].state == SND_CH_PAUSED) {
            snd_channels[i].restart = 1;
            snd_channels[i].state = SND_CH_RESUMING;
            snd_channels[i].fade = 0;
        }
    }
}

void SndCh_PauseAll(void) {
    s32 i;

    for (i = 0; i < 63; i++) {
        if (snd_channels[i].active && snd_channels[i].looped &&
                snd_channels[i].state != SND_CH_STOPPING) {
            snd_channels[i].saved_state = snd_channels[i].state;
            snd_channels[i].state = SND_CH_PAUSED;
        }
    }
}

void Snd_StopAll(void) {
    s32 i;

    Snd_FadeOutBgm();
    SndEmit_StopAllB();
    for (i = 0; i < 63; i++) {
        if (snd_channels[i].active) {
            snd_channels[i].state = SND_CH_STOPPING;
        }
    }
}

void Snd_Shutdown(void) {
    s32 group;

    if (snd_state.bgm_playing != 0) {
        snd_state.bgm_playing = 0;
        do {
        } while (Bgm_Stop() == 0);
    }

    SndEmit_KillAll();
    group = 0;
    do {
        Se_StopGroup(group);
        group += 1;
    } while (group < 4);
}

s32 Snd_IsBankLoaded(u32 group) {
    if (group >= 4) {
        return 0;
    }

    return snd_bank_loaded[group];
}

void Snd_SetBgmBankRequested(void) {
    snd_state.bgm_bank_requested = 1;
}

void SndCh_OffsetPositions(Vec *offset) {
    s32 count = 0x3F;
    SndCh *ch = snd_channels;

    while (count--) {
        if (ch->active && !ch->pos_base && !ch->attach_pos) {
            sceVu0AddVector(&ch->pos, &ch->pos, offset);
        }

        ch++;
    }
}

s32 Snd_UpdateArea(void) {
    s32 result;

    result = 0;
    if (player_area_id == 0) {
        if (snd_state.bank_area_group > 0) {
            u8 *region = mem_regions.base[1];
            s32 offset = snd_bank_loads[1].offset;

            if (offset != 0) {
                SndBank_UnregisterSet(&((StamChunk *)(region + offset))->block, 1);
            } else {
                goto skip;
            }

            snd_bank_loaded[1] = 0;
        }

skip:
        snd_state.bank_area_group = 0;

        return 0;
    }

    if (player_area_id / 10 != snd_state.bank_area_group) {
        Snd_FadeOutBgm();
        if (snd_state.bank_area_group > 0) {
            SndBank_UnregisterSet(
                    &((StamChunk *)(mem_regions.base[1] + snd_bank_loads[1].offset))->block, 1);
            snd_bank_loaded[1] = 0;
        }

        snd_state.bgm_bank_requested = 0;
        snd_state.bank_area_group = player_area_id / 10;
        if (snd_load.flags[1].f.requested) {
            Snd_CancelBankLoad(1);
        }

        if (snd_load.flags[2].f.requested) {
            Snd_CancelBankLoad(2);
        }

        MapSe_Request(player_area_id, 0);
        if (player_map_area != NULL) {
            Snd_LoadBank(*player_map_area);
        }

        result = 1;
    }

    if (player_area_id != snd_state.emitter_area_id) {
        if (snd_state.emitter_area_id > 0) {
            if (result != 0) {
                SndEmit_KillAll();
            } else {
                SndEmit_StopAllB();
            }

            SndEmit_SpawnFromMap(*player_map_area);
        }

        snd_state.emitter_area_id = player_area_id;
        result = (result > 0) ? result : 2;
    }

    return result;
}

void Snd_QueuePortVolume(void) {
    snd_state.port_volume_pending = 1;
}

void Snd_SetAllPortVolume(s32 volume) {
    s32 i;

    snd_state.port_volume_pending = 0;
    for (i = 0; i < 4; i++) {
        Se_SetPortVolume(i, volume);
    }
}

void Snd_SetSeVolume(s32 volume) {
    snd_state.se_volume = volume & SE_VOLUME_MAX;
}

void Snd_SetBgmVolume(s32 volume) {
    u16 drv_volume;

    snd_state.bgm_volume = volume & 0x7F;
    drv_volume = (snd_state.bgm_volume * 0x81) & 0xFFFF;
    Strm_SetVolume(drv_volume);
    if (snd_state.bgm_playing != 0) {
        Bgm_SetVolume(drv_volume, drv_volume);
    }
}

void Snd_SetBankArea(s32 area_id) {
    snd_state.bank_area_id = area_id;
}

void Snd_SetBank2Offset(s32 offset, s32 unused) {
    snd_bank_loads[2].offset = offset;
}

void Snd_SetBank1Offset(s32 offset, s32 unused) {
    snd_bank_loads[1].offset = offset;
}

#define SCAN()                                                \
    {                                                         \
        s32 j;                                                \
        for (j = 0; j < 4; j++) {                             \
            if (!(snd_load.flags[j].f.requested != 0) == 0) { \
                snd_load.pending = 1;                         \
                break;                                        \
            }                                                 \
        }                                                     \
    }
#define FAIL(F)                   \
    {                             \
        snd_load.pending = 0;     \
        F.f.requested = 0;        \
        F.f.channels_stopped = 0; \
        SCAN();                   \
        return -1;                \
    }
#define DONE(F)                \
    snd_load.loading = 0;      \
    snd_load.pending = 0;      \
    F.f.header_registered = 0; \
    F.f.requested = 0;         \
    F.f.channels_stopped = 0;  \
    SCAN();

static inline s32 Snd_UploadIdleInline(void) {
    if (Se_PollTransferB()) {
        return 0;
    }

    if (Se_WaitDma()) {
        return 0;
    }

    if (Se_PollTransfer()) {
        return 0;
    }

    snd_upload.state = SND_UPLOAD_SETUP;

    return 1;
}

static inline Obj3D *Snd_HandObjectInline(void) {
    ActorCtl *ctl = &player_actor->body->ctl;

    /* flags.f.left_hand read as the byte's bit 0: the bitfield read compiles to other code. */
    return (ctl->status->flags.b & 1) == 0 ? ctl->weapon_r_obj : ctl->weapon_l_obj;
}

s32 Snd_UpdateBankLoad(void) {
    s32 unused;
    s32 step;
    Obj3D *hand_obj;
    StamBlock *header;
    StamBlock *data;
    s32 volume;

    if (snd_load.pending == 0) {
        return 1;
    }

    if (snd_load.reset_pending != 0) {
        if (Snd_UploadIdleInline()) {
            snd_load.reset_pending = 0;
            snd_load.loading = 0;
        } else {
            return 0;
        }
    }

    if (snd_load.loading == 0 && (snd_load.flags[3].f.requested)) {
        if (!snd_load.flags[3].f.channels_stopped) {
            SndCh_StopGroup(3);
            snd_load.flags[3].f.channels_stopped = 1;

            return 0;
        }

        hand_obj = Snd_HandObjectInline();
        if (hand_obj == NULL || *hand_obj->mdl == NULL) {
            snd_load.flags[3].f.requested = 0;

            return -1;
        }

        if (snd_bank_loads[3].offset == 0) {
            FAIL(snd_load.flags[3]);
        }

        if (SndBank_RegisterSet(
                    (StamChunk *)((*(*hand_obj->mdl)->res)->file->addr + snd_bank_loads[3].offset),
                    3) == -1) {
            FAIL(snd_load.flags[3]);
        }

        snd_load.loading = 1;
        snd_load.flags[3].f.header_registered = 1;

        return 0;
    }

    if (snd_load.loading != 0 && snd_load.flags[3].f.header_registered) {
        hand_obj = Snd_HandObjectInline();
        header = &((StamChunk *)((*(*hand_obj->mdl)->res)->file->addr + snd_bank_loads[3].offset))
                          ->block;
        if (header == NULL) {
            FAIL(snd_load.flags[3]);
        }

        data = (StamBlock *)((u8 *)header + header->next);
        if (data == NULL) {
            FAIL(snd_load.flags[3]);
        }

        step = SndBank_LoadStep(data, 3);
        if (step == 1) {
            DONE(snd_load.flags[3]);
            snd_bank_loaded[3] = 1;
            volume = Option_GetSeLevel() * 2;
            if (volume > 0x7F) {
                volume = 0x7F;
            }

            Se_SetPortVolume(snd_state.port[3], volume);
        } else {
            return -(step == -1);
        }
    }

    if (snd_load.loading == 0 && (snd_load.flags[1].f.requested)) {
        if (!MapSe_IsReady()) {
            return -1;
        }

        if (!snd_load.flags[1].f.channels_stopped) {
            SndCh_StopGroup(1);
            snd_load.flags[1].f.channels_stopped = 1;

            return 0;
        }

        if (SndBank_RegisterSet((StamChunk *)(mem_regions.base[1] + snd_bank_loads[1].offset), 1) ==
                -1) {
            FAIL(snd_load.flags[1]);
        }

        snd_load.loading = 1;
        snd_load.flags[1].f.header_registered = 1;

        return 0;
    }

    if (snd_load.loading != 0 && snd_load.flags[1].f.header_registered) {
        if (!MapSe_IsReady()) {
            return -1;
        }

        header = &((StamChunk *)(mem_regions.base[1] + snd_bank_loads[1].offset))->block;
        if (header == NULL) {
            FAIL(snd_load.flags[1]);
        }

        data = (StamBlock *)((u8 *)header + header->next);
        if (data == NULL) {
            FAIL(snd_load.flags[1]);
        }

        step = SndBank_LoadStep(data, 1);
        if (step == 1) {
            DONE(snd_load.flags[1]);
            snd_bank_loaded[1] = 1;
            volume = Option_GetSeLevel() * 2;
            if (volume > 0x7F) {
                volume = 0x7F;
            }

            Se_SetPortVolume(snd_state.port[1], volume);
        } else {
            return -(step == -1);
        }
    }

    if (snd_load.loading == 0 && (snd_load.flags[2].f.requested)) {
        if (!MapSe_IsReady()) {
            return -1;
        }

        if (snd_state.bgm_playing != 0) {
            return 0;
        }

        if (!Bgm_Stop()) {
            return 0;
        }

        if (Bgm_DrvGetStatus()) {
            return 0;
        }

        snd_state.bgm_playing = 0;
        if (SndBank_RegisterSet((StamChunk *)(mem_regions.base[1] + snd_bank_loads[2].offset), 2) ==
                -1) {
            FAIL(snd_load.flags[2]);
        }

        snd_load.loading = 1;
        snd_load.flags[2].f.header_registered = 1;

        return 0;
    }

    if (snd_load.loading != 0 && snd_load.flags[2].f.header_registered) {
        if (!MapSe_IsReady()) {
            return -1;
        }

        header = &((StamChunk *)(mem_regions.base[1] + snd_bank_loads[2].offset))->block;
        if (header == NULL) {
            FAIL(snd_load.flags[2]);
        }

        data = (StamBlock *)((u8 *)header + header->next);
        if (data == NULL) {
            FAIL(snd_load.flags[2]);
        }

        step = SndBank_TransferStep(data, 2);
        if (step == 1) {
            DONE(snd_load.flags[2]);
            snd_bank_loaded[2] = 1;
            Snd_StartBgm(snd_state.bgm_volume);
        } else if (step == -1) {
            FAIL(snd_load.flags[2]);
        } else {
            return 0;
        }
    }

    return 1;
}

void Snd_Update(void) {
    s32 i;
    SndCh *ch;
    SeVoiceParam *params;
    u16 drv_volume;
    s32 volume;
    s32 port;

    Se_ReadStatus();
    Se_UpdateStatus();
    if (snd_state.bgm_playing) {
        if (snd_state.bgm_fading == 1) {
            if (!Bgm_Poll()) {
                snd_state.bgm_playing = 0;
            } else {
                snd_state.bgm_fade_volume -= 4;
                if (snd_state.bgm_fade_volume < 0) {
                    snd_state.bgm_fade_volume = 0;
                }

                drv_volume = (snd_state.bgm_fade_volume * 0x81) & 0xFFFF;
                Bgm_SetVolume(drv_volume, drv_volume);
                if (snd_state.bgm_fade_volume <= 0) {
                    Bgm_StopAfterFade();
                }
            }
        } else if (!Bgm_Poll()) {
            snd_state.bgm_playing = 0;
        }
    }

    Bgm_TickWrap();
    ch = snd_channels;
    i = 0;
    params = snd_voice_params;
    for (; i < 63; i++) {
        if (ch->active == 1 && ch->looped == 0 && Se_IsVoiceActive(ch->voice) != 1) {
            ch->active = 0;
        }

        if (ch->active) {
            if (ch->looped && ch->restart && Se_IsVoiceActive(ch->voice) == 0) {
                Se_SetVoiceParams(
                        ch->voice, snd_state.port[ch->group], ch->unk_04, ch->unk_06, ch->looped);
                ch->restart = 0;
            }

            switch (ch->state) {
            case SND_CH_PLAYING:
                break;
            case SND_CH_STOPPING:
                ch->volume -= 4;
                if (ch->volume < 4) {
                    Se_StopVoice(ch->voice);
                    ch->volume = 0;
                    ch->active = 0;
                }

                break;
            case SND_CH_PAUSED:
                ch->volume -= 4;
                if (ch->volume < 4) {
                    Se_StopVoice(ch->voice);
                    ch->volume = 0;
                }

                break;
            case SND_CH_RESUMING:
                SndCh_Update3D(ch);
                ch->fade += 4;
                if (!(ch->fade < 0x7B)) {
                    ch->fade = 0x7F;
                    ch->state = ch->saved_state;
                }

                ch->volume = ch->volume * ch->fade / 127;
                break;
            case SND_CH_3D:
                SndCh_Update3D(ch);
                break;
            }

            params->volume = ch->volume * snd_state.se_volume / 127;
            if (snd_state.output_mode == SND_OUTPUT_MONO) {
                params->pan = -0x100;
            } else {
                params->pan = ch->pan;
            }

            params->pitch = ch->pitch;
        }

        ch++;
        params++;
    }

    Se_SendVoiceParams(0x3F, snd_voice_params);
    Snd_UpdateArea();
    if (snd_state.port_volume_pending && !Se_GetFlag()) {
        snd_state.port_volume_pending = 0;
        volume = snd_state.se_volume;
        for (port = 0; port < 4; port++) {
            Se_SetPortVolume(port, volume);
        }

        snd_state.se_volume = SE_VOLUME_MAX;
    }

    if (snd_state.effect_pending && !Se_GetFlag() && !snd_state.bgm_playing &&
            Se_ApplyEffect(snd_state.effect)) {
        snd_state.effect_pending = 0;
    }

    if (!snd_state.port_volume_pending) {
        SndEmit_Update();
    }

    Se_FlushQueue();
}

void Snd_SetOutputMode(s32 mode) {
    snd_state.output_mode = (s8)(mode % 3);
}

void Snd_CancelHandBank(void) {
    Snd_CancelBankLoad(3);
}

s32 Snd_RequestHandBank(void) {
    ActorCtl *ctl = &player_actor->body->ctl;
    Obj3D *hand_obj;
    MdlInst **handle;
    u8 *base;
    StamChunk *chunk;
    s32 count;
    s32 i;
    s32 j;
    StamChunk *sub;
    StamBlock *block;

    hand_obj = ctl->status->flags.f.left_hand == 0 ? ctl->weapon_r_obj : ctl->weapon_l_obj;
    if (hand_obj == NULL || (handle = hand_obj->mdl) == NULL || *handle == NULL ||
            (*handle)->res == NULL || *(*handle)->res == NULL || (*(*handle)->res)->file == NULL ||
            (base = (*(*handle)->res)->file->addr) == NULL) {
        return -1;
    }

    switch (*(s32 *)base) {
    case TAG_STAM:
        chunk = (StamChunk *)(base + ((StamChunk *)base)->child_offset);
        count = ((StamChunk *)base)->child_count;
        for (i = 0; i < count; i++) {
            if (chunk->tag == CHUNK_TAG("STSE")) {
                sub = (StamChunk *)((u8 *)chunk + chunk->child_offset);
                for (j = 0; j < chunk->child_count; j++) {
                    switch (sub->tag) {
                    case TAG_SNDA:
                        block = (StamBlock *)sub;
                        if (*(s32 *)(Stam_GetData(block) + 4) != 0) {
                            snd_bank_loads[3].offset = (u8 *)sub - base;
                        } else {
                            snd_bank_loads[3].offset = 0;
                        }

                        break;
                    }

                    sub = (StamChunk *)((u8 *)sub + sub->size);
                }

                break;
            }

            chunk = (StamChunk *)((u8 *)chunk + chunk->size);
        }

        break;
    }

    snd_bank_loaded[3] = 0;
    Se_StopGroup(3);
    if (snd_load.flags[3].f.header_registered) {
        snd_bank_loads[3].state = 0;
        snd_load.reset_pending = 1;
        snd_load.flags[3].f.header_registered = 0;
    }

    snd_load.pending = 1;
    snd_load.flags[3].f.requested = 1;
    snd_load.flags[3].f.channels_stopped = 0;

    return 0;
}

void Snd_RequestMapSeBank(s32 area_id) {
    snd_bank_loaded[1] = 0;
    Se_StopGroup(1);
    if (snd_load.flags[1].f.header_registered) {
        snd_bank_loads[1].state = 0;
        snd_load.reset_pending = 1;
        snd_load.flags[1].f.header_registered = 0;
    }

    snd_load.pending = 1;
    snd_load.flags[1].f.requested = 1;
    snd_load.flags[1].f.channels_stopped = 0;
    snd_state.bank_area_group = area_id / 10;
}

void Snd_RequestMapBgmBank(void) {
    if (snd_state.bgm_bank_requested == 0 && player_area_id == snd_state.bank_area_id) {
        snd_bank_loaded[2] = 0;
        Se_StopGroup(2);
        if (snd_load.flags[2].f.header_registered) {
            snd_bank_loads[2].state = 0;
            snd_load.reset_pending = 1;
            snd_load.flags[2].f.header_registered = 0;
        }

        snd_load.pending = 1;
        snd_state.bgm_bank_requested = 1;
        snd_load.flags[2].f.requested = 1;
        snd_load.flags[2].f.channels_stopped = 0;
    }
}

s32 Snd_LoadSystemBank(MemPool *pool) {
    u32 size;
    StamChunk *root;

    snd_bank_loaded[0] = 1;
    SndCh_StopGroup(0);
    Arc_LoadFile(FILE_SE_STATIC, pool, &snd_system_bank_file, &size);
    root = *snd_system_bank_file;
    switch (root->tag) {
    case TAG_STAM:
        if (SndBank_LoadStam(root) == -1) {
            Pool_Free(pool, snd_system_bank_file);

            return -1;
        }
    }

    Pool_Free(pool, snd_system_bank_file);

    return 0;
}

static s32 SndBank_ParseHeader(StamBlock *block, s32 group);

s32 Snd_Init(void) {
    s32 param_1b;
    s32 param_19;
    s32 i;
    SndCh *ch;

    if (SndDrv_IsInitialized()) {
        SndDrv_Shutdown();
    }

    if (!SndDrv_Bind()) {
        return 0;
    }

    Se_Init();
    sceSdRemoteInit();
    sceSdRemote(1, 0x8010, 0x801, 0xFCF);
    param_1b = sceSdRemote(1, 0x8040, 0x1B01);
    param_19 = sceSdRemote(1, 0x8040, 0x1901);
    sceSdRemote(1, 0x8030, 0x1B01, param_1b & ~3);
    sceSdRemote(1, 0x8030, 0x1901, param_19 & ~3);
    Se_AllocIopHeap();
    Se_Start();
    SndDrv_SetParam(10, 0x800);
    Se_Stop();
    Se_SetMasterVolume(0x3FFF);
    Se_SetSpuBase(0xD010);
    Se_SendCommand(1, 0);
    Se_SendCommand(1, 1);
    SndDrv_FlushEffects();
    Bgm_Init();
    SndDrv_AllocBuffer();
    SndDrv_SetPortParam(0, SndDrv_AllocIopBuffer(0x40000), 0x40000);
    SndDrv_SetPortParam(1, SndDrv_AllocIopBuffer(0x40000), 0x40000);
    SndDrv_SetReverb(0, 1, 0);
    SndDrv_SetReverb(1, 1, 1);
    snd_request = &snd_channels[63];
    snd_state.unk_10[0] = -1;
    snd_state.port[0] = -1;
    snd_state.bank[0] = -1;
    snd_state.unk_10[1] = -1;
    snd_state.port[1] = -1;
    snd_state.bank[1] = -1;
    snd_state.unk_10[2] = -1;
    snd_state.port[2] = -1;
    snd_state.bank[2] = -1;
    snd_state.unk_10[3] = -1;
    snd_state.port[3] = -1;
    snd_state.bank[3] = -1;
    snd_state.unk_1C = snd_state.unk_18 = 0;
    snd_state.se_volume = SE_VOLUME_MAX;
    snd_state.bgm_volume = 0x7F;
    snd_state.output_mode = SND_OUTPUT_STEREO;
    snd_state.spu_addr[0] = 0xD010;
    snd_state.spu_addr[1] = 0x12C010;
    snd_state.spu_addr[2] = 0x5010;
    snd_state.spu_addr[3] = 0x102010;
    sceVu0CopyVector(&snd_state.unk_40, &vec_zero);
    snd_state.bank_area_id = 0;
    snd_state.bank_area_group = -1;
    snd_state.bgm_fade_volume = 0;
    snd_state.bgm_playing = 0;
    snd_state.bgm_fading = 0;
    snd_state.bgm_bank_requested = 0;
    snd_state.emitter_area_id = 0;
    snd_state.effect = 0;
    snd_state.port_volume_pending = 0;
    snd_state.effect_pending = 0;
    bzero(snd_channels, 0x2000);
    ch = snd_channels;
    for (i = 0; i < 64; i++) {
        ch->sound_id = -1;
        ch->unk_06 = -1;
        ch->unk_04 = -1;
        ch->group = -1;
        ch->voice = -1;
        ch->state = SND_CH_PLAYING;
        ch->looped = 0;
        ch->volume = 0x7F;
        ch->base_volume = SE_VOLUME_MAX;
        ch->pan = -0x100;
        ch->falloff = 5000.0f;
        ch->inner_radius = 800.0f;
        ch->fade = 0;
        ch++;
    }

    for (i = SND_SE_MAX - 1; i >= 0; i--) {
        snd_se_defs[i].word = -1;
    }

    snd_upload.state = SND_UPLOAD_SETUP;
    snd_upload.remaining = 0;
    snd_upload.size = 0;
    snd_upload.offset = 0;
    bzero(snd_upload_buf, 0x40000);
    snd_bank_loads[0].state = 0;
    snd_bank_loads[0].offset = 0;
    snd_bank_loads[0].unk_08 = 0;
    snd_bank_loads[0].flags.f.sounds_registered = 0;
    snd_default_falloff = 5000.0f;
    snd_default_inner_radius = 800.0f;
    bzero(&snd_load, 0xC);
    SndEmit_Init();
    SndDrv_SaveState();

    return 0;
}

void Snd_LoadBank(MapObjArea *area) {
    StamBlock *data;
    StamChunk *root;
    u32 i;
    u32 j;
    StamChunk *section;
    SndEffectParams params;

    if (area == NULL) {
        return;
    }

    root = (StamChunk *)(*area->res)->file->addr;
    if (root->tag != CHUNK_TAG("STAM")) {
        return;
    }

    section = (StamChunk *)((u8 *)root + root->child_offset);
    for (i = 0; i < root->child_count; i++) {
        if (section->tag == CHUNK_TAG("STMI")) {
            StamChunk *chunk;
            s32 result;

            chunk = (StamChunk *)((u8 *)section + section->child_offset);
            for (j = 0; j < section->child_count; j++) {
                data = &chunk->block;
                if (chunk->tag == CHUNK_TAG("SEEa")) {
                    if (data->size != 0) {
                        u8 *payload;

                        payload = Stam_GetData(data);
                        params.active = 1;
                        params.mode = *(u16 *)payload;
                        params.depth_l = *(s16 *)(payload + 2);
                        params.depth_r = *(s16 *)(payload + 4);
                        params.delay = (s8)payload[6];
                        params.feedback = (s8)payload[7];
                        Se_FreeEffect(snd_state.effect);
                        result = Se_RegisterEffect(params.mode, params.depth_l, params.depth_r,
                                params.delay, params.feedback, params.active);
                        if (result < 0) {
                            return;
                        }

                        snd_state.effect = result;
                        snd_state.effect_pending = 1;
                        snd_state.effect_params = params;
                    }

                    return;
                }

                chunk = (StamChunk *)((u8 *)chunk + chunk->size);
            }
        }

        section = (StamChunk *)((u8 *)section + section->size);
    }
}

s32 SndBank_RegisterSet(StamChunk *chunk, s32 group) {
    StamBlock *block;

    block = &chunk->block;
    if ((s32)chunk->unk_0C < 4) {
        return -1;
    }

    if (block->size == 0) {
        return -1;
    }

    SndBank_ParseHeader(block, group);
    snd_bank_loads[group].state = 0;

    return 0;
}

s32 SndBank_LoadStam(StamChunk *chunk) {
    StamBlock *block = &chunk->block;

    if (chunk->unk_0C != 4) {
        return -1;
    }

    SndBank_ParseHeader(block, 0);
    block = (StamBlock *)((u8 *)block + block->next);
    snd_bank_loads[0].state = 0;
    while (SndBank_LoadStep(block, 0) == 0) {
    }

    return 0;
}

void SndCh_StopGroup(s32 group) {
    s32 count;
    SndCh *ch;

    count = 0x3F;
    ch = snd_channels;
    while (count--) {
        if (ch->active != 0 && ch->group == group) {
            ch->active = 0;
        }

        ch++;
    }

    Se_StopGroup(group);
    if (snd_state.port[group] != -1) {
        Se_FreePort(snd_state.port[group]);
    }

    snd_state.port[group] = -1;
    if (snd_state.bank[group] != -1) {
        Se_UnloadBank(snd_state.bank[group]);
    }

    snd_state.bank[group] = -1;
}

s32 SndBank_UnregisterSet(StamBlock *block, s32 group) {
    s32 i;
    s32 count;
    s32 sound_id;
    SndBankLoadFlags *flags;
    s32 *data;

    data = (s32 *)Stam_GetData(block);
    flags = &snd_bank_loads[group].flags;
    if (!flags->f.sounds_registered) {
        return 0;
    }

    if (block->size == 0) {
        return -1;
    }

    count = *data++;
    i = 0;
    if (0 < count) {
        do {
            sound_id = *data;
            if (!(sound_id < SND_SE_MAX)) {
                return -1;
            }

            snd_se_defs[sound_id].word = -1;
            i++;
            data += 2;
        } while (i < count);
    }

    flags->f.sounds_registered = 0;

    return 0;
}

static s32 SndBank_ParseHeader(StamBlock *block, s32 group) {
    s32 i;
    s32 *data;
    s32 *end;
    s32 count;
    s32 sound_id;

    data = (s32 *)Stam_GetData(block);
    end = (s32 *)((u8 *)data + block->size);
    if (block->size == 0) {
        return -1;
    }

    count = *data++;
    for (i = 0; i < count; i++) {
        if (!(data < end)) {
            return -1;
        }

        sound_id = data[0];
        if (!(data + 1 < end)) {
            return -1;
        }

        if (sound_id >= SND_SE_MAX) {
            return -1;
        }

        snd_se_defs[sound_id].word = data[1];
        data += 2;
    }

    FlushCache(0);
    snd_bank_loads[group].flags.f.sounds_registered = 1;

    return 0;
}

s32 SndBank_TransferStep(StamBlock *block, u32 group) {
    StamBlock *block2;
    StamBlock *block3;
    s32 ret;
    SndBankLoad *load;
    s32 size0, size1, size2;
    BgmTrack track;
    u16 volume;

    load = &snd_bank_loads[group];
    block2 = (StamBlock *)((u8 *)block + block->next);
    block3 = (StamBlock *)((u8 *)block2 + block2->next);
    size0 = block->size;
    size1 = block2->size;
    size2 = block3->size;
    if (size0 == 0 || size1 == 0 || size2 == 0) {
        return -1;
    }

    ret = -1;
    switch (load->state) {
    case 0:
        if (Bgm_Play(Stam_GetData(block3), Stam_GetData(block), Stam_GetData(block2), size1,
                    snd_se_defs[0].unk_00, snd_se_defs[0].unk_01, &track) == 0) {
            load->state = 0;
            break;
        }

        Dma_SprCopy(snd_upload_buf, track.data, ((track.size + 15) & ~15) >> 4);
        if (Bgm_SetTrackParam(
                    0, snd_upload_buf, track.size, track.unk_04, track.vol_r, track.vol_l) == 0) {
            load->state = 0;
            break;
        }

        load->state = 1;
        ret = 0;
        break;
    case 1:
        volume = snd_state.bgm_volume * 129;
        if (Bgm_ApplyVolume(volume, volume) == 0) {
            load->state = 0;
            break;
        }

        load->state = 2;
        ret = 0;
        break;
    case 2:
        if (Bgm_GetState() == 7) {
            load->state = 3;
        } else {
            ret = 0;
            break;
        }

    case 3:
        if (Bgm_Play(Stam_GetData(block3), Stam_GetData(block), Stam_GetData(block2), size1,
                    snd_se_defs[1].unk_00, snd_se_defs[1].unk_01, &track) == 0) {
            load->state = 0;
            break;
        }

        Dma_SprCopy(snd_upload_buf, track.data, ((track.size + 15) & ~15) >> 4);
        if (Bgm_SetTrackParam(
                    1, snd_upload_buf, track.size, track.unk_04, track.vol_r, track.vol_l) == 0) {
            load->state = 0;
            break;
        }

        load->state = 4;
        ret = 0;
        break;
    case 4:
        volume = snd_state.bgm_volume * 129;
        Bgm_ApplyVolume(volume, volume);
        load->state = 5;
        ret = 0;
        break;
    case 5:
        if (Bgm_GetState() == 7) {
            load->state = 6;
        } else {
            ret = 0;
            break;
        }

    case 6:
        load->state = 0;
        ret = 1;
        break;
    default:
        load->state = 0;
        break;
    }

    return ret;
}
