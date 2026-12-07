#include "game/gfx.h"
#include "game/sound.h"
#include "game/map_object_records.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/math.h"
#include "sdk/eekernel.h"
#include "game/math.h"

/* The streamed music (Strm_PlayFile): mode_pending until Strm_Update can send the loop mode to
   the driver, playing from Strm_PlayFile to Strm_Stop, the fade step Strm_Update adds to volume. */
typedef struct {
    u8 mode_pending : 1;
    u8 playing : 1;
    u8 loop : 1;
    u8 pad_01;
    s16 fade_step;
    s16 volume;
} StrmState;

SndEmitter snd_emitters[64];
Mtx snd_inv_view_matrix;
s32 snd_next_channel;
StrmState strm_state;
s32 sound_emitter_unused;
s32 snd_emit_skip;

static void SndEmit_Update3D(SndEmitter *emitter);
static void SndEmit_UpdateAmbientRandom(SndEmitter *emitter);
static void SndEmit_UpdateLooping(SndEmitter *emitter);
static s32 Snd_StartRequest(void);

s32 SndBank_IopTransferC(StamBlock *block, u32 group) {
    s32 result = -1;
    s32 status;

    switch (snd_upload.state) {
    case SND_UPLOAD_SETUP:
        if (group >= 4) {
            break;
        }

        snd_state.bank[group] = Se_FindFreeBank();
        if (snd_state.bank[group] == -1) {
            break;
        }

        if ((u32)block->size > 262144) {
            break;
        }

        snd_upload.remaining = block->size;
        snd_upload.state = SND_UPLOAD_COPY;
        snd_upload.offset = 0;
        snd_upload.size = 0;
    case SND_UPLOAD_COPY: {
        s8 *p = (s8 *)Stam_GetData(block);

        snd_upload.size = snd_upload.remaining;
        memcpy(snd_upload_buf, p, snd_upload.size);
    }
        FlushCache(0);
        snd_upload.state = SND_UPLOAD_TRANSFER;
    case SND_UPLOAD_TRANSFER:
        status = Se_UploadBank(snd_state.bank[group], snd_upload_buf, snd_upload.size);
        if (status == 1) {
            snd_upload.state = SND_UPLOAD_DONE;
            goto st3;
        }

        if (status == 0) {
            result = 0;
            break;
        }

        snd_upload.state = SND_UPLOAD_SETUP;
        break;
    case SND_UPLOAD_DONE:
st3:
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

s32 Snd_CancelBankLoad(s32 group) {
    s32 j;

    snd_bank_loaded[group] = 0;
    if (snd_load.flags[group].f.header_registered) {
        snd_load.reset_pending = 1;
        snd_load.flags[group].f.header_registered = 0;
        snd_bank_loads[group].state = 0;
    }

    snd_load.flags[group].f.requested = 0;
    snd_load.flags[group].f.channels_stopped = 0;
    snd_load.pending = 0;
    for (j = 0; j < 4; j++) {
        if (!(snd_load.flags[j].f.requested != 0) == 0) {
            snd_load.pending = 1;
            break;
        }
    }

    return 0;
}

void SndEmit_StopAllA(void) {
    s32 count = 64;
    SndEmitter *emitter = snd_emitters;

    while (count--) {
        if (emitter->ch != -1) {
            SndCh_Stop(emitter->ch);
            emitter->ch = -1;
        }

        if (emitter->type == SND_EMITTER_SPHERE || emitter->type == SND_EMITTER_BOX) {
            SndCh_Stop(emitter->ch2);
            emitter->ch2 = -1;
        }

        emitter++;
    }
}

void SndEmit_SetEnabled(s32 enabled) {
    snd_emit_enabled = enabled;
}

void SndEmit_Update(void) {
    SndEmitter *emitter;
    s32 count;

    if (snd_emit_skip != 0) {
        snd_emit_skip = 0;

        return;
    }

    if ((*(u8 *)&snd_emit_enabled) != 0) {
        sceVu0InversMatrix(&snd_inv_view_matrix, &frame_view);
        count = 0x40;
        emitter = snd_emitters;
        while (count--) {
            if (emitter->active) {
                if (emitter->type == SND_EMITTER_LOOP) {
                    SndEmit_UpdateLooping(emitter);
                } else if (emitter->type == SND_EMITTER_RANDOM) {
                    SndEmit_UpdateAmbientRandom(emitter);
                } else if (emitter->type == SND_EMITTER_SPHERE ||
                           emitter->type == SND_EMITTER_BOX) {
                    SndEmit_Update3D(emitter);
                }
            }

            emitter++;
        }
    }
}

void SndEmit_OffsetPositions(Vec *offset) {
    s32 count = 64;
    SndEmitter *emitter = snd_emitters;

    while (count--) {
        if (emitter->active) {
            sceVu0AddVector(&emitter->pos, &emitter->pos, offset);
            if (emitter->type == SND_EMITTER_RANDOM) {
                sceVu0AddVector(&emitter->dir, &emitter->dir, offset);
            }
        }

        emitter++;
    }

    SndCh_OffsetPositions(offset);
    snd_emit_skip = 1;
}

void SndEmit_StopAllB(void) {
    s32 count = 64;
    SndEmitter *emitter = snd_emitters;

    while (count--) {
        if (emitter->ch != -1) {
            SndCh_Stop(emitter->ch);
            emitter->ch = -1;
        }

        if (emitter->type == SND_EMITTER_SPHERE || emitter->type == SND_EMITTER_BOX) {
            SndCh_Stop(emitter->ch2);
            emitter->ch2 = -1;
        }

        emitter->active = 0;
        emitter++;
    }
}

void SndEmit_KillAll(void) {
    s32 count = 64;
    SndEmitter *emitter = snd_emitters;

    while (count--) {
        if (emitter->ch != -1) {
            SndCh_StopNow(emitter->ch);
            emitter->ch = -1;
        }

        if ((emitter->type == SND_EMITTER_SPHERE || emitter->type == SND_EMITTER_BOX) &&
                emitter->type != -1) {
            SndCh_StopNow(emitter->ch2);
            emitter->ch2 = -1;
        }

        emitter->active = 0;
        emitter++;
    }
}

void SndEmit_SpawnFromMap(MapObjArea *area) {
    MapSeSource *src;
    SndEmitter *emitter;
    s32 i;
    s32 j;

    for (i = 0; i < area->se_count; i++) {
        src = &area->se[i];
        emitter = NULL;
        for (j = 0; j < 64; j++) {
            if (snd_emitters[j].active == 0) {
                emitter = &snd_emitters[j];
                break;
            }
        }

        if (emitter == NULL) {
            return;
        }

        emitter->sound_id = src->sound_id;
        emitter->ch = -1;
        emitter->radius = src->pos.w;
        if (src->type == SND_EMITTER_SPHERE || src->type == SND_EMITTER_BOX) {
            emitter->sound_id2 = src->sound_id2;
            emitter->ch2 = -1;
        } else {
            emitter->dir_power = src->dir_power;
            emitter->ch_falloff = src->dir.w;
        }

        emitter->falloff = src->falloff;
        emitter->volume = src->volume;
        sceVu0CopyVector(&emitter->pos, &src->pos);
        sceVu0AddVector(&emitter->pos, &emitter->pos, &area->offset);
        sceVu0CopyVector(&emitter->dir, &src->dir);
        emitter->pos.w = 1.0f;
        emitter->dir.w = 1.0f;
        emitter->type = src->type;
        emitter->use_box = src->use_box;
        emitter->box[0] = 0.5f * src->size[0];
        emitter->box[1] = 0.5f * src->size[1];
        emitter->box[2] = 0.5f * src->size[2];
        emitter->active = 1;
    }
}

void SndEmit_Init(void) {
    s32 count = 64;
    SndEmitter *emitter = snd_emitters;

    while (count--) {
        emitter->sound_id = -1;
        emitter->ch = -1;
        emitter->ch2 = 0;
        emitter->sound_id2 = 0;
        emitter->falloff = 0;
        emitter->radius = 0;
        emitter->volume = 0;
        emitter->active = 0;
        emitter->type = SND_EMITTER_LOOP;
        sceVu0CopyVector(&emitter->pos, &vec_origin);
        sceVu0CopyVector(&emitter->dir, &vec_origin);
        emitter++;
    }
}

static void SndEmit_Update3D(SndEmitter *emitter) {
    Vec rel;
    Vec listener;
    Vec outside;
    s32 inside;
    s16 vol;
    f32 dist;
    f32 factor;
    f32 excess;
    f32 unused;
    f32 box_dist;

    sceVu0ApplyMatrix(&rel, &frame_view, &emitter->pos);
    if (emitter->use_box == 0) {
        dist = sceVu0InnerProduct(&rel, &rel);
        factor = emitter->radius + emitter->falloff;
        inside = dist < factor * factor;
    } else {
        sceVu0ApplyMatrix(&listener, &snd_inv_view_matrix, &vec_origin);
        rel.x = fabsf(emitter->pos.x - listener.x);
        rel.y = fabsf(emitter->pos.y - listener.y);
        rel.z = fabsf(emitter->pos.z - listener.z);
        if (rel.x <= emitter->box[0] + emitter->falloff &&
                rel.y <= emitter->box[1] + emitter->falloff &&
                rel.z <= emitter->box[2] + emitter->falloff) {
            inside = 1;
        } else {
            inside = 0;
        }
    }

    if (emitter->type == SND_EMITTER_BOX) {
        if (emitter->use_box == 0) {
            if (inside) {
                dist = sqrtf(sceVu0InnerProduct(&rel, &rel));
                excess = emitter->radius;
                if (!(dist <= excess)) {
                    excess = dist - excess;
                    factor = 0.0f;
                    if (!(emitter->falloff <= factor)) {
                        factor = expf(-4.84418678f / emitter->falloff * excess);
                    }

                    vol = (s32)(emitter->volume * factor);
                } else {
                    vol = emitter->volume;
                }
            }
        } else {
            if (inside) {
                outside.x = rel.x > emitter->box[0] ? rel.x - emitter->box[0] : 0.0f;
                outside.y = rel.y > emitter->box[1] ? rel.y - emitter->box[1] : 0.0f;
                outside.z = rel.z > emitter->box[2] ? rel.z - emitter->box[2] : 0.0f;
                outside.w = 1.0f;
                box_dist = sqrtf(sceVu0InnerProduct(&outside, &outside));
                if (!(emitter->falloff <= box_dist)) {
                    if (!(emitter->falloff <= 0.0f)) {
                        expf(-4.84418678f / emitter->falloff * box_dist);
                    }
                } else {
                    vol = emitter->volume;
                }
            }
        }
    }

    if (emitter->ch == -1) {
        if (inside) {
            emitter->ch = Snd_PlaySe(emitter->sound_id, emitter->volume);
            if (emitter->type == SND_EMITTER_SPHERE) {
                SndCh_SetPitch(emitter->ch, 0);
                SndCh_SetVolume(emitter->ch, -1);
            } else {
                SndCh_SetVolume(emitter->ch, vol);
            }
        }
    } else {
        if (!inside) {
            SndCh_Stop(emitter->ch);
            emitter->ch = -1;
        }

        if (SndCh_IsPlaying(emitter->ch) == 0) {
            emitter->ch = -1;
        } else {
            SndCh_SetVolume(emitter->ch, vol);
        }
    }

    if (emitter->ch2 == -1) {
        if (inside) {
            emitter->ch2 = Snd_PlaySe(emitter->sound_id2, emitter->volume);
            if (emitter->type == SND_EMITTER_SPHERE) {
                SndCh_SetPitch(emitter->ch2, 0);
                SndCh_SetVolume(emitter->ch2, -1);
            } else {
                SndCh_SetVolume(emitter->ch2, vol);
            }
        }
    } else {
        if (!inside) {
            SndCh_Stop(emitter->ch2);
            emitter->ch2 = -1;
        }

        if (SndCh_IsPlaying(emitter->ch2) == 0) {
            emitter->ch2 = -1;
        } else {
            SndCh_SetVolume(emitter->ch2, vol);
        }
    }
}

static void SndEmit_UpdateAmbientRandom(SndEmitter *emitter) {
    Vec rel;
    f32 a;

    if (emitter->ch == -1) {
        sceVu0ApplyMatrix(&rel, &frame_view, &emitter->pos);
        a = sceVu0InnerProduct(&rel, &rel);
        if (a < emitter->radius * emitter->radius) {
            if (!(emitter->falloff <=
                        RAND16_UNIT * (f32)((u32)Rand_Next() & 0xFFFF) +
                                emitter->ch_falloff *
                                        (RAND16_UNIT * (f32)((u32)Rand_Next() & 0xFFFF) - 0.5f))) {
                a = 6.283184f * (RAND16_UNIT * (f32)((u32)Rand_Next() & 0xFFFF) - 0.5f);
                emitter->dir.x = emitter->dir_power * cosf(a);
                emitter->dir.y = emitter->pos.y;
                emitter->dir.z = emitter->dir_power * sinf(a);
                emitter->dir.w = 1.0f;
                sceVu0ApplyMatrix(&emitter->dir, &snd_inv_view_matrix, &emitter->dir);
                emitter->ch = Snd_PlaySeAttached(emitter->sound_id, emitter->volume, &emitter->dir);
            }
        }
    } else if (SndCh_IsPlaying(emitter->ch) == 0) {
        emitter->ch = -1;
    }
}

static void SndEmit_UpdateLooping(SndEmitter *emitter) {
    Vec rel;
    f32 radii[2];
    f32 dist_sq;

    if (emitter->ch != -1) {
        sceVu0ApplyMatrix(&rel, &frame_view, &emitter->pos);
        dist_sq = sceVu0InnerProduct(&rel, &rel);
        if (!(dist_sq <=
                    (emitter->radius + emitter->falloff) * (emitter->radius + emitter->falloff))) {
            SndCh_StopNow(emitter->ch);
            emitter->ch = -1;
        }
    } else {
        sceVu0ApplyMatrix(&rel, &frame_view, &emitter->pos);
        dist_sq = sceVu0InnerProduct(&rel, &rel);
        if (dist_sq < (emitter->radius + emitter->falloff) * (emitter->radius + emitter->falloff)) {
            emitter->ch = Snd_PlaySeAttached(emitter->sound_id, emitter->volume, &emitter->pos);
            if (emitter->ch != -1) {
                SndCh_SetFalloff(emitter->ch, emitter->ch_falloff);
                SndCh_SetDirPower(emitter->ch, emitter->dir_power);
                radii[0] = emitter->radius;
                radii[1] = emitter->falloff;
                SndCh_SetRadius(emitter->ch, radii);
                SndCh_SetDir(emitter->ch, &emitter->dir);
            }
        }
    }
}

s16 Strm_GetVolume(void) {
    return strm_state.volume;
}

void Strm_SetVolume(u16 volume) {
    if (volume < 0) {
        volume = 0;
    }

    if (volume > 0x7FFF) {
        volume = 0x7FFF;
    }

    strm_state.volume = volume;
    if (strm_state.playing) {
        Strm_DrvSetVolume(1, strm_state.volume, strm_state.volume);
    }
}

void Strm_Stop(void) {
    if (strm_state.playing) {
        s32 stopped = 0;

        Strm_DrvStop(1);
        Strm_DrvCloseFile(1);
        Strm_DrvClose();
        SndDrv_RestoreState();
        strm_state.playing = stopped;
    }
}

void Strm_SetFadeStep(s32 step) {
    strm_state.fade_step = step;
}

void Strm_Update(void) {
    if (!strm_state.playing) {
        return;
    }

    if (Strm_DrvGetStatus() == 0) {
        return;
    }

    if (strm_state.mode_pending) {
        Strm_DrvSetMode(1, strm_state.loop != 0);
        strm_state.mode_pending = 0;
    }

    if (strm_state.fade_step != 0) {
        strm_state.volume += strm_state.fade_step;
        if (strm_state.volume < 0) {
            strm_state.volume = 0;
        }

        if (strm_state.volume > 0x7FFF) {
            strm_state.volume = 0x7FFF;
        }

        Strm_DrvSetVolume(1, strm_state.volume, strm_state.volume);
    }
}

s32 Strm_PlayFile(const char *path, s32 mode, s32 loop) {
    s32 tries = 0;
    s32 file[12];
    char name[256];

    if (strm_state.playing) {
        return -1;
    }

    SndDrv_SaveState();
    Strm_DrvInit();
    strm_state.volume = (snd_state.bgm_volume * 0x3FFF) / 127;
    Strm_DrvSetVolume(1, strm_state.volume, strm_state.volume);
    if (loop) {
        strm_state.loop = 1;
    } else {
        strm_state.loop = 0;
    }

    if (mode == 0) {
        sprintf(name, "%s;1", path);
        while (sceCdSearchFile((sceCdlFILE *)file, name) == 0) {
            s32 err = sceCdGetError();

            tries++;
            if (err == 0) {
                if (tries > 10) {
                    Strm_DrvClose();

                    return -1;
                }

                memset(file, 0, 0x24);
                break;
            }
        }

        FlushCache(0);
        Strm_DrvOpen(1, file[0], 0x10000);
        strm_state.mode_pending = 1;
    } else {
        sprintf(name, "%s", path);
        Strm_DrvOpenFile(1, name, 0x10000);
        while (Strm_DrvGetStatus() == 0) {
        }

        if (Strm_DrvSetMode(1, strm_state.loop != 0) == 0) {
            Strm_DrvClose();

            return -1;
        }

        strm_state.mode_pending = 0;
    }

    strm_state.fade_step = 0;
    strm_state.playing = 1;

    return 0;
}

void SndCh_Update3D(SndCh *ch) {
    Vec rel;
    Vec dir;
    Vec pos;
    Vec outside;
    f32 dist;
    f32 pan;
    f32 doppler;
    f32 angle;
    f32 diff;
    f32 gain;
    f32 excess;
    s32 cur_pan;
    s32 step;

    if (ch->pos_base == 0 && ch->attach_pos == 0) {
        sceVu0CopyVector(&pos, &ch->pos);
    } else if (ch->pos_base != 0) {
        sceVu0CopyVector(&pos, (Vec *)(*ch->pos_base + ch->pos_offset));
    } else if (ch->attach_pos != 0) {
        sceVu0CopyVector(&pos, ch->attach_pos);
    }

    sceVu0ApplyMatrix(&rel, &frame_view, &pos);
    angle = atan2f(rel.z, rel.x);
    switch (snd_state.output_mode) {
    case SND_OUTPUT_MONO:
        pan = -256.0f;
        break;
    case SND_OUTPUT_STEREO:
        pan = 162.65636f * (angle - PI);
        if (pan < -511.0f) {
            pan += 1022.0f;
        }

        if (!(pan <= 511.0f)) {
            pan -= 1022.0f;
        }

        pan = pan < 0.0f ? pan : -pan;
        cur_pan = ch->pan;
        diff = pan - cur_pan;
        step = diff;
        step = step < 0 ? -step : step;
        if (step > 32) {
            pan = cur_pan + 32.0f * diff / step;
        }

        break;
    case SND_OUTPUT_DOLBY:
        pan = 162.65636f * (angle - PI);
        cur_pan = ch->pan;
        if (cur_pan > -1024 && cur_pan < -767 && !(pan <= -256.0f)) {
            pan -= 1024.0f;
        } else if (cur_pan > -1536 && cur_pan < -1023) {
            if (!(pan <= -768.0f)) {
                pan -= 1024.0f;
            }
        } else if (cur_pan < -1535) {
            if (pan <= -256.0f) {
                pan -= 1024.0f;
            }
        } else if (cur_pan > -256) {
            if (pan < -768.0f) {
                pan -= 1024.0f;
            }
        }

        diff = pan - cur_pan;
        step = diff;
        step = step < 0 ? -step : step;
        if (step > 32) {
            if (step > 1024) {
                pan = cur_pan - 32.0f * diff / step;
                if (pan <= -2048.0f) {
                    pan += 2048.0f;
                }

                if (!(pan <= 0.0f)) {
                    pan -= 2048.0f;
                }
            } else {
                pan = cur_pan + 32.0f * diff / step;
            }
        }

        break;
    default:
        pan = -256.0f;
        break;
    }

    cur_pan = ch->pan;
    diff = pan - cur_pan;
    step = diff;
    step = step < 0 ? -step : step;
    if (step > 32) {
        if (step > 1024) {
            pan = cur_pan - 32.0f * diff / step;
            if (pan <= -2048.0f) {
                pan += 2048.0f;
            }

            if (!(pan <= 0.0f)) {
                pan -= 2048.0f;
            }
        } else {
            pan = cur_pan + 32.0f * diff / step;
        }
    }

    if (ch->box_mode == 0) {
        dist = sqrtf(sceVu0InnerProduct(&rel, &rel));
        if (dist > ch->inner_radius) {
            excess = dist - ch->inner_radius;
            gain = (ch->falloff > 0.0f) ? expf(-4.8441868f / ch->falloff * excess) : 0.0f;
            ch->volume = ch->base_volume * gain;
        } else {
            ch->volume = ch->base_volume;
        }
    } else {
        dir.x = fabsf(rel.x);
        dir.y = fabsf(rel.y);
        dir.z = fabsf(rel.z);
        if (dir.x > ch->box_x || dir.y > ch->box_y || dir.z > ch->box_z) {
            outside.x = (dir.x > ch->box_x) ? dir.x - ch->box_x : 0.0f;
            outside.y = (dir.y > ch->box_y) ? dir.y - ch->box_y : 0.0f;
            outside.z = (dir.z > ch->box_z) ? dir.z - ch->box_z : 0.0f;
            outside.w = 1.0f;
            gain = sceVu0InnerProduct(&outside, &outside);
            excess = ch->falloff * ch->falloff;
            if (excess > gain) {
                gain = (excess - gain) / excess;
                gain = gain < 0.0f ? 0.0f : gain;
                ch->volume = ch->base_volume * gain;
            } else {
                ch->volume = 0;
            }
        } else {
            ch->volume = ch->base_volume;
        }
    }

    doppler = 24.0f * (ch->prev_dist - dist) / (34000.0f - 30.0f * (ch->prev_dist - dist));
    if (fabsf(doppler) < 0.00390625f) {
        doppler = 0.0f;
    }

    doppler += 1.0f;
    if (doppler < 0.0f) {
        doppler = 0.0625f;
    }

    if (!(doppler <= 1.125f)) {
        doppler = 1.125f;
    }

    gain = doppler * ch->base_pitch;
    if (doppler < 1.0f) {
        gain += 0.999f;
    }

    ch->pitch = gain;
    ch->prev_dist = dist;
    if (!(ch->dir_power <= 0.0f)) {
        sceVu0Normalize(&dir, &ch->dir);
        sceVu0ApplyMatrix(&dir, &frame_view, &dir);
        gain = sceVu0InnerProduct(&dir, &axis_z);
        gain = 1.0f - gain;
        ch->volume = ch->volume * powf(0.5f * gain, ch->dir_power);
    }

    ch->pan = pan;
}

static inline SndCh *SndCh_Get(s32 i) {
    if (0 <= i && i < 63) {
        return &snd_channels[i];
    }

    return NULL;
}

s32 SndCh_IsPlaying(s32 ch_id) {
    SndCh *ch = SndCh_Get(ch_id);

    if (ch) {
        return ch->active;
    }

    return 0;
}

s32 SndCh_SetVolume(s32 ch_id, s16 volume) {
    SndCh *ch = SndCh_Get(ch_id);

    if (ch == 0) {
        return -1;
    }

    if (volume < 0) {
        volume = 0;
    }

    if (volume > 0x7F) {
        volume = 0x7F;
    }

    ch->volume = volume;

    return 0;
}

s32 SndCh_SetPitch(s32 ch_id, s16 pitch) {
    SndCh *ch = SndCh_Get(ch_id);

    if (ch == 0) {
        return -1;
    }

    ch->pitch = pitch;

    return 0;
}

s32 SndCh_SetRadius(s32 ch_id, f32 *radii) {
    SndCh *ch = SndCh_Get(ch_id);

    if (ch == 0) {
        return -1;
    }

    ch->inner_radius = radii[0];
    ch->falloff = radii[1];

    return 0;
}

s32 SndCh_SetDir(s32 ch_id, Vec *dir) {
    SndCh *ch = SndCh_Get(ch_id);

    if (ch == 0) {
        return -1;
    }

    sceVu0CopyVector(&ch->dir, dir);

    return 0;
}

s32 SndCh_SetDirPower(s32 ch_id, f32 power) {
    SndCh *ch = SndCh_Get(ch_id);

    if (ch == 0) {
        return -1;
    }

    if (power < 0.0f) {
        power = 0.0f;
    }

    ch->dir_power = power;

    return 0;
}

s32 SndCh_SetFalloff(s32 ch_id, f32 value) {
    SndCh *ch = SndCh_Get(ch_id);

    if (ch == NULL) {
        return -1;
    }

    if (value < 0.0f) {
        value = 0.0f;
    }

    ch->unk_40 = value;

    return 0;
}

s32 SndCh_SetPositionStatic(s32 ch_id, Vec *pos) {
    SndCh *ch = SndCh_Get(ch_id);

    if (ch == NULL) {
        return -1;
    }

    ch->pos_base = 0;
    ch->pos_offset = 0;
    sceVu0CopyVector(&ch->pos, pos);

    return 0;
}

void Snd_FadeOutBgm(void) {
    if (snd_state.bgm_playing != 0) {
        snd_state.bgm_fading = 1;
    }
}

void Snd_StartBgm(s32 volume) {
    if (volume > 0x7F) {
        volume = 0x7F;
    }

    if (volume < 0) {
        volume = 0;
    }

    Bgm_SetVolume(volume * 129, volume * 129);
    Bgm_Resume();
    snd_state.bgm_fade_volume = volume;
    snd_state.bgm_playing = 1;
    snd_state.bgm_fading = 0;
}

s32 SndCh_Stop(s32 ch_id) {
    SndCh *ch = SndCh_Get(ch_id);

    if (ch != NULL) {
        ch->state = SND_CH_STOPPING;

        return 0;
    }

    return -1;
}

s32 SndCh_StopNow(s32 ch_id) {
    SndCh *ch = SndCh_Get(ch_id);

    if (ch == NULL) {
        return -1;
    }

    if (Se_StopVoice(ch->voice) == -1) {
        return -1;
    }

    ch->active = 0;

    return 0;
}

s32 Snd_PlaySeAtHandle(u32 id, s32 volume, void *handle, s32 offset) {
    snd_request->sound_id = id;
    snd_request->attach_pos = NULL;
    snd_request->pos_base = handle;
    snd_request->pos_offset = offset;
    snd_request->state = SND_CH_3D;
    snd_request->base_volume = (u8)volume;

    return Snd_StartRequest();
}

s32 Snd_PlaySeAttached(u32 id, s32 volume, Vec *pos) {
    snd_request->sound_id = id;
    snd_request->attach_pos = pos;
    snd_request->pos_base = NULL;
    snd_request->pos_offset = 0;
    snd_request->state = SND_CH_3D;
    snd_request->base_volume = (u8)volume;

    return Snd_StartRequest();
}

s32 Snd_PlaySeAt(u32 id, s32 volume, Vec *pos) {
    snd_request->sound_id = id;
    snd_request->state = SND_CH_3D;
    snd_request->base_volume = (u8)volume;
    snd_request->attach_pos = NULL;
    snd_request->pos_base = NULL;
    sceVu0CopyVector(&snd_request->pos, pos);

    return Snd_StartRequest();
}

s32 Snd_PlaySe(u32 id, s32 volume) {
    snd_request->sound_id = id;
    snd_request->state = SND_CH_PLAYING;
    snd_request->base_volume = (u8)volume;
    snd_request->volume = snd_request->base_volume;
    snd_request->attach_pos = NULL;
    snd_request->pos_base = NULL;

    return Snd_StartRequest();
}

static s32 Snd_StartRequest(void) {
    SndSeDef *def;
    SndCh *ch;
    s32 i;
    s32 id;
    s32 start;
    Vec rel;
    Vec pos;

    ch = 0;
    id = snd_request->sound_id;
    if (id < 0 || id >= SND_SE_MAX) {
        return -1;
    }

    def = &snd_se_defs[id];
    if (!Snd_IsBankLoaded(def->group)) {
        return -1;
    }

    start = snd_next_channel;
    for (i = start; i < 63; i++) {
        if (snd_channels[i].active == 0) {
            ch = &snd_channels[i];
            break;
        }
    }

    if (ch == 0) {
        for (i = 0; i < start; i++) {
            if (snd_channels[i].active == 0) {
                ch = &snd_channels[i];
                break;
            }
        }
    }

    snd_next_channel = (start + 1) % 0x3F;
    if (ch == 0) {
        return -1;
    }

    if (i == 0x3F) {
        return -1;
    }

    ch->voice = i;
    ch->sound_id = snd_request->sound_id;
    sceVu0CopyVector(&ch->pos, &snd_request->pos);
    ch->attach_pos = snd_request->attach_pos;
    ch->pos_base = snd_request->pos_base;
    ch->pos_offset = snd_request->pos_offset;
    ch->state = snd_request->state;
    ch->base_volume = snd_request->base_volume;
    ch->volume = snd_request->volume;
    ch->pan = -0x100;
    ch->inner_radius = snd_default_inner_radius;
    ch->falloff = snd_default_falloff;
    ch->unk_04 = def->unk_00;
    ch->unk_06 = def->unk_01;
    ch->group = def->group;
    ch->looped = def->loop;
    ch->restart = 0;
    ch->pitch = 0x100;
    ch->base_pitch = 0x100;
    ch->dir_power = 0;
    ch->unk_40 = 0;
    ch->box_mode = 0;
    ch->box_z = 0;
    ch->box_y = 0;
    ch->box_x = 0;
    ch->base_pitch += def->pitch;
    ch->pitch = ch->base_pitch;
    if (ch->pos_base == 0 && ch->attach_pos == 0) {
        sceVu0CopyVector(&pos, &ch->pos);
    } else if (ch->pos_base != 0) {
        sceVu0CopyVector(&pos, (Vec *)(*ch->pos_base + ch->pos_offset));
    } else if (ch->attach_pos != 0) {
        sceVu0CopyVector(&pos, ch->attach_pos);
    }

    sceVu0ApplyMatrix(&rel, &frame_view, &pos);
    ch->prev_dist = sqrtf(sceVu0InnerProduct(&rel, &rel));
    FlushCache(0);
    if (Se_SetVoiceParams(i, snd_state.port[ch->group], ch->unk_04, ch->unk_06, ch->looped) < 0) {
        return -1;
    }

    ch->active = 1;

    return i;
}

s8 snd_emit_enabled = 1;
