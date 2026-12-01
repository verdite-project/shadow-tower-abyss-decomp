#include "m2c.h"
#include "game/data.h"
#include "game/sound.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/math.h"
#include "sdk/eekernel.h"
#include "sdk/libcdvd.h"

typedef struct {
    s32 a;
    s32 b;
    char p8[0x10];
    s32 x18;
    char p1c;
    u8 b1d;
    s16 h1e;
    char p20[0x30];
} Rec50;

typedef struct {
    s8 on;
    s8 idx;
    s8 x2;
    s8 x3;
    s16 x4;
    s16 x6;
    s16 x8;
    s16 xA;
    s16 xC;
    s8 xE;
    s8 xF;
    u8 p10[0x40];
    Vec v;
    u8 p60[0x20];
} Rec80a;

typedef struct {
    s32 a;
    u32 size;
    s32 b;
    s32 c;
    s8 data[1];
} H;

typedef struct {
    s32 a;
    s32 b;
    char p8[0x10];
    s32 x18;
    char p1c[2];
    s16 h1e;
    char p20[0x30];
} E_SndEmit_StopAllA;

typedef struct {
    u8 pad[0x1D];
    s8 b1D;
    s16 h1E;
    u8 pad2[0x30];
} S_SndEmit_Update;

typedef struct {
    char p0[0x1D];
    s8 b1d;
    s16 h1e;
    f32 v20[4];
    f32 v30[4];
    char p40[0x10];
} E_SndEmit_OffsetPositions;

typedef struct {
    Vec a;
    Vec b;
    u16 id;
    u16 type;
    f32 f24;
    s32 f28;
    s32 pad2c;
    u8 f30;
    u8 f31;
    u16 f32_;
    f32 s34, s38, s3c;
} Src;

typedef struct {
    s32 id;
    s32 m1;
    f32 f8;
    s32 fc;
    f32 f10;
    s32 f14;
    s32 f18;
    u8 f1c;
    s8 used;
    u16 type;
    Vec v20;
    Vec v30;
    f32 s40, s44, s48;
    s32 pad4c;
} Obj;

typedef struct {
    s32 a;
    s32 b;
    s32 x8;
    char pc[4];
    s32 x10;
    s32 x14;
    s32 x18;
    u8 b1c;
    u8 b1d;
    s16 h1e;
    f32 v20[4];
    f32 v30[4];
    char p40[0x10];
} E_SndEmit_Init;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 pad;
    s16 h;
    s16 vol;
} St_Strm_Update;

typedef struct {
    u8 p[0x3C];
    s16 x3C;
    u8 q[0x42];
} Snd_SndCh_SetPitch;

typedef struct {
    char p[0x24];
    f32 x24;
    f32 x28;
    char q[0x54];
} S_SndCh_GetPosition;

typedef struct {
    char p[0x44];
    f32 x44;
    char q[0x38];
} S_SndCh_SetRange;

typedef struct {
    u8 p[0x40];
    f32 x40;
    u8 r[0x3C];
} Snd_SndCh_SetFalloff;

typedef struct {
    s8 b0;
    s8 b1;
    char p2[0xE];
    Vec v;
    char p20[0x14];
    s32 x34;
    s32 x38;
    char rest[0x44];
} E_SndCh_SetPositionStatic;

typedef struct {
    u8 pad[0xE];
    s8 xE;
    u8 rest[0x71];
} E_SndCh_Stop;

typedef struct {
    s8 b0;
    s8 b1;
    char rest[0x7E];
} E_SndCh_StopNow;

typedef struct {
    char p0[0xA];
    u16 hA;
    char pc[2];
    u8 bE;
    char pf;
    f32 v[4];
    s32 x20;
    char p24[0xC];
    s32 x30;
    s32 x34;
} T;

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
E_SndEmit_StopAllA D_0026F0D0[0x40];
f32 D_0026F090[0x10];

extern f32 sound_emitter_bss_002F16C0[];
extern f32 matrix_from_data_001F2160[4];
extern s16 D_00201EE2;
extern St_Strm_Update sound_emitter_sbss_00201EE0;
extern Vec matrix_from_data_001F2150;
extern SndCh sound_bank_load_bss_0022CBC0[];
extern s8 D_0022EC22[];
extern u8 D_0022EC21[];
extern s32 sound_bank_load_bss_00222BC0[0x2800];

void SndEmit_Update3D(S_SndEmit_Update3D *o);
void SndEmit_UpdateAmbientRandom(Rec40e *o);
void SndEmit_UpdateLooping(Rec40e *o);
s32 SndCh_IsPlaying(s32 i);
s32 SndCh_SetVolume(s32 a, s16 v);
s32 SndCh_SetPitch(s32 i, s16 v);
s32 SndCh_SetPosition(s32 a, Vec *b);
s32 SndCh_SetRange(s32 arg0, f32 f);
s32 SndCh_SetFalloff(s32 i, f32 v);
s32 SndCh_StopNow(s32 arg0);
s32 Snd_PlaySeAttached(s32 arg0, s8 arg1, f32 *arg2);
s32 Snd_PlaySe(s32 arg0, s8 arg1);
s32 Snd_StartRequest(void);
s32 Se_UploadBankB(s8, void *, u32);
s32 Rand_Next(void);
s32 sceCdSearchFile(void *, void *);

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
    E_SndEmit_StopAllA *e = D_0026F0D0;

    while (n--) {
        if (e->b != -1) {
            SndCh_Stop(e->b);
            e->b = -1;
        }
        if (e->h1e == 2 || e->h1e == 3) {
            SndCh_Stop(e->x18);
            e->x18 = -1;
        }
        e++;
    }
}

void SndEmit_SetEnabled(s32 arg0) {
    sound_emitter_sdata_00201C38 = arg0;
}

void SndEmit_Update(void) {
    S_SndEmit_Update *p;
    s32 n;

    if (sound_emitter_sbss_00201ED8 != 0) {
        sound_emitter_sbss_00201ED8 = 0;
        return;
    }
    if ((*(u8 *)&sound_emitter_sdata_00201C38) != 0) {
        sceVu0InversMatrix(D_0026F090, sound_emitter_bss_002F16C0);
        n = 0x40;
        p = D_0026F0D0;
        while (n--) {
            if (p->b1D) {
                if (p->h1E == 0) {
                    SndEmit_UpdateLooping(p);
                } else if (p->h1E == 1) {
                    SndEmit_UpdateAmbientRandom(p);
                } else if (p->h1E == 2 || p->h1E == 3) {
                    SndEmit_Update3D(p);
                }
            }
            p++;
        }
    }
}

void SndEmit_OffsetPositions(f32 *v) {
    s32 n = 64;
    E_SndEmit_OffsetPositions *e = D_0026F0D0;

    while (n--) {
        if (e->b1d) {
            sceVu0AddVector(e->v20, e->v20, v);
            if (e->h1e == 1) {
                sceVu0AddVector(e->v30, e->v30, v);
            }
        }
        e++;
    }
    SndCh_OffsetPositions(v);
    sound_emitter_sbss_00201ED8 = 1;
}

void SndEmit_StopAllB(void) {
    s32 n = 64;
    Rec50 *e = D_0026F0D0;

    while (n--) {
        if (e->b != -1) {
            SndCh_Stop(e->b);
            e->b = -1;
        }
        if (e->h1e == 2 || e->h1e == 3) {
            SndCh_Stop(e->x18);
            e->x18 = -1;
        }
        e->b1d = 0;
        e++;
    }
}

void SndEmit_KillAll(void) {
    s32 n = 64;
    Rec50 *e = D_0026F0D0;

    while (n--) {
        if (e->b != -1) {
            SndCh_StopNow(e->b);
            e->b = -1;
        }
        if ((e->h1e == 2 || e->h1e == 3) && e->h1e != -1) {
            SndCh_StopNow(e->x18);
            e->x18 = -1;
        }
        e->b1d = 0;
        e++;
    }
}

void SndEmit_SpawnFromMap(s32 arg0) {
    Src *s;
    Obj *o;
    s32 i;
    s32 j;

    for (i = 0; i < *(u16 *)(arg0 + 0x7A); i++) {
        s = &(*(Src **)(arg0 + 0x14C))[i];
        o = NULL;
        for (j = 0; j < 0x40; j++) {
            if (((Obj *)D_0026F0D0)[j].used == 0) {
                o = &((Obj *)D_0026F0D0)[j];
                break;
            }
        }
        if (o == NULL) {
            return;
        }
        o->id = s->id;
        o->m1 = -1;
        o->f8 = s->a.w;
        if (s->type == 2 || s->type == 3) {
            o->f14 = s->f32_;
            o->f18 = -1;
        } else {
            *(f32 *)&o->f18 = *(f32 *)&s->f28;
            *(f32 *)&o->f14 = s->b.w;
        }
        o->f10 = s->f24;
        o->f1c = s->f30;
        sceVu0CopyVector(&o->v20, &s->a);
        sceVu0AddVector(&o->v20, &o->v20, (Vec *)(arg0 + 0x10));
        sceVu0CopyVector(&o->v30, &s->b);
        o->v20.w = 1.0f;
        o->v30.w = 1.0f;
        o->type = s->type;
        o->fc = s->f31;
        o->s40 = 0.5f * s->s34;
        o->s44 = 0.5f * s->s38;
        o->s48 = 0.5f * s->s3c;
        o->used = 1;
    }
}

void SndEmit_Init(void) {
    s32 n = 64;
    E_SndEmit_Init *e = D_0026F0D0;

    while (n--) {
        e->a = -1;
        e->b = -1;
        e->x18 = 0;
        e->x14 = 0;
        e->x10 = 0;
        e->x8 = 0;
        e->b1c = 0;
        e->b1d = 0;
        e->h1e = 0;
        sceVu0CopyVector(e->v20, matrix_from_data_001F2160);
        sceVu0CopyVector(e->v30, matrix_from_data_001F2160);
        e++;
    }
}

void SndEmit_Update3D(S_SndEmit_Update3D *o) {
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
    if (o->xC == 0) {
        dist = sceVu0InnerProduct(d, d);
        g = o->r + o->f10;
        in = dist < g * g;
    } else {
        sceVu0ApplyMatrix(e, D_0026F090, matrix_from_data_001F2160);
        d[0] = fabsf(o->pos[0] - e[0]);
        d[1] = fabsf(o->pos[1] - e[1]);
        d[2] = fabsf(o->pos[2] - e[2]);
        if (d[0] <= o->box[0] + o->f10 && d[1] <= o->box[1] + o->f10 &&
                d[2] <= o->box[2] + o->f10) {
            in = 1;
        } else {
            in = 0;
        }
    }
    if (o->x1E == 3) {
        if (o->xC == 0) {
            if (in) {
                dist = sqrtf(sceVu0InnerProduct(d, d));
                ex = o->r;
                if (!(dist <= ex)) {
                    ex = dist - ex;
                    g = 0.0f;
                    if (!(o->f10 <= g)) {
                        g = expf(-4.84418678f / o->f10 * ex);
                    }
                    vol = (s32)(o->s1C * g);
                } else {
                    vol = o->s1C;
                }
            }
        } else {
            if (in) {
                w[0] = d[0] > o->box[0] ? d[0] - o->box[0] : 0.0f;
                w[1] = d[1] > o->box[1] ? d[1] - o->box[1] : 0.0f;
                w[2] = d[2] > o->box[2] ? d[2] - o->box[2] : 0.0f;
                w[3] = 1.0f;
                dd = sqrtf(sceVu0InnerProduct(w, w));
                if (!(o->f10 <= dd)) {
                    if (!(o->f10 <= 0.0f)) {
                        expf(-4.84418678f / o->f10 * dd);
                    }
                } else {
                    vol = o->s1C;
                }
            }
        }
    }
    if (o->h == -1) {
        if (in) {
            o->h = Snd_PlaySe(o->id, o->s1C);
            if (o->x1E == 2) {
                SndCh_SetPitch(o->h, 0);
                SndCh_SetVolume(o->h, -1);
            } else {
                SndCh_SetVolume(o->h, vol);
            }
        }
    } else {
        if (!in) {
            SndCh_Stop(o->h);
            o->h = -1;
        }
        if (SndCh_IsPlaying(o->h) == 0) {
            o->h = -1;
        } else {
            SndCh_SetVolume(o->h, vol);
        }
    }
    if (o->h2 == -1) {
        if (in) {
            o->h2 = Snd_PlaySe(o->id2, o->s1C);
            if (o->x1E == 2) {
                SndCh_SetPitch(o->h2, 0);
                SndCh_SetVolume(o->h2, -1);
            } else {
                SndCh_SetVolume(o->h2, vol);
            }
        }
    } else {
        if (!in) {
            SndCh_Stop(o->h2);
            o->h2 = -1;
        }
        if (SndCh_IsPlaying(o->h2) == 0) {
            o->h2 = -1;
        } else {
            SndCh_SetVolume(o->h2, vol);
        }
    }
}

void SndEmit_UpdateAmbientRandom(Rec40e *o) {
    f32 d[4];
    f32 a;

    if (o->h == -1) {
        sceVu0ApplyMatrix(d, sound_emitter_bss_002F16C0, o->pos);
        a = sceVu0InnerProduct(d, d);
        if (a < o->r * o->r) {
            if (!(o->f10 <= 0.000015259022f * (f32)((u32)Rand_Next() & 0xFFFF) +
                                    o->f14 * (0.000015259022f * (f32)((u32)Rand_Next() & 0xFFFF) -
                                                     0.5f))) {
                a = 6.283184f * (0.000015259022f * (f32)((u32)Rand_Next() & 0xFFFF) - 0.5f);
                o->v[0] = o->f18 * cosf(a);
                o->v[1] = o->pos[1];
                o->v[2] = o->f18 * sinf(a);
                o->v[3] = 1.0f;
                sceVu0ApplyMatrix(o->v, D_0026F090, o->v);
                o->h = Snd_PlaySeAttached(o->id, o->s1C, o->v);
            }
        }
    } else if (SndCh_IsPlaying(o->h) == 0) {
        o->h = -1;
    }
}

void SndEmit_UpdateLooping(Rec40e *o) {
    f32 d[4];
    f32 t[2];
    f32 a;

    if (o->h != -1) {
        sceVu0ApplyMatrix(d, sound_emitter_bss_002F16C0, o->pos);
        a = sceVu0InnerProduct(d, d);
        if (!(a <= (o->r + o->f10) * (o->r + o->f10))) {
            SndCh_StopNow(o->h);
            o->h = -1;
        }
    } else {
        sceVu0ApplyMatrix(d, sound_emitter_bss_002F16C0, o->pos);
        a = sceVu0InnerProduct(d, d);
        if (a < (o->r + o->f10) * (o->r + o->f10)) {
            o->h = Snd_PlaySeAttached(o->id, o->s1C, o->pos);
            if (o->h != -1) {
                SndCh_SetFalloff(o->h, o->f14);
                SndCh_SetRange(o->h, o->f18);
                t[0] = o->r;
                t[1] = o->f10;
                SndCh_GetPosition(o->h, t);
                SndCh_SetPosition(o->h, o->v);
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

    if (s->x34 == 0 && s->x20 == 0) {
        sceVu0CopyVector(&pos, &s->x10);
    } else if (s->x34 != 0) {
        sceVu0CopyVector(&pos, (Vec *)(*s->x34 + s->x38));
    } else if (s->x20 != 0) {
        sceVu0CopyVector(&pos, (Vec *)s->x20);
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
        cur = s->xC;
        diff = pan - cur;
        n = diff;
        n = n < 0 ? -n : n;
        if (n > 32) {
            pan = cur + 32.0f * diff / n;
        }
        break;
    case 2:
        pan = 162.65636f * (ang - PI);
        cur = s->xC;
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
    cur = s->xC;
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
    if (s->x6Cb == 0) {
        dist = sqrtf(sceVu0InnerProduct(&v, &v));
        if (dist > s->x24) {
            r = dist - s->x24;
            f = (s->x28 > 0.0f) ? expf(-4.8441868f / s->x28 * r) : 0.0f;
            s->x8 = s->xA * f;
        } else {
            s->x8 = s->xA;
        }
    } else {
        a.x = fabsf(v.x);
        a.y = fabsf(v.y);
        a.z = fabsf(v.z);
        if (a.x > s->x60f || a.y > s->x64f || a.z > s->x68f) {
            d.x = (a.x > s->x60f) ? a.x - s->x60f : 0.0f;
            d.y = (a.y > s->x64f) ? a.y - s->x64f : 0.0f;
            d.z = (a.z > s->x68f) ? a.z - s->x68f : 0.0f;
            d.w = 1.0f;
            f = sceVu0InnerProduct(&d, &d);
            r = s->x28 * s->x28;
            if (r > f) {
                f = (r - f) / r;
                f = f < 0.0f ? 0.0f : f;
                s->x8 = s->xA * f;
            } else {
                s->x8 = 0;
            }
        } else {
            s->x8 = s->xA;
        }
    }
    vol = 24.0f * (s->x2C - dist) / (34000.0f - 30.0f * (s->x2C - dist));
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
    f = vol * s->x3E;
    if (vol < 1.0f) {
        f += 0.999f;
    }
    s->x3C = f;
    s->x2C = dist;
    if (!(s->x44f <= 0.0f)) {
        sceVu0Normalize(&a, &s->x50);
        sceVu0ApplyMatrix(&a, &sound_emitter_bss_002F16C0, &a);
        f = sceVu0InnerProduct(&a, &matrix_from_data_001F2150);
        f = 1.0f - f;
        s->x8 = s->x8 * powf(0.5f * f, s->x44f);
    }
    s->xC = pan;
}

static inline SndCh *get_SndCh_IsPlaying(s32 i) {
    if (0 <= i && i < 63) {
        return &sound_bank_load_bss_0022CBC0[i];
    }
    return 0;
}

s32 SndCh_IsPlaying(s32 i) {
    SndCh *e = get_SndCh_IsPlaying(i);

    if (e) {
        return e->x0;
    }
    return 0;
}

static inline Rec80a *get_SndCh_SetVolume(s32 i) {
    if (!(0 > i) && i < 0x3F) {
        return &sound_bank_load_bss_0022CBC0[i];
    }
    return 0;
}

s32 SndCh_SetVolume(s32 a, s16 v) {
    Rec80a *s = get_SndCh_SetVolume(a);

    if (s == 0) {
        return -1;
    }
    if (v < 0) {
        v = 0;
    }
    if (v > 0x7F) {
        v = 0x7F;
    }
    s->x8 = v;
    return 0;
}

static inline Snd_SndCh_SetPitch *get_SndCh_SetPitch(s32 i) {
    if (0 <= i && i < 0x3F) {
        return &sound_bank_load_bss_0022CBC0[i];
    }
    return 0;
}

s32 SndCh_SetPitch(s32 i, s16 v) {
    Snd_SndCh_SetPitch *s = get_SndCh_SetPitch(i);

    if (s == 0) {
        return -1;
    }
    s->x3C = v;
    return 0;
}

s32 SndCh_GetPosition(s32 arg0, f32 *arg1) {
    S_SndCh_GetPosition *s;

    if (!(0 > arg0) && arg0 < 0x3F) {
        s = &sound_bank_load_bss_0022CBC0[arg0];
    } else {
        s = 0;
    }
    if (s == 0) {
        return -1;
    }
    s->x24 = arg1[0];
    s->x28 = arg1[1];
    return 0;
}

static inline Rec80a *get_SndCh_SetPosition(s32 i) {
    if (!(0 > i) && i < 0x3F) {
        return &sound_bank_load_bss_0022CBC0[i];
    }
    return 0;
}

s32 SndCh_SetPosition(s32 a, Vec *b) {
    Rec80a *s = get_SndCh_SetPosition(a);

    if (s == 0) {
        return -1;
    }
    sceVu0CopyVector(&s->v, b);
    return 0;
}

s32 SndCh_SetRange(s32 arg0, f32 f) {
    S_SndCh_SetRange *s;

    if (!(0 > arg0) && arg0 < 0x3F) {
        s = &sound_bank_load_bss_0022CBC0[arg0];
    } else {
        s = 0;
    }
    if (s == 0) {
        return -1;
    }
    if (f < 0.0f) {
        f = 0.0f;
    }
    s->x44 = f;
    return 0;
}

static inline Snd_SndCh_SetFalloff *get_SndCh_SetFalloff(s32 i) {
    if (0 <= i && i < 0x3F) {
        return &sound_bank_load_bss_0022CBC0[i];
    }
    return NULL;
}

s32 SndCh_SetFalloff(s32 i, f32 v) {
    Snd_SndCh_SetFalloff *s = get_SndCh_SetFalloff(i);

    if (s == NULL) {
        return -1;
    }
    if (v < 0.0f) {
        v = 0.0f;
    }
    s->x40 = v;
    return 0;
}

static inline E_SndCh_SetPositionStatic *get_SndCh_SetPositionStatic(s32 i) {
    E_SndCh_SetPositionStatic *p;

    if (0 <= i && i < 0x3F) {
        p = &sound_bank_load_bss_0022CBC0[i];
    } else {
        p = NULL;
    }
    return p;
}

s32 SndCh_SetPositionStatic(s32 arg0, f32 *v) {
    E_SndCh_SetPositionStatic *p = get_SndCh_SetPositionStatic(arg0);

    if (p == NULL) {
        return -1;
    }
    p->x34 = 0;
    p->x38 = 0;
    sceVu0CopyVector(&p->v, v);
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
    E_SndCh_Stop *e;

    if (!(0 > arg0) && arg0 < 0x3F) {
        e = &sound_bank_load_bss_0022CBC0[arg0];
    } else {
        e = NULL;
    }
    if (e != NULL) {
        e->xE = 1;
        return 0;
    }
    return -1;
}

static inline E_SndCh_StopNow *get(s32 i) {
    E_SndCh_StopNow *p;

    if (0 <= i && i < 0x3F) {
        p = &sound_bank_load_bss_0022CBC0[i];
    } else {
        p = NULL;
    }
    return p;
}

s32 SndCh_StopNow(s32 arg0) {
    E_SndCh_StopNow *p = get(arg0);

    if (p == NULL) {
        return -1;
    }
    if (Se_StopVoice(p->b1) == -1) {
        return -1;
    }
    p->b0 = 0;
    return 0;
}

void Snd_PlaySeVolPan(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_FIELD((sound_emitter_sbss_00201ED0), s32 *, 0x30) = arg0;
    M2C_FIELD((sound_emitter_sbss_00201ED0), s32 *, 0x20) = 0;
    M2C_FIELD((sound_emitter_sbss_00201ED0), s32 *, 0x34) = arg2;
    M2C_FIELD((sound_emitter_sbss_00201ED0), s32 *, 0x38) = arg3;
    M2C_FIELD((sound_emitter_sbss_00201ED0), s8 *, 0xE) = 4;
    M2C_FIELD((sound_emitter_sbss_00201ED0), s16 *, 0xA) = (s16)(arg1 & 0xFF);
    Snd_StartRequest();
}

s32 Snd_PlaySeAttached(s32 arg0, s8 arg1, f32 *arg2) {
    M2C_FIELD((sound_emitter_sbss_00201ED0), s32 *, 0x30) = arg0;
    M2C_FIELD((sound_emitter_sbss_00201ED0), s32 *, 0x20) = (s32)arg2;
    M2C_FIELD((sound_emitter_sbss_00201ED0), s32 *, 0x34) = 0;
    M2C_FIELD((sound_emitter_sbss_00201ED0), s32 *, 0x38) = 0;
    M2C_FIELD((sound_emitter_sbss_00201ED0), s8 *, 0xE) = 4;
    M2C_FIELD((sound_emitter_sbss_00201ED0), s16 *, 0xA) = (s16)(u8)arg1;
    return Snd_StartRequest();
}

void Snd_PlaySeAt(s32 a, u8 b, f32 *v) {
    ((T *volatile)sound_emitter_sbss_00201ED0)->x30 = a;
    ((T *volatile)sound_emitter_sbss_00201ED0)->bE = 4;
    ((T *volatile)sound_emitter_sbss_00201ED0)->hA = b;
    ((T *volatile)sound_emitter_sbss_00201ED0)->x20 = 0;
    ((T *volatile)sound_emitter_sbss_00201ED0)->x34 = 0;
    sceVu0CopyVector(((T *volatile)sound_emitter_sbss_00201ED0)->v, v);
    Snd_StartRequest();
}

s32 Snd_PlaySe(s32 arg0, s8 arg1) {
    M2C_FIELD((sound_emitter_sbss_00201ED0), s32 *, 0x30) = arg0;
    M2C_FIELD((sound_emitter_sbss_00201ED0), s8 *, 0xE) = 0;
    M2C_FIELD((sound_emitter_sbss_00201ED0), s16 *, 0xA) = (s16)(u8)arg1;
    M2C_FIELD((sound_emitter_sbss_00201ED0), s16 *, 8) =
            (s16)M2C_FIELD((sound_emitter_sbss_00201ED0), s16 *, 0xA);
    M2C_FIELD((sound_emitter_sbss_00201ED0), s32 *, 0x20) = 0;
    M2C_FIELD((sound_emitter_sbss_00201ED0), s32 *, 0x34) = 0;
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
    id = sound_emitter_sbss_00201ED0->x30;
    if (id < 0 || id >= 0x2800) {
        return -1;
    }
    e = &sound_bank_load_bss_00222BC0[id];
    if (!Snd_GetStreamFlag(e->c)) {
        return -1;
    }
    st = sound_emitter_sbss_00201EE8;
    for (i = st; i < 0x3F; i++) {
        if (((SndCh *)sound_bank_load_bss_0022CBC0)[i].x0 == 0) {
            s = &((SndCh *)sound_bank_load_bss_0022CBC0)[i];
            break;
        }
    }
    if (s == 0) {
        for (i = 0; i < st; i++) {
            if (((SndCh *)sound_bank_load_bss_0022CBC0)[i].x0 == 0) {
                s = &((SndCh *)sound_bank_load_bss_0022CBC0)[i];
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
    s->x1 = i;
    s->x30 = sound_emitter_sbss_00201ED0->x30;
    sceVu0CopyVector(&s->x10, &sound_emitter_sbss_00201ED0->x10);
    s->x20 = sound_emitter_sbss_00201ED0->x20;
    s->x34 = sound_emitter_sbss_00201ED0->x34;
    s->x38 = sound_emitter_sbss_00201ED0->x38;
    s->xE = sound_emitter_sbss_00201ED0->xE;
    s->xA = sound_emitter_sbss_00201ED0->xA;
    s->x8 = sound_emitter_sbss_00201ED0->x8;
    s->xC = -0x100;
    s->x24 = D_00201EC4;
    s->x28 = sound_bank_load_sbss_00201EC0;
    s->x4 = e->a;
    s->x6 = e->b;
    s->x2 = e->c;
    s->xF = e->lo;
    s->x3 = 0;
    s->x3C = 0x100;
    s->x3E = 0x100;
    s->x44 = 0;
    s->x40 = 0;
    s->x6C = 0;
    s->x68 = 0;
    s->x64 = 0;
    s->x60 = 0;
    s->x3E += e->hi;
    s->x3C = s->x3E;
    if (s->x34 == 0 && s->x20 == 0) {
        sceVu0CopyVector(&a, &s->x10);
    } else if (s->x34 != 0) {
        sceVu0CopyVector(&a, (Vec *)(*s->x34 + s->x38));
    } else if (s->x20 != 0) {
        sceVu0CopyVector(&a, (Vec *)s->x20);
    }
    sceVu0ApplyMatrix(&b, &sound_emitter_bss_002F16C0, &a);
    s->x2C = sqrtf(sceVu0InnerProduct(&b, &b));
    FlushCache(0);
    if (Se_SetVoiceParams(i, sound_bank_load_bss_0022EBC8[s->x2], s->x4, s->x6, s->xF) < 0) {
        return -1;
    }
    s->x0 = 1;
    return i;
}

/* .rodata */
