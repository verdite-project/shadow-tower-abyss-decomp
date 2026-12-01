#include "m2c.h"
#include "game/data.h"
#include "game/sound.h"
#include "game/map_object_records.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/math.h"
#include "sdk/eekernel.h"
#include "sdk/libcdvd.h"

typedef struct {
    s32 a;
    u32 size;
    s32 b;
    s32 c;
    s8 data[1];
} H;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 pad;
    s16 h;
    s16 vol;
} St_Strm_Update;

typedef struct {
    s8 a;
    s8 b;
    s8 c;
    s8 lo : 2;
    s8 hi : 6;
} E;

extern u32 sound_bank_load_bss_0022F088[];
extern u32 sound_bank_load_bss_0022F08C[];
extern u8 sound_sbss_00201ED4[4];
extern Flags8 sound_bank_load_bss_0022EC40[];
extern s32 sound_bank_load_bss_0022F040[0x4];

/* .bss, from the top down (CodeWarrior writes it in reverse) */
SndEmitter snd_emit_0026F0D0[0x40];
f32 D_0026F090[0x10];

extern f32 sound_emitter_bss_002F16C0[];
extern f32 matrix_from_data_001F2160[4];
extern s16 D_00201EE2;
extern St_Strm_Update sound_emitter_sbss_00201EE0;
extern Vec matrix_from_data_001F2150;
extern s8 D_0022EC22[];
extern u8 D_0022EC21[];
extern s32 sound_bank_load_bss_00222BC0[0x2800];

void SndEmit_Update3D(SndEmitter *o);
void SndEmit_UpdateAmbientRandom(SndEmitter *o);
void SndEmit_UpdateLooping(SndEmitter *o);
s32 Snd_PlaySeAttached(s32 arg0, s8 arg1, f32 *arg2);
s32 Snd_PlaySe(s32 arg0, s8 arg1);
s32 Snd_StartRequest(void);
s32 Se_UploadBankB(s8, void *, u32);
s32 Rand_Next(void);

s32 SndBank_IopTransferC(H *arg0, u32 arg1) {
    s32 r = -1;
    s32 ret;
    s8 *p;

    switch (sound_bank_load_bss_0022F084[0]) {
    case 0:
        if (arg1 >= 4) {
            break;
        }
        p = &sound_bank_load_bss_0022EBC0[arg1];
        *p = Se_FindFreeSlot();
        if (*p == -1) {
            break;
        }
        if (arg0->size > 0x40000) {
            break;
        }
        sound_bank_load_bss_0022F08C[0] = arg0->size;
        sound_bank_load_bss_0022F084[0] = 1;
        sound_bank_load_bss_0022F080[0] = 0;
        sound_bank_load_bss_0022F088[0] = 0;
    case 1: {
        s8 *p = (s8 *)((s32)arg0->data + ((arg0->c + 0xF) & ~0xF));

        sound_bank_load_bss_0022F088[0] = sound_bank_load_bss_0022F08C[0];
        memcpy(sound_bank_load_bss_0022F090, p, sound_bank_load_bss_0022F088[0]);
    }
        FlushCache(0);
        sound_bank_load_bss_0022F084[0] = 2;
    case 2:
        ret = Se_UploadBankB(sound_bank_load_bss_0022EBC0[arg1], sound_bank_load_bss_0022F090,
                sound_bank_load_bss_0022F088[0]);
        if (ret == 1) {
            sound_bank_load_bss_0022F084[0] = 3;
            goto st3;
        }
        if (ret == 0) {
            r = 0;
            break;
        }
        sound_bank_load_bss_0022F084[0] = 0;
        break;
    case 3:
st3:
        sound_bank_load_bss_0022F084[0] = 0;
        r = 1;
        break;
    default:
        sound_bank_load_bss_0022F084[0] = 0;
        break;
    }
    FlushCache(0);
    return r;
}

s32 Snd_StopStream(s32 i) {
    Flags8 *f;
    s32 j;

    sound_sbss_00201ED4[i] = 0;
    f = &sound_bank_load_bss_0022EC40[i];
    if (f->f.b1) {
        sound_bank_load_bss_0022EC44[0] = 1;
        f->f.b1 = 0;
        sound_bank_load_bss_0022F040[i * 4] = 0;
    }
    f->f.b0 = 0;
    f->f.b2 = 0;
    sound_bank_load_bss_0022EC48[0] = 0;
    for (j = 0; j < 4; j++) {
        if (!(sound_bank_load_bss_0022EC40[j].f.b0 != 0) == 0) {
            sound_bank_load_bss_0022EC48[0] = 1;
            break;
        }
    }
    return 0;
}

void SndEmit_StopAllA(void) {
    s32 n = 64;
    SndEmitter *e = snd_emit_0026F0D0;

    while (n--) {
        if (e->ch != -1) {
            SndCh_Stop(e->ch);
            e->ch = -1;
        }
        if (e->type == 2 || e->type == 3) {
            SndCh_Stop(e->ch2);
            e->ch2 = -1;
        }
        e++;
    }
}

void SndEmit_SetEnabled(s32 arg0) {
    sound_emitter_sdata_00201C38 = arg0;
}

void SndEmit_Update(void) {
    SndEmitter *p;
    s32 n;

    if (sound_emitter_sbss_00201ED8 != 0) {
        sound_emitter_sbss_00201ED8 = 0;
        return;
    }
    if ((*(u8 *)&sound_emitter_sdata_00201C38) != 0) {
        sceVu0InversMatrix(D_0026F090, sound_emitter_bss_002F16C0);
        n = 0x40;
        p = snd_emit_0026F0D0;
        while (n--) {
            if (p->active) {
                if (p->type == 0) {
                    SndEmit_UpdateLooping(p);
                } else if (p->type == 1) {
                    SndEmit_UpdateAmbientRandom(p);
                } else if (p->type == 2 || p->type == 3) {
                    SndEmit_Update3D(p);
                }
            }
            p++;
        }
    }
}

void SndEmit_OffsetPositions(f32 *v) {
    s32 n = 64;
    SndEmitter *e = snd_emit_0026F0D0;

    while (n--) {
        if (e->active) {
            sceVu0AddVector(e->pos, e->pos, v);
            if (e->type == 1) {
                sceVu0AddVector(e->unk_30, e->unk_30, v);
            }
        }
        e++;
    }
    SndCh_OffsetPositions(v);
    sound_emitter_sbss_00201ED8 = 1;
}

void SndEmit_StopAllB(void) {
    s32 n = 64;
    SndEmitter *e = snd_emit_0026F0D0;

    while (n--) {
        if (e->ch != -1) {
            SndCh_Stop(e->ch);
            e->ch = -1;
        }
        if (e->type == 2 || e->type == 3) {
            SndCh_Stop(e->ch2);
            e->ch2 = -1;
        }
        e->active = 0;
        e++;
    }
}

void SndEmit_KillAll(void) {
    s32 n = 64;
    SndEmitter *e = snd_emit_0026F0D0;

    while (n--) {
        if (e->ch != -1) {
            SndCh_StopNow(e->ch);
            e->ch = -1;
        }
        if ((e->type == 2 || e->type == 3) && e->type != -1) {
            SndCh_StopNow(e->ch2);
            e->ch2 = -1;
        }
        e->active = 0;
        e++;
    }
}

void SndEmit_SpawnFromMap(MapObjArea *area) {
    MapSeSource *s;
    SndEmitter *o;
    s32 i;
    s32 j;

    for (i = 0; i < area->se_count; i++) {
        s = &((MapSeSource *)area->se)[i];
        o = NULL;
        for (j = 0; j < 0x40; j++) {
            if (snd_emit_0026F0D0[j].active == 0) {
                o = &snd_emit_0026F0D0[j];
                break;
            }
        }
        if (o == NULL) {
            return;
        }
        o->sound_id = s->sound_id;
        o->ch = -1;
        o->radius = s->pos[3];
        if (s->type == 2 || s->type == 3) {
            o->sound_id2 = s->sound_id2;
            o->ch2 = -1;
        } else {
            o->unk_18 = s->unk_28;
            o->unk_14 = s->unk_10[3];
        }
        o->falloff = s->falloff;
        o->volume = s->volume;
        sceVu0CopyVector(o->pos, s->pos);
        sceVu0AddVector(o->pos, o->pos, &area->offset);
        sceVu0CopyVector(o->unk_30, s->unk_10);
        o->pos[3] = 1.0f;
        o->unk_30[3] = 1.0f;
        o->type = s->type;
        o->use_box = s->use_box;
        o->box[0] = 0.5f * s->size[0];
        o->box[1] = 0.5f * s->size[1];
        o->box[2] = 0.5f * s->size[2];
        o->active = 1;
    }
}

void SndEmit_Init(void) {
    s32 n = 64;
    SndEmitter *e = snd_emit_0026F0D0;

    while (n--) {
        e->sound_id = -1;
        e->ch = -1;
        e->ch2 = 0;
        e->sound_id2 = 0;
        e->falloff = 0;
        e->radius = 0;
        e->volume = 0;
        e->active = 0;
        e->type = 0;
        sceVu0CopyVector(e->pos, matrix_from_data_001F2160);
        sceVu0CopyVector(e->unk_30, matrix_from_data_001F2160);
        e++;
    }
}

void SndEmit_Update3D(SndEmitter *o) {
    f32 d[4];
    f32 e[4];
    f32 w[4];
    s32 in;
    s16 vol;
    f32 dist;
    f32 g;
    f32 ex;
    f32 v;
    f32 dd;

    sceVu0ApplyMatrix(d, sound_emitter_bss_002F16C0, o->pos);
    if (o->use_box == 0) {
        dist = sceVu0InnerProduct(d, d);
        g = o->radius + o->falloff;
        in = dist < g * g;
    } else {
        sceVu0ApplyMatrix(e, D_0026F090, matrix_from_data_001F2160);
        d[0] = fabsf(o->pos[0] - e[0]);
        d[1] = fabsf(o->pos[1] - e[1]);
        d[2] = fabsf(o->pos[2] - e[2]);
        if (d[0] <= o->box[0] + o->falloff && d[1] <= o->box[1] + o->falloff &&
                d[2] <= o->box[2] + o->falloff) {
            in = 1;
        } else {
            in = 0;
        }
    }
    if (o->type == 3) {
        if (o->use_box == 0) {
            if (in) {
                dist = sqrtf(sceVu0InnerProduct(d, d));
                ex = o->radius;
                if (!(dist <= ex)) {
                    ex = dist - ex;
                    g = 0.0f;
                    if (!(o->falloff <= g)) {
                        g = expf(-4.84418678f / o->falloff * ex);
                    }
                    vol = (s32)(o->volume * g);
                } else {
                    vol = o->volume;
                }
            }
        } else {
            if (in) {
                w[0] = d[0] > o->box[0] ? d[0] - o->box[0] : 0.0f;
                w[1] = d[1] > o->box[1] ? d[1] - o->box[1] : 0.0f;
                w[2] = d[2] > o->box[2] ? d[2] - o->box[2] : 0.0f;
                w[3] = 1.0f;
                dd = sqrtf(sceVu0InnerProduct(w, w));
                if (!(o->falloff <= dd)) {
                    if (!(o->falloff <= 0.0f)) {
                        expf(-4.84418678f / o->falloff * dd);
                    }
                } else {
                    vol = o->volume;
                }
            }
        }
    }
    if (o->ch == -1) {
        if (in) {
            o->ch = Snd_PlaySe(o->sound_id, o->volume);
            if (o->type == 2) {
                SndCh_SetPitch(o->ch, 0);
                SndCh_SetVolume(o->ch, -1);
            } else {
                SndCh_SetVolume(o->ch, vol);
            }
        }
    } else {
        if (!in) {
            SndCh_Stop(o->ch);
            o->ch = -1;
        }
        if (SndCh_IsPlaying(o->ch) == 0) {
            o->ch = -1;
        } else {
            SndCh_SetVolume(o->ch, vol);
        }
    }
    if (o->ch2 == -1) {
        if (in) {
            o->ch2 = Snd_PlaySe(o->sound_id2, o->volume);
            if (o->type == 2) {
                SndCh_SetPitch(o->ch2, 0);
                SndCh_SetVolume(o->ch2, -1);
            } else {
                SndCh_SetVolume(o->ch2, vol);
            }
        }
    } else {
        if (!in) {
            SndCh_Stop(o->ch2);
            o->ch2 = -1;
        }
        if (SndCh_IsPlaying(o->ch2) == 0) {
            o->ch2 = -1;
        } else {
            SndCh_SetVolume(o->ch2, vol);
        }
    }
}

void SndEmit_UpdateAmbientRandom(SndEmitter *o) {
    f32 d[4];
    f32 a;

    if (o->ch == -1) {
        sceVu0ApplyMatrix(d, sound_emitter_bss_002F16C0, o->pos);
        a = sceVu0InnerProduct(d, d);
        if (a < o->radius * o->radius) {
            if (!(o->falloff <=
                        0.000015259022f * (f32)((u32)Rand_Next() & 0xFFFF) +
                                o->unk_14 * (0.000015259022f * (f32)((u32)Rand_Next() & 0xFFFF) -
                                                    0.5f))) {
                a = 6.283184f * (0.000015259022f * (f32)((u32)Rand_Next() & 0xFFFF) - 0.5f);
                o->unk_30[0] = o->unk_18 * cosf(a);
                o->unk_30[1] = o->pos[1];
                o->unk_30[2] = o->unk_18 * sinf(a);
                o->unk_30[3] = 1.0f;
                sceVu0ApplyMatrix(o->unk_30, D_0026F090, o->unk_30);
                o->ch = Snd_PlaySeAttached(o->sound_id, o->volume, o->unk_30);
            }
        }
    } else if (SndCh_IsPlaying(o->ch) == 0) {
        o->ch = -1;
    }
}

void SndEmit_UpdateLooping(SndEmitter *o) {
    f32 d[4];
    f32 t[2];
    f32 a;

    if (o->ch != -1) {
        sceVu0ApplyMatrix(d, sound_emitter_bss_002F16C0, o->pos);
        a = sceVu0InnerProduct(d, d);
        if (!(a <= (o->radius + o->falloff) * (o->radius + o->falloff))) {
            SndCh_StopNow(o->ch);
            o->ch = -1;
        }
    } else {
        sceVu0ApplyMatrix(d, sound_emitter_bss_002F16C0, o->pos);
        a = sceVu0InnerProduct(d, d);
        if (a < (o->radius + o->falloff) * (o->radius + o->falloff)) {
            o->ch = Snd_PlaySeAttached(o->sound_id, o->volume, o->pos);
            if (o->ch != -1) {
                SndCh_SetFalloff(o->ch, o->unk_14);
                SndCh_SetRange(o->ch, o->unk_18);
                t[0] = o->radius;
                t[1] = o->falloff;
                SndCh_GetPosition(o->ch, t);
                SndCh_SetPosition(o->ch, o->unk_30);
            }
        }
    }
}

s16 Strm_GetParam(void) {
    return sound_emitter_sbss_00201EE4;
}

void Strm_SetVolume(u16 v) {
    if (v < 0) {
        v = 0;
    }
    if (v > 0x7FFF) {
        v = 0x7FFF;
    }
    sound_emitter_sbss_00201EE0.vol = v;
    if (sound_emitter_sbss_00201EE0.b1) {
        Strm_DrvSetVolume(1, sound_emitter_sbss_00201EE0.vol, sound_emitter_sbss_00201EE0.vol);
    }
}

void Strm_Stop(void) {
    if (((Rec1 *)&sound_emitter_sbss_00201EE0)->f) {
        int v = 0;

        Strm_DrvStop(1);
        Strm_DrvSetParamA(1);
        Strm_DrvClose();
        SndDrv_CallRpcSyncWait();
        ((Rec1 *)&sound_emitter_sbss_00201EE0)->f = v;
    }
}

void Strm_SetFadeStep(s32 arg0) {
    D_00201EE2 = arg0;
}

void Strm_Update(void) {
    if (!sound_emitter_sbss_00201EE0.b1) {
        return;
    }
    if (Strm_DrvGetStatus() == 0) {
        return;
    }
    if (sound_emitter_sbss_00201EE0.b0) {
        Strm_DrvSetMode(1, sound_emitter_sbss_00201EE0.b2 != 0);
        sound_emitter_sbss_00201EE0.b0 = 0;
    }
    if (sound_emitter_sbss_00201EE0.h != 0) {
        sound_emitter_sbss_00201EE0.vol += sound_emitter_sbss_00201EE0.h;
        if (sound_emitter_sbss_00201EE0.vol < 0) {
            sound_emitter_sbss_00201EE0.vol = 0;
        }
        if (sound_emitter_sbss_00201EE0.vol > 0x7FFF) {
            sound_emitter_sbss_00201EE0.vol = 0x7FFF;
        }
        Strm_DrvSetVolume(1, sound_emitter_sbss_00201EE0.vol, sound_emitter_sbss_00201EE0.vol);
    }
}

s32 Strm_PlayFile(s32 arg0, s32 arg1, s32 arg2) {
    s32 i = 0;
    s32 info[12];
    u8 name[0x100];

    if (sound_emitter_sbss_00201EE0.b1) {
        return -1;
    }
    SndDrv_CallRpcSyncWaitB();
    Strm_DrvInit();
    sound_emitter_sbss_00201EE0.vol = (D_0022EBD9[0] * 0x3FFF) / 127;
    Strm_DrvSetVolume(1, sound_emitter_sbss_00201EE0.vol, sound_emitter_sbss_00201EE0.vol);
    if (arg2) {
        sound_emitter_sbss_00201EE0.b2 = 1;
    } else {
        sound_emitter_sbss_00201EE0.b2 = 0;
    }
    if (arg1 == 0) {
        sprintf(name, "%s;1", arg0);
        while (sceCdSearchFile(info, name) == 0) {
            s32 r = sceCdGetError();

            i++;
            if (r == 0) {
                if (i > 10) {
                    Strm_DrvClose();
                    return -1;
                }
                memset(info, 0, 0x24);
                break;
            }
        }
        FlushCache(0);
        Strm_DrvOpen(1, info[0], 0x10000);
        sound_emitter_sbss_00201EE0.b0 = 1;
    } else {
        sprintf(name, "%s", arg0);
        Strm_DrvOpenFile(1, name, 0x10000);
        while (Strm_DrvGetStatus() == 0) {
        }
        if (Strm_DrvSetMode(1, sound_emitter_sbss_00201EE0.b2 != 0) == 0) {
            Strm_DrvClose();
            return -1;
        }
        sound_emitter_sbss_00201EE0.b0 = 0;
    }
    sound_emitter_sbss_00201EE0.h = 0;
    sound_emitter_sbss_00201EE0.b1 = 1;
    return 0;
}

void SndCh_Update3D(SndCh *s) {
    Vec v;
    Vec a;
    Vec pos;
    Vec d;
    f32 dist;
    f32 pan;
    f32 vol;
    f32 ang;
    f32 diff;
    f32 f;
    f32 r;
    s32 cur;
    s32 n;

    if (s->pos_base == 0 && s->attach_pos == 0) {
        sceVu0CopyVector(&pos, &s->pos);
    } else if (s->pos_base != 0) {
        sceVu0CopyVector(&pos, (Vec *)(*s->pos_base + s->pos_offset));
    } else if (s->attach_pos != 0) {
        sceVu0CopyVector(&pos, s->attach_pos);
    }
    sceVu0ApplyMatrix(&v, &sound_emitter_bss_002F16C0, &pos);
    ang = atan2f(v.z, v.x);
    switch (sound_bank_load_bss_0022EC14[0]) {
    case 0:
        pan = -256.0f;
        break;
    case 1:
        pan = 162.65636f * (ang - PI);
        if (pan < -511.0f) {
            pan += 1022.0f;
        }
        if (!(pan <= 511.0f)) {
            pan -= 1022.0f;
        }
        pan = pan < 0.0f ? pan : -pan;
        cur = s->pan;
        diff = pan - cur;
        n = diff;
        n = n < 0 ? -n : n;
        if (n > 32) {
            pan = cur + 32.0f * diff / n;
        }
        break;
    case 2:
        pan = 162.65636f * (ang - PI);
        cur = s->pan;
        if (cur > -1024 && cur < -767 && !(pan <= -256.0f)) {
            pan -= 1024.0f;
        } else if (cur > -1536 && cur < -1023) {
            if (!(pan <= -768.0f)) {
                pan -= 1024.0f;
            }
        } else if (cur < -1535) {
            if (pan <= -256.0f) {
                pan -= 1024.0f;
            }
        } else if (cur > -256) {
            if (pan < -768.0f) {
                pan -= 1024.0f;
            }
        }
        diff = pan - cur;
        n = diff;
        n = n < 0 ? -n : n;
        if (n > 32) {
            if (n > 1024) {
                pan = cur - 32.0f * diff / n;
                if (pan <= -2048.0f) {
                    pan += 2048.0f;
                }
                if (!(pan <= 0.0f)) {
                    pan -= 2048.0f;
                }
            } else {
                pan = cur + 32.0f * diff / n;
            }
        }
        break;
    default:
        pan = -256.0f;
        break;
    }
    cur = s->pan;
    diff = pan - cur;
    n = diff;
    n = n < 0 ? -n : n;
    if (n > 32) {
        if (n > 1024) {
            pan = cur - 32.0f * diff / n;
            if (pan <= -2048.0f) {
                pan += 2048.0f;
            }
            if (!(pan <= 0.0f)) {
                pan -= 2048.0f;
            }
        } else {
            pan = cur + 32.0f * diff / n;
        }
    }
    if (s->box_mode == 0) {
        dist = sqrtf(sceVu0InnerProduct(&v, &v));
        if (dist > s->inner_radius) {
            r = dist - s->inner_radius;
            f = (s->falloff > 0.0f) ? expf(-4.8441868f / s->falloff * r) : 0.0f;
            s->volume = s->base_volume * f;
        } else {
            s->volume = s->base_volume;
        }
    } else {
        a.x = fabsf(v.x);
        a.y = fabsf(v.y);
        a.z = fabsf(v.z);
        if (a.x > s->box_x || a.y > s->box_y || a.z > s->box_z) {
            d.x = (a.x > s->box_x) ? a.x - s->box_x : 0.0f;
            d.y = (a.y > s->box_y) ? a.y - s->box_y : 0.0f;
            d.z = (a.z > s->box_z) ? a.z - s->box_z : 0.0f;
            d.w = 1.0f;
            f = sceVu0InnerProduct(&d, &d);
            r = s->falloff * s->falloff;
            if (r > f) {
                f = (r - f) / r;
                f = f < 0.0f ? 0.0f : f;
                s->volume = s->base_volume * f;
            } else {
                s->volume = 0;
            }
        } else {
            s->volume = s->base_volume;
        }
    }
    vol = 24.0f * (s->prev_dist - dist) / (34000.0f - 30.0f * (s->prev_dist - dist));
    if (fabsf(vol) < 0.00390625f) {
        vol = 0.0f;
    }
    vol += 1.0f;
    if (vol < 0.0f) {
        vol = 0.0625f;
    }
    if (!(vol <= 1.125f)) {
        vol = 1.125f;
    }
    f = vol * s->base_pitch;
    if (vol < 1.0f) {
        f += 0.999f;
    }
    s->pitch = f;
    s->prev_dist = dist;
    if (!(s->dir_power <= 0.0f)) {
        sceVu0Normalize(&a, &s->dir);
        sceVu0ApplyMatrix(&a, &sound_emitter_bss_002F16C0, &a);
        f = sceVu0InnerProduct(&a, &matrix_from_data_001F2150);
        f = 1.0f - f;
        s->volume = s->volume * powf(0.5f * f, s->dir_power);
    }
    s->pan = pan;
}

static inline SndCh *SndCh_Get(s32 i) {
    if (0 <= i && i < 63) {
        return &snd_ch_0022CBC0[i];
    }
    return NULL;
}

s32 SndCh_IsPlaying(s32 i) {
    SndCh *e = SndCh_Get(i);

    if (e) {
        return e->active;
    }
    return 0;
}

s32 SndCh_SetVolume(s32 a, s16 v) {
    SndCh *s = SndCh_Get(a);

    if (s == 0) {
        return -1;
    }
    if (v < 0) {
        v = 0;
    }
    if (v > 0x7F) {
        v = 0x7F;
    }
    s->volume = v;
    return 0;
}

s32 SndCh_SetPitch(s32 i, s16 v) {
    SndCh *s = SndCh_Get(i);

    if (s == 0) {
        return -1;
    }
    s->pitch = v;
    return 0;
}

s32 SndCh_GetPosition(s32 arg0, f32 *arg1) {
    SndCh *s = SndCh_Get(arg0);

    if (s == 0) {
        return -1;
    }
    s->inner_radius = arg1[0];
    s->falloff = arg1[1];
    return 0;
}

s32 SndCh_SetPosition(s32 a, Vec *b) {
    SndCh *s = SndCh_Get(a);

    if (s == 0) {
        return -1;
    }
    sceVu0CopyVector(&s->dir, b);
    return 0;
}

s32 SndCh_SetRange(s32 arg0, f32 f) {
    SndCh *s = SndCh_Get(arg0);

    if (s == 0) {
        return -1;
    }
    if (f < 0.0f) {
        f = 0.0f;
    }
    s->dir_power = f;
    return 0;
}

s32 SndCh_SetFalloff(s32 i, f32 v) {
    SndCh *s = SndCh_Get(i);

    if (s == NULL) {
        return -1;
    }
    if (v < 0.0f) {
        v = 0.0f;
    }
    s->unk_40 = v;
    return 0;
}

s32 SndCh_SetPositionStatic(s32 arg0, f32 *v) {
    SndCh *p = SndCh_Get(arg0);

    if (p == NULL) {
        return -1;
    }
    p->pos_base = 0;
    p->pos_offset = 0;
    sceVu0CopyVector(&p->pos, v);
    return 0;
}

void Snd_RequestStopAll(void) {
    if ((*sound_bank_load_bss_0022EC20) != 0) {
        (*D_0022EC22) = 1;
    }
}

void Snd_SetMasterVolume(s32 v) {
    if (v > 0x7F) {
        v = 0x7F;
    }
    if (v < 0) {
        v = 0;
    }
    Bgm_SetVolume(v * 129, v * 129);
    Bgm_Resume();
    D_0022EC21[0] = v;
    sound_bank_load_bss_0022EC20[0] = 1;
    D_0022EC22[0] = 0;
}

s32 SndCh_Stop(s32 arg0) {
    SndCh *e = SndCh_Get(arg0);

    if (e != NULL) {
        e->state = 1;
        return 0;
    }
    return -1;
}

s32 SndCh_StopNow(s32 arg0) {
    SndCh *p = SndCh_Get(arg0);

    if (p == NULL) {
        return -1;
    }
    if (Se_StopVoice(p->voice) == -1) {
        return -1;
    }
    p->active = 0;
    return 0;
}

void Snd_PlaySeVolPan(s32 arg0, s32 arg1, s32 *arg2, s32 arg3) {
    snd_request_00201ED0->sound_id = arg0;
    snd_request_00201ED0->attach_pos = NULL;
    snd_request_00201ED0->pos_base = arg2;
    snd_request_00201ED0->pos_offset = arg3;
    snd_request_00201ED0->state = 4;
    snd_request_00201ED0->base_volume = (s16)(arg1 & 0xFF);
    Snd_StartRequest();
}

s32 Snd_PlaySeAttached(s32 arg0, s8 arg1, f32 *arg2) {
    snd_request_00201ED0->sound_id = arg0;
    snd_request_00201ED0->attach_pos = arg2;
    snd_request_00201ED0->pos_base = NULL;
    snd_request_00201ED0->pos_offset = 0;
    snd_request_00201ED0->state = 4;
    snd_request_00201ED0->base_volume = (u8)arg1;
    return Snd_StartRequest();
}

void Snd_PlaySeAt(s32 a, u8 b, f32 *v) {
    snd_request_00201ED0->sound_id = a;
    snd_request_00201ED0->state = 4;
    snd_request_00201ED0->base_volume = b;
    snd_request_00201ED0->attach_pos = 0;
    snd_request_00201ED0->pos_base = 0;
    sceVu0CopyVector(&snd_request_00201ED0->pos, v);
    Snd_StartRequest();
}

s32 Snd_PlaySe(s32 arg0, s8 arg1) {
    snd_request_00201ED0->sound_id = arg0;
    snd_request_00201ED0->state = 0;
    snd_request_00201ED0->base_volume = (u8)arg1;
    snd_request_00201ED0->volume = snd_request_00201ED0->base_volume;
    snd_request_00201ED0->attach_pos = NULL;
    snd_request_00201ED0->pos_base = NULL;
    return Snd_StartRequest();
}

s32 Snd_StartRequest(void) {
    E *e;
    SndCh *s;
    s32 i;
    s32 id;
    s32 st;
    Vec b;
    Vec a;

    s = 0;
    id = snd_request_00201ED0->sound_id;
    if (id < 0 || id >= 0x2800) {
        return -1;
    }
    e = &sound_bank_load_bss_00222BC0[id];
    if (!Snd_GetStreamFlag(e->c)) {
        return -1;
    }
    st = sound_emitter_sbss_00201EE8;
    for (i = st; i < 0x3F; i++) {
        if (snd_ch_0022CBC0[i].active == 0) {
            s = &snd_ch_0022CBC0[i];
            break;
        }
    }
    if (s == 0) {
        for (i = 0; i < st; i++) {
            if (snd_ch_0022CBC0[i].active == 0) {
                s = &snd_ch_0022CBC0[i];
                break;
            }
        }
    }
    sound_emitter_sbss_00201EE8 = (st + 1) % 0x3F;
    if (s == 0) {
        return -1;
    }
    if (i == 0x3F) {
        return -1;
    }
    s->voice = i;
    s->sound_id = snd_request_00201ED0->sound_id;
    sceVu0CopyVector(&s->pos, &snd_request_00201ED0->pos);
    s->attach_pos = snd_request_00201ED0->attach_pos;
    s->pos_base = snd_request_00201ED0->pos_base;
    s->pos_offset = snd_request_00201ED0->pos_offset;
    s->state = snd_request_00201ED0->state;
    s->base_volume = snd_request_00201ED0->base_volume;
    s->volume = snd_request_00201ED0->volume;
    s->pan = -0x100;
    s->inner_radius = D_00201EC4;
    s->falloff = sound_bank_load_sbss_00201EC0;
    s->unk_04 = e->a;
    s->unk_06 = e->b;
    s->group = e->c;
    s->looped = e->lo;
    s->restart = 0;
    s->pitch = 0x100;
    s->base_pitch = 0x100;
    s->dir_power = 0;
    s->unk_40 = 0;
    s->box_mode = 0;
    s->box_z = 0;
    s->box_y = 0;
    s->box_x = 0;
    s->base_pitch += e->hi;
    s->pitch = s->base_pitch;
    if (s->pos_base == 0 && s->attach_pos == 0) {
        sceVu0CopyVector(&a, &s->pos);
    } else if (s->pos_base != 0) {
        sceVu0CopyVector(&a, (Vec *)(*s->pos_base + s->pos_offset));
    } else if (s->attach_pos != 0) {
        sceVu0CopyVector(&a, s->attach_pos);
    }
    sceVu0ApplyMatrix(&b, &sound_emitter_bss_002F16C0, &a);
    s->prev_dist = sqrtf(sceVu0InnerProduct(&b, &b));
    FlushCache(0);
    if (Se_SetVoiceParams(
                i, sound_bank_load_bss_0022EBC8[s->group], s->unk_04, s->unk_06, s->looped) < 0) {
        return -1;
    }
    s->active = 1;
    return i;
}

/* .rodata */
