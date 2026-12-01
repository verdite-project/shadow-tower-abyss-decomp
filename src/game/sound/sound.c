#include "common.h"
#include "game/player.h"
#include "m2c.h"
#include "actor.h"
#include "game/data.h"
#include "game/sound.h"
#include "game/ui.h"
#include "game/sound_types.h"
#include "sdk/libvu0.h"
#include "obj3d.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"
#include "sdk/libsdr.h"

typedef struct {
    s8 on;
    u8 p1[0xF];
    f32 v[4];
    s32 x20;
    u8 p24[0x10];
    s32 x34;
    u8 p38[0x48];
} Snd;

extern SndCh sound_bank_load_bss_0022CBC0[];
extern u8 sound_sbss_00201ED4[4];
extern u8 D_0022EC17[];
extern u32 sound_sbss_002022B8;
extern s32 *player_sbss_002022BC;
extern s32 D_0022F054[];
extern u8 D_0022EC15[];
extern u8 D_0022EBDA[];
extern s32 D_0022F064[];
extern Flags8 sound_bank_load_bss_0022EC40[];
extern s16 D_0022EC4A[];
extern s8 D_0022EBC9[];
extern s8 D_0022EBCB[];
extern s8 D_00201ED7;

/* .bss */
u8 sound_bank_load_bss_0022F090[0x40000];
s32 sound_bank_load_bss_0022F080[0x4];
s32 sound_bank_load_bss_0022F070[0x4];
s32 sound_bank_load_bss_0022F060[0x4];
s32 sound_bank_load_bss_0022F050[0x4];
s32 sound_bank_load_bss_0022F040[0x4];
/* .bss, from the top down (CodeWarrior writes it in reverse) */
s32 D_0022EC50[0xfc];
Flags8 sound_bank_load_bss_0022EC40[0x10 / sizeof(Flags8)];
u8 sound_bank_load_bss_0022EC20[0x20];
s32 sound_bank_load_bss_0022EC10[0x4];
Vec sound_bank_load_bss_0022EC00[0x1];
s32 sound_bank_load_bss_0022EBE0[0x8];
s8 sound_bank_load_bss_0022EBD0[0x10];
s8 sound_bank_load_bss_0022EBC0[0x10];
SndCh sound_bank_load_bss_0022EB40[0x80 / sizeof(SndCh)];
SndCh sound_bank_load_bss_0022CBC0[0x1F80 / sizeof(SndCh)];
s32 sound_bank_load_bss_00222BC0[0x2800];
u8 **sound_start_sbss_00201EBC;

void Snd_LoadBankWrap(s32 arg0) {
    Snd_LoadBank(((void *)arg0));
}

s32 Snd_CountActiveVoices(void) {
    s32 i;
    s32 n = 0;

    for (i = 0; i < 64; i++) {
        if (Se_IsVoiceActive(i) == 1) {
            n++;
        }
    }
    return n;
}

void SndCh_StopAllUnlooped(void) {
    s32 i;

    for (i = 0; i < 63; i++) {
        if (sound_bank_load_bss_0022CBC0[i].x0 && !sound_bank_load_bss_0022CBC0[i].xF) {
            sound_bank_load_bss_0022CBC0[i].xE = 1;
        }
    }
}

void SndCh_ResumePaused(void) {
    s32 i;

    for (i = 0; i < 63; i++) {
        if (((SndCh *)sound_bank_load_bss_0022CBC0)[i].x0 &&
                ((SndCh *)sound_bank_load_bss_0022CBC0)[i].xF &&
                ((SndCh *)sound_bank_load_bss_0022CBC0)[i].xE == 2) {
            ((SndCh *)sound_bank_load_bss_0022CBC0)[i].x3 = 1;
            ((SndCh *)sound_bank_load_bss_0022CBC0)[i].xE = 3;
            ((SndCh *)sound_bank_load_bss_0022CBC0)[i].x6E = 0;
        }
    }
}

void SndCh_PauseAll(void) {
    s32 i;

    for (i = 0; i < 63; i++) {
        if (((SndCh *)sound_bank_load_bss_0022CBC0)[i].x0 &&
                ((SndCh *)sound_bank_load_bss_0022CBC0)[i].xF &&
                ((SndCh *)sound_bank_load_bss_0022CBC0)[i].xE != 1) {
            ((SndCh *)sound_bank_load_bss_0022CBC0)[i].x6D =
                    ((SndCh *)sound_bank_load_bss_0022CBC0)[i].xE;
            ((SndCh *)sound_bank_load_bss_0022CBC0)[i].xE = 2;
        }
    }
}

void Snd_StopAll(void) {
    s32 i;

    Snd_RequestStopAll();
    SndEmit_StopAllB();
    for (i = 0; i < 63; i++) {
        if (sound_bank_load_bss_0022CBC0[i].x0) {
            sound_bank_load_bss_0022CBC0[i].xE = 1;
        }
    }
}

void Snd_Shutdown(void) {
    s32 var_16;

    if ((*sound_bank_load_bss_0022EC20) != 0) {
        (*sound_bank_load_bss_0022EC20) = 0;
        do {
        } while (Bgm_Stop() == 0);
    }
    SndEmit_KillAll();
    var_16 = 0;
    do {
        Se_StopGroup(var_16);
        var_16 += 1;
    } while (var_16 < 4);
}

s32 Snd_GetStreamFlag(u32 i) {
    if (i >= 4) {
        return 0;
    }
    return sound_sbss_00201ED4[i];
}

void Snd_SetMuteFlag(void) {
    (*D_0022EC17) = 1;
}

void SndCh_OffsetPositions(f32 *a) {
    s32 n = 0x3F;
    Snd *s = sound_bank_load_bss_0022CBC0;

    while (n--) {
        if (s->on && !s->x34 && !s->x20) {
            sceVu0AddVector(s->v, s->v, a);
        }
        s++;
    }
}

s32 Snd_UpdateStreams(void) {
    s32 ret;

    ret = 0;
    if (sound_sbss_002022B8 == 0) {
        if (sound_bank_load_bss_0022EC18[0] > 0) {
            s32 a = sound_bank_load_bss_00222B54[0];
            s32 c = D_0022F054[0];

            if (c != 0) {
                SndBank_UploadIndexed(a + c + 0x10, 1);
            } else {
                goto skip;
            }
            D_00201ED5 = 0;
        }
skip:
        sound_bank_load_bss_0022EC18[0] = 0;
        return 0;
    }
    if (sound_sbss_002022B8 / 10 != sound_bank_load_bss_0022EC18[0]) {
        Snd_RequestStopAll();
        if (sound_bank_load_bss_0022EC18[0] > 0) {
            SndBank_UploadIndexed(sound_bank_load_bss_00222B54[0] + D_0022F054[0] + 0x10, 1);
            D_00201ED5 = 0;
        }
        D_0022EC17[0] = 0;
        sound_bank_load_bss_0022EC18[0] = sound_sbss_002022B8 / 10;
        if (((u8 *)D_0022EC41)[0] & 1) {
            Snd_StopStream(1);
        }
        if (((u8 *)D_0022EC42)[0] & 1) {
            Snd_StopStream(2);
        }
        MapSe_Request(sound_sbss_002022B8, 0);
        if (player_sbss_002022BC != NULL) {
            Snd_LoadBank((void *)(*player_sbss_002022BC));
        }
        ret = 1;
    }
    if (sound_sbss_002022B8 != sound_bank_load_bss_0022EC1C[0]) {
        if (sound_bank_load_bss_0022EC1C[0] > 0) {
            if (ret != 0) {
                SndEmit_KillAll();
            } else {
                SndEmit_StopAllB();
            }
            SndEmit_SpawnFromMap(*player_sbss_002022BC);
        }
        sound_bank_load_bss_0022EC1C[0] = sound_sbss_002022B8;
        ret = (ret > 0) ? ret : 2;
    }
    return ret;
}

void Snd_SetFlagEC15(void) {
    (*D_0022EC15) = 1;
}

void Snd_SetAllPortVolume(s32 v) {
    s32 i;

    D_0022EC15[0] = 0;
    for (i = 0; i < 4; i++) {
        Se_SetPortParam(i, v);
    }
}

void Snd_SetSeVolume(s32 arg0) {
    (*D_0022EBDA) = arg0 & 0x7F;
}

void Snd_SetBgmVolume(s32 arg0) {
    u16 temp_16;

    (*D_0022EBD9) = arg0 & 0x7F;
    temp_16 = ((*D_0022EBD9) * 0x81) & 0xFFFF;
    Strm_SetVolume(temp_16);
    if ((*sound_bank_load_bss_0022EC20) != 0) {
        Bgm_SetVolume(temp_16, temp_16);
    }
}

void Snd_SetStreamId(s32 arg0) {
    (*sound_bank_load_bss_0022EC10) = arg0;
}

void Snd_SetStreamParamF064(s32 arg0, s32 unused1) {
    (*D_0022F064) = arg0;
}

void Snd_SetStreamParamF054(s32 arg0, s32 unused1) {
    (*D_0022F054) = arg0;
}

#define SCAN()                                                       \
    {                                                                \
        s32 j;                                                       \
        for (j = 0; j < 4; j++) {                                    \
            if (!(sound_bank_load_bss_0022EC40[j].f.b0 != 0) == 0) { \
                sound_bank_load_bss_0022EC48[0] = 1;                 \
                break;                                               \
            }                                                        \
        }                                                            \
    }
#define FAIL(F)                              \
    {                                        \
        sound_bank_load_bss_0022EC48[0] = 0; \
        F[0].f.b0 = 0;                       \
        F[0].f.b2 = 0;                       \
        SCAN();                              \
        return -1;                           \
    }
#define DONE(F)                          \
    D_0022EC4A[0] = 0;                   \
    sound_bank_load_bss_0022EC48[0] = 0; \
    F[0].f.b1 = 0;                       \
    F[0].f.b0 = 0;                       \
    F[0].f.b2 = 0;                       \
    SCAN();
#define CHAIN(b) (*(s32 *)*(s8 **)(*(s8 **)*(s8 **)*(s8 **)(b) + 0x10))

static inline s32 init(void) {
    if (Se_PollTransferB()) {
        return 0;
    }
    if (Se_WaitDma()) {
        return 0;
    }
    if (Se_PollTransfer()) {
        return 0;
    }
    sound_bank_load_bss_0022F084[0] = 0;
    return 1;
}

static inline s8 *pick(void) {
    ActorCtl *p = &player_sbss_002022E4->body->ctl;

    return (p->status->flags.b & 1) == 0 ? ((s8 *)p->unk_3C0) : ((s8 *)p->unk_3C4);
}

s32 Snd_UpdateBgm(void) {
    s32 i;
    s32 r;
    s8 *pk;
    s8 *q;
    s8 *d;
    s32 v;

    if (sound_bank_load_bss_0022EC48[0] == 0) {
        return 1;
    }
    if (sound_bank_load_bss_0022EC44[0] != 0) {
        if (init()) {
            sound_bank_load_bss_0022EC44[0] = 0;
            D_0022EC4A[0] = 0;
        } else {
            return 0;
        }
    }
    if (D_0022EC4A[0] == 0 && (D_0022EC43[0].b & 1)) {
        if (!D_0022EC43[0].f.b2) {
            SndCh_StopGroup(3);
            D_0022EC43[0].f.b2 = 1;
            return 0;
        }
        pk = pick();
        if (pk == NULL || **(s32 **)(pk + 0x84) == 0) {
            D_0022EC43[0].f.b0 = 0;
            return -1;
        }
        if (D_0022F074[0] == 0) {
            FAIL(D_0022EC43);
        }
        if (SndBank_RegisterSet(CHAIN(*(s8 **)(pk + 0x84)) + D_0022F074[0], 3) == -1) {
            FAIL(D_0022EC43);
        }
        D_0022EC4A[0] = 1;
        D_0022EC43[0].f.b1 = 1;
        return 0;
    }
    if (D_0022EC4A[0] != 0 && D_0022EC43[0].f.b1) {
        pk = pick();
        q = (s8 *)(CHAIN(*(s8 **)(pk + 0x84)) + D_0022F074[0] + 0x10);
        if (q == NULL) {
            FAIL(D_0022EC43);
        }
        d = q + *(s32 *)q;
        if (d == NULL) {
            FAIL(D_0022EC43);
        }
        r = SndBank_LoadStep((Word2B *)((s32)d), 3);
        if (r == 1) {
            DONE(D_0022EC43);
            D_00201ED7 = 1;
            v = Option_GetBgmVolume() * 2;
            if (v > 0x7F) {
                v = 0x7F;
            }
            Se_SetPortParam(D_0022EBCB[0], v);
        } else {
            return -(r == -1);
        }
    }
    if (D_0022EC4A[0] == 0 && (D_0022EC41[0].b & 1)) {
        if (!MapSe_GetState()) {
            return -1;
        }
        if (!D_0022EC41[0].f.b2) {
            SndCh_StopGroup(1);
            D_0022EC41[0].f.b2 = 1;
            return 0;
        }
        if (SndBank_RegisterSet(sound_bank_load_bss_00222B54[0] + D_0022F054[0], 1) == -1) {
            FAIL(D_0022EC41);
        }
        D_0022EC4A[0] = 1;
        D_0022EC41[0].f.b1 = 1;
        return 0;
    }
    if (D_0022EC4A[0] != 0 && D_0022EC41[0].f.b1) {
        if (!MapSe_GetState()) {
            return -1;
        }
        q = (s8 *)(sound_bank_load_bss_00222B54[0] + D_0022F054[0] + 0x10);
        if (q == NULL) {
            FAIL(D_0022EC41);
        }
        d = q + *(s32 *)q;
        if (d == NULL) {
            FAIL(D_0022EC41);
        }
        r = SndBank_LoadStep((Word2B *)((s32)d), 1);
        if (r == 1) {
            DONE(D_0022EC41);
            D_00201ED5 = 1;
            v = Option_GetBgmVolume() * 2;
            if (v > 0x7F) {
                v = 0x7F;
            }
            Se_SetPortParam(D_0022EBC9[0], v);
        } else {
            return -(r == -1);
        }
    }
    if (D_0022EC4A[0] == 0 && (D_0022EC42[0].b & 1)) {
        if (!MapSe_GetState()) {
            return -1;
        }
        if (sound_bank_load_bss_0022EC20[0] != 0) {
            return 0;
        }
        if (!Bgm_Stop()) {
            return 0;
        }
        if (Bgm_DrvGetStatus()) {
            return 0;
        }
        sound_bank_load_bss_0022EC20[0] = 0;
        if (SndBank_RegisterSet(sound_bank_load_bss_00222B54[0] + D_0022F064[0], 2) == -1) {
            FAIL(D_0022EC42);
        }
        D_0022EC4A[0] = 1;
        D_0022EC42[0].f.b1 = 1;
        return 0;
    }
    if (D_0022EC4A[0] != 0 && D_0022EC42[0].f.b1) {
        if (!MapSe_GetState()) {
            return -1;
        }
        q = (s8 *)(sound_bank_load_bss_00222B54[0] + D_0022F064[0] + 0x10);
        if (q == NULL) {
            FAIL(D_0022EC42);
        }
        d = q + *(s32 *)q;
        if (d == NULL) {
            FAIL(D_0022EC42);
        }
        r = SndBank_TransferStep((s32)d, 2);
        if (r == 1) {
            DONE(D_0022EC42);
            D_00201ED6 = 1;
            Snd_SetMasterVolume(D_0022EBD9[0]);
        } else if (r == -1) {
            FAIL(D_0022EC42);
        } else {
            return 0;
        }
    }
    return 1;
}

typedef struct {
    s32 a;
    s32 b;
    s32 c8;
    s32 c;
} H;

typedef struct Ch {
    s32 x0;
    s32 x4;
    u32 type : 8;
    u32 off : 24;
    u16 xC;
    u16 xE;
    Word4 h;
} Ch;

typedef struct {
    u8 pad0[0x10];
    u8 **x10;
} Src;

extern s32 sound_bank_load_bss_0022F060[];
extern s32 sound_bank_load_bss_0022F070[];
extern s32 sound_bank_load_bss_0022F050[];
extern s8 D_0022EC21[];
extern s8 D_0022EC22[];

void Pool_Free(void *, void *);
void Arc_LoadFile(s32, s8 *, s8 ***, u32 *);

void Snd_Update(void) {
    s32 i;
    SndCh *s;
    s32 *o;
    u16 v;
    s32 w;
    s32 j;

    Se_ReadStatus();
    Se_UpdateStatus();
    if (sound_bank_load_bss_0022EC20[0]) {
        if (D_0022EC22[0] == 1) {
            if (!Bgm_Poll()) {
                sound_bank_load_bss_0022EC20[0] = 0;
            } else {
                D_0022EC21[0] -= 4;
                if (D_0022EC21[0] < 0) {
                    D_0022EC21[0] = 0;
                }
                v = (D_0022EC21[0] * 0x81) & 0xFFFF;
                Bgm_SetVolume(v, v);
                if (D_0022EC21[0] <= 0) {
                    Bgm_Update();
                }
            }
        } else if (!Bgm_Poll()) {
            sound_bank_load_bss_0022EC20[0] = 0;
        }
    }
    Bgm_UpdateWrap();
    s = sound_bank_load_bss_0022CBC0;
    i = 0;
    o = D_0022EC50;
    for (; i < 0x3F; i++) {
        if (s->x0 == 1 && s->xF == 0 && Se_IsVoiceActive(s->x1) != 1) {
            s->x0 = 0;
        }
        if (s->x0) {
            if (s->xF && s->x3 && Se_IsVoiceActive(s->x1) == 0) {
                Se_SetVoiceParams(
                        s->x1, sound_bank_load_bss_0022EBC0[s->x2 + 8], s->x4, s->x6, s->xF);
                s->x3 = 0;
            }
            switch (s->xE) {
            case 0:
                break;
            case 1:
                s->x8 -= 4;
                if (s->x8 < 4) {
                    Se_StopVoice(s->x1);
                    s->x8 = 0;
                    s->x0 = 0;
                }
                break;
            case 2:
                s->x8 -= 4;
                if (s->x8 < 4) {
                    Se_StopVoice(s->x1);
                    s->x8 = 0;
                }
                break;
            case 3:
                SndCh_Update3D(s);
                s->x6E += 4;
                if (!(s->x6E < 0x7B)) {
                    s->x6E = 0x7F;
                    s->xE = s->x6D;
                }
                s->x8 = s->x8 * s->x6E / 127;
                break;
            case 4:
                SndCh_Update3D(s);
                break;
            }
            o[0] = s->x8 * D_0022EBDA[0] / 127;
            if (!sound_bank_load_bss_0022EC14[0]) {
                o[1] = -0x100;
            } else {
                o[1] = s->xC;
            }
            o[3] = s->x3C;
        }
        s++;
        o += 4;
    }
    Se_SendVoiceParams(0x3F, D_0022EC50);
    Snd_UpdateStreams();
    if (D_0022EC15[0] && !Se_GetFlag()) {
        D_0022EC15[0] = 0;
        w = D_0022EBDA[0];
        for (j = 0; j < 4; j++) {
            Se_SetPortParam(j, w);
        }
        D_0022EBDA[0] = 0x7F;
    }
    if (D_0022EC16[0] && !Se_GetFlag() && !sound_bank_load_bss_0022EC20[0] &&
            Se_SetPortVolume(sound_bank_load_bss_0022EC3C[0])) {
        D_0022EC16[0] = 0;
    }
    if (!D_0022EC15[0]) {
        SndEmit_Update();
    }
    Se_FlushQueue();
}

void Snd_SetOutputMode(s32 arg0) {
    (*sound_bank_load_bss_0022EC14) = (s8)(arg0 % 3);
}

void Snd_StopStream3(void) {
    Snd_StopStream(3);
}

#define DATA(h) ((u8 *)((s32)(h) + 0x10) + (((h)->c + 15) & ~15))

s32 Snd_BindMapSe(void) {
    ActorCtl *s = &player_sbss_002022E4->body->ctl;
    Obj3D *o;
    Src ****p;
    u8 *base;
    Ch *c;
    s32 cnt;
    s32 i;
    s32 j;
    Ch *d;
    H *h;

    o = s->status->flags.f.b0 == 0 ? s->unk_3C0 : s->unk_3C4;
    if (o == NULL || (p = (Src ****)o->mdl) == NULL || *p == NULL || **p == NULL || ***p == NULL ||
            (***p)->x10 == NULL || (base = *(***p)->x10) == NULL) {
        return -1;
    }
    switch (*(s32 *)base) {
    case 0x4D415453:
        c = (Ch *)(base + ((Ch *)base)->off);
        cnt = ((Ch *)base)->xE;
        for (i = 0; i < cnt; i++) {
            if (c->x0 == ("STSE"[0] | ("STSE"[1] << 8) | ("STSE"[2] << 16) | ("STSE"[3] << 24))) {
                d = (Ch *)((u8 *)c + c->off);
                for (j = 0; j < c->xE; j++) {
                    switch (d->x0) {
                    case 0x61444E53:
                        h = (H *)d;
                        if (*(s32 *)(DATA(h) + 4) != 0) {
                            D_0022F074[0] = (u8 *)d - base;
                        } else {
                            D_0022F074[0] = 0;
                        }
                        break;
                    }
                    d = (Ch *)((u8 *)d + d->x4);
                }
                break;
            }
            c = (Ch *)((u8 *)c + c->x4);
        }
        break;
    }
    D_00201ED7 = 0;
    Se_StopGroup(3);
    if (D_0022EC43[0].f.b1) {
        sound_bank_load_bss_0022F070[0] = 0;
        sound_bank_load_bss_0022EC44[0] = 1;
        D_0022EC43[0].f.b1 = 0;
    }
    sound_bank_load_bss_0022EC48[0] = 1;
    D_0022EC43[0].f.b0 = 1;
    D_0022EC43[0].f.b2 = 0;
    return 0;
}

void Snd_StartStream1(s32 a0) {
    D_00201ED5 = 0;
    Se_StopGroup(1);
    if (D_0022EC41[0].f.b1) {
        sound_bank_load_bss_0022F050[0] = 0;
        sound_bank_load_bss_0022EC44[0] = 1;
        D_0022EC41[0].f.b1 = 0;
    }
    sound_bank_load_bss_0022EC48[0] = 1;
    D_0022EC41[0].f.b0 = 1;
    D_0022EC41[0].f.b2 = 0;
    sound_bank_load_bss_0022EC18[0] = a0 / 10;
}

void Snd_StartStream2(void) {
    if (D_0022EC17[0] == 0 && sound_sbss_002022B8 == sound_bank_load_bss_0022EC10[0]) {
        D_00201ED6 = 0;
        Se_StopGroup(2);
        if (D_0022EC42[0].f.b1) {
            sound_bank_load_bss_0022F060[0] = 0;
            sound_bank_load_bss_0022EC44[0] = 1;
            D_0022EC42[0].f.b1 = 0;
        }
        sound_bank_load_bss_0022EC48[0] = 1;
        D_0022EC17[0] = 1;
        D_0022EC42[0].f.b0 = 1;
        D_0022EC42[0].f.b2 = 0;
    }
}

s32 Snd_LoadSystemBank(s32 a) {
    s32 sz;
    u8 *p;

    sound_sbss_00201ED4[0] = 1;
    SndCh_StopGroup(0);
    Arc_LoadFile(0xE728760E, (s8 *)(a), (s8 ***)(&sound_start_sbss_00201EBC), (u32 *)(&sz));
    p = *sound_start_sbss_00201EBC;
    switch (*(s32 *)p) {
    case 0x4D415453:
        if (SndBank_LoadStam(p) == -1) {
            Pool_Free((void *)(a), (void *)(sound_start_sbss_00201EBC));
            return -1;
        }
    }
    Pool_Free((void *)(a), (void *)(sound_start_sbss_00201EBC));
    return 0;
}

typedef struct {
    u8 pad[0xC];
    u16 xC;
    u8 pad2[2];
    s32 x10;
} H_SndBank_LoadStam;

typedef struct {
    s8 on;
    s8 idx;
    s8 x2;
    s8 x3;
    u8 p4[0x7C];
} Snd_SndBank_RegisterSet;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 7;
} F;

typedef struct {
    s32 pad[3];
    F f;
    u8 p[3];
} S_SndBank_UploadIndexed;

typedef struct {
    s32 a;
    s32 b;
    s32 c8;
    s32 c;
} H_SndBank_ParseHeader;

typedef struct {
    s32 st;
    s32 p4;
    s32 p8;
    Flags8 fC;
    u8 pD[3];
} S_SndBank_ParseHeader;

extern s32 sound_bank_load_bss_00222BC0[0x2800];
extern SndCh sound_bank_load_bss_0022EB40[];
extern s8 sound_bank_load_bss_0022EBD0[];
extern u8 sound_bank_load_bss_0022EBD8[];
extern u32 sound_bank_load_bss_0022EBDC[];
extern s32 sound_bank_load_bss_0022EBE0[0x8];
extern Vec sound_bank_load_bss_0022EC00[0x1];
extern s32 sound_bank_load_bss_0022F040[0x4];
extern s32 sound_bank_load_bss_0022F044[];
extern s32 sound_bank_load_bss_0022F048[];
extern Flags8 sound_bank_load_bss_0022F04C[];
extern u32 sound_bank_load_bss_0022F088[];
extern u32 sound_bank_load_bss_0022F08C[];
extern s8 D_00222BC1[];
extern s8 sound_bank_load_bss_00222BC4[];
extern s8 D_00222BC5[];

s32 SndBank_ParseHeader(Word4 *a0, s32 idx);
s32 Bgm_Play(void *, void *, void *, s32, s8, s8, Rec10b *);
void Dma_SprCopy(void *, s32, s32);

s32 Snd_Init(void) {
    s32 s1;
    s32 s0;
    s32 i;
    SndCh *p;

    if (SndDrv_IsInitialized()) {
        SndDrv_Shutdown();
    }
    if (!SndDrv_Bind()) {
        return 0;
    }
    Se_Init();
    sceSdRemoteInit();
    sceSdRemote(1, 0x8010, 0x801, 0xFCF);
    s1 = sceSdRemote(1, 0x8040, 0x1B01);
    s0 = sceSdRemote(1, 0x8040, 0x1901);
    sceSdRemote(1, 0x8030, 0x1B01, s1 & ~3);
    sceSdRemote(1, 0x8030, 0x1901, s0 & ~3);
    Se_AllocIopHeap();
    Se_Start();
    SndDrv_SetParam(10, 0x800);
    Se_Stop();
    Se_SetMasterVolume(0x3FFF);
    Se_SetMode(0xD010);
    Se_SendCommand(1, 0);
    Se_SendCommand(1, 1);
    SndDrv_FlushEffects();
    Bgm_Init();
    SndDrv_AllocBuffer();
    SndDrv_SetPortParam(0, SndDrv_AllocIopBuffer(0x40000), 0x40000);
    SndDrv_SetPortParam(1, SndDrv_AllocIopBuffer(0x40000), 0x40000);
    SndDrv_SetReverb(0, 1, 0);
    SndDrv_SetReverb(1, 1, 1);
    sound_emitter_sbss_00201ED0 = sound_bank_load_bss_0022EB40;
    sound_bank_load_bss_0022EBD0[0] = -1;
    sound_bank_load_bss_0022EBC8[0] = -1;
    sound_bank_load_bss_0022EBC0[0] = -1;
    sound_bank_load_bss_0022EBD0[1] = -1;
    sound_bank_load_bss_0022EBC8[1] = -1;
    sound_bank_load_bss_0022EBC0[1] = -1;
    sound_bank_load_bss_0022EBD0[2] = -1;
    sound_bank_load_bss_0022EBC8[2] = -1;
    sound_bank_load_bss_0022EBC0[2] = -1;
    sound_bank_load_bss_0022EBD0[3] = -1;
    sound_bank_load_bss_0022EBC8[3] = -1;
    sound_bank_load_bss_0022EBC0[3] = -1;
    sound_bank_load_bss_0022EBDC[0] = sound_bank_load_bss_0022EBD8[0] = 0;
    D_0022EBDA[0] = 0x7F;
    D_0022EBD9[0] = 0x7F;
    sound_bank_load_bss_0022EC14[0] = 1;
    sound_bank_load_bss_0022EBE0[0] = 0xD010;
    sound_bank_load_bss_0022EBE0[1] = 0x12C010;
    sound_bank_load_bss_0022EBE0[2] = 0x5010;
    sound_bank_load_bss_0022EBE0[3] = 0x102010;
    sceVu0CopyVector(sound_bank_load_bss_0022EC00, &zero_vec_003139A0);
    sound_bank_load_bss_0022EC10[0] = 0;
    sound_bank_load_bss_0022EC18[0] = -1;
    D_0022EC21[0] = 0;
    sound_bank_load_bss_0022EC20[0] = 0;
    D_0022EC22[0] = 0;
    D_0022EC17[0] = 0;
    sound_bank_load_bss_0022EC1C[0] = 0;
    sound_bank_load_bss_0022EC3C[0] = 0;
    D_0022EC15[0] = 0;
    D_0022EC16[0] = 0;
    bzero(sound_bank_load_bss_0022CBC0, 0x2000);
    p = sound_bank_load_bss_0022CBC0;
    for (i = 0; i < 64; i++) {
        p->x30 = -1;
        p->x6 = -1;
        p->x4 = -1;
        p->x2 = -1;
        p->x1 = -1;
        p->xE = 0;
        p->xF = 0;
        p->x8 = 0x7F;
        p->xA = 0x7F;
        p->xC = -0x100;
        p->x28 = 5000.0f;
        p->x24 = 800.0f;
        p->x6E = 0;
        p++;
    }
    for (i = 0x27FF; i >= 0; i--) {
        sound_bank_load_bss_00222BC0[i] = -1;
    }
    sound_bank_load_bss_0022F084[0] = 0;
    sound_bank_load_bss_0022F08C[0] = 0;
    sound_bank_load_bss_0022F088[0] = 0;
    sound_bank_load_bss_0022F080[0] = 0;
    bzero(sound_bank_load_bss_0022F090, 0x40000);
    sound_bank_load_bss_0022F040[0] = 0;
    sound_bank_load_bss_0022F044[0] = 0;
    sound_bank_load_bss_0022F048[0] = 0;
    sound_bank_load_bss_0022F04C[0].f.b0 = 0;
    sound_bank_load_sbss_00201EC0 = 5000.0f;
    D_00201EC4 = 800.0f;
    bzero(sound_bank_load_bss_0022EC40, 0xC);
    SndEmit_Init();
    SndDrv_CallRpcSyncWaitB();
    return 0;
}

typedef struct {
    s32 id;
    s32 size;
    u32 flags : 8;
    u32 childOffset : 24;
    u16 headerSize;
    u16 childCount;
} SoundBankChunk;

typedef struct {
    s32 reserved;
    s32 size;
    u8 pad[4];
    s32 headerSize;
} SoundBankData;

typedef struct {
    s32 active;
    s32 bank;
    s16 param2;
    s16 param4;
    s32 param6;
    s32 param7;
} SoundBankParams;

typedef struct {
    u8 pad[0x10];
    SoundBankChunk **chunks;
} SoundBankSource;

typedef struct {
    s32 unused;
    SoundBankSource **source;
} SoundBankRequest;

extern SoundBankParams D_0022EC28 __attribute__((aligned(4)));

#define BANK_TAG(s) ((s)[0] | ((s)[1] << 8) | ((s)[2] << 16) | ((s)[3] << 24))

void Snd_LoadBank(void *request_in) {
    SoundBankRequest *request = (SoundBankRequest *)request_in;
    SoundBankData *data;
    SoundBankChunk *root;
    u32 i;
    u32 j;
    SoundBankChunk *section;
    SoundBankParams params;

    if (request == NULL) {
        return;
    }
    root = *(*request->source)->chunks;
    if (root->id != BANK_TAG("STAM")) {
        return;
    }
    section = (SoundBankChunk *)((u8 *)root + root->childOffset);
    for (i = 0; i < root->childCount; i++) {
        if (section->id == BANK_TAG("STMI")) {
            SoundBankChunk *chunk;
            s32 result;

            chunk = (SoundBankChunk *)((u8 *)section + section->childOffset);
            for (j = 0; j < section->childCount; j++) {
                data = (SoundBankData *)(chunk + 1);
                if (chunk->id == BANK_TAG("SEEa")) {
                    if (data->size != 0) {
                        u8 *payload;

                        payload = (u8 *)((u32)data + 0x10) + ((data->headerSize + 15) & ~15);
                        params.active = 1;
                        params.bank = *(u16 *)payload;
                        params.param2 = *(s16 *)(payload + 2);
                        params.param4 = *(s16 *)(payload + 4);
                        params.param6 = (s8)payload[6];
                        params.param7 = (s8)payload[7];
                        Se_RegisterBank(sound_bank_load_bss_0022EC3C[0]);
                        result = Se_RegisterSfx(params.bank, params.param2, params.param4,
                                params.param6, params.param7, params.active);
                        if (result < 0) {
                            return;
                        }
                        sound_bank_load_bss_0022EC3C[0] = result;
                        D_0022EC16[0] = 1;
                        D_0022EC28 = params;
                    }
                    return;
                }
                chunk = (SoundBankChunk *)((u8 *)chunk + chunk->size);
            }
        }
        section = (SoundBankChunk *)((u8 *)section + section->size);
    }
}

#undef BANK_TAG

s32 SndBank_RegisterSet(s32 arg0_in, s32 arg1) {
    s8 *arg0 = (s8 *)arg0_in;
    s8 *temp_v1;

    temp_v1 = arg0 + 0x10;
    if ((s32)M2C_FIELD(arg0, u16 *, 0xC) < 4) {
        return -1;
    }
    if (M2C_FIELD(temp_v1, s32 *, 4) == 0) {
        return -1;
    }
    SndBank_ParseHeader(temp_v1, arg1);
    sound_bank_load_bss_0022F040[arg1 * 4] = 0;
    return 0;
}

s32 SndBank_LoadStam(u8 *a_in) {
    H_SndBank_LoadStam *a = (H_SndBank_LoadStam *)a_in;
    u8 *p = (u8 *)&a->x10;

    if (a->xC != 4) {
        return -1;
    }
    SndBank_ParseHeader(p, 0);
    p += *(s32 *)p;
    sound_bank_load_bss_0022F040[0] = 0;
    while (SndBank_LoadStep(p, 0) == 0) {
    }
    return 0;
}

void SndCh_StopGroup(s32 arg0) {
    s32 n;
    Snd_SndBank_RegisterSet *s;
    s8 *p;

    n = 0x3F;
    s = sound_bank_load_bss_0022CBC0;
    while (n--) {
        if (s->on != 0 && s->x2 == arg0) {
            s->on = 0;
        }
        s++;
    }
    Se_StopGroup(arg0);
    p = &sound_bank_load_bss_0022EBC8[arg0];
    if (*p != -1) {
        Se_FreeBank(*p);
    }
    *p = -1;
    p = &sound_bank_load_bss_0022EBC0[arg0];
    if (*p != -1) {
        Se_UnloadBank(*p);
    }
    *p = -1;
}

s32 SndBank_UploadIndexed(s32 arg0_in, s32 arg1) {
    H_SndBank_UploadIndexed *arg0 = (H_SndBank_UploadIndexed *)arg0_in;
    s32 i;
    s32 n;
    s32 v;
    F *f;
    s32 *d;

    d = (s32 *)((s32)arg0->data + ((arg0->xC + 0xF) & ~0xF));
    f = &((S_SndBank_UploadIndexed *)sound_bank_load_bss_0022F040)[arg1].f;
    if (!f->b0) {
        return 0;
    }
    if (arg0->x4 == 0) {
        return -1;
    }
    n = *d++;
    i = 0;
    if (0 < n) {
        do {
            v = *d;
            if (!(v < 0x2800)) {
                return -1;
            }
            sound_bank_load_bss_00222BC0[v] = -1;
            i++;
            d += 2;
        } while (i < n);
    }
    f->b0 = 0;
    return 0;
}

s32 SndBank_ParseHeader(Word4 *a0, s32 idx) {
    s32 i;
    s32 *p;
    s32 *end;
    s32 n;
    s32 k;

    p = (s32 *)((u8 *)((s32)a0 + 0x10) + ((a0->c + 15) & ~15));
    end = (s32 *)((u8 *)p + a0->b);
    if (a0->b == 0) {
        return -1;
    }
    n = *p++;
    for (i = 0; i < n; i++) {
        if (!(p < end)) {
            return -1;
        }
        k = p[0];
        if (!(p + 1 < end)) {
            return -1;
        }
        if (k >= 0x2800) {
            return -1;
        }
        sound_bank_load_bss_00222BC0[k] = p[1];
        p += 2;
    }
    FlushCache(0);
    ((S_SndBank_ParseHeader *)sound_bank_load_bss_0022F040)[idx].fC.f.b0 = 1;
    return 0;
}

#define DATA(h) ((u8 *)((s32)(h) + 0x10) + (((h)->c + 15) & ~15))

s32 SndBank_TransferStep(s32 a0_in, s32 idx_in) {
    H_SndBank_ParseHeader *a0 = (H_SndBank_ParseHeader *)a0_in;
    u32 idx = (u32)idx_in;
    H_SndBank_ParseHeader *s3;
    H_SndBank_ParseHeader *s2;
    s32 ret;
    Word4C *s0;
    s32 x0, x1, x2;
    Rec10b b;
    u16 v;

    s0 = &((Word4C *)sound_bank_load_bss_0022F040)[idx];
    s3 = (H_SndBank_ParseHeader *)((u8 *)a0 + a0->a);
    s2 = (H_SndBank_ParseHeader *)((u8 *)s3 + s3->a);
    x0 = a0->b;
    x1 = s3->b;
    x2 = s2->b;
    if (x0 == 0 || x1 == 0 || x2 == 0) {
        return -1;
    }
    ret = -1;
    switch (s0->st) {
    case 0:
        if (Bgm_Play(DATA(s2), DATA(a0), DATA(s3), x1, sound_bank_load_bss_00222BC0[0],
                    D_00222BC1[0], &b) == 0) {
            s0->st = 0;
            break;
        }
        Dma_SprCopy(sound_bank_load_bss_0022F090, b.x0, ((b.x8 + 15) & ~15) >> 4);
        if (Bgm_SetTrackParam(0, sound_bank_load_bss_0022F090, b.x8, b.x4, b.xC, b.xE) == 0) {
            s0->st = 0;
            break;
        }
        s0->st = 1;
        ret = 0;
        break;
    case 1:
        v = D_0022EBD9[0] * 129;
        if (Bgm_ApplyVolume(v, v) == 0) {
            s0->st = 0;
            break;
        }
        s0->st = 2;
        ret = 0;
        break;
    case 2:
        if (Bgm_GetState() == 7) {
            s0->st = 3;
        } else {
            ret = 0;
            break;
        }
    case 3:
        if (Bgm_Play(DATA(s2), DATA(a0), DATA(s3), x1, sound_bank_load_bss_00222BC4[0],
                    D_00222BC5[0], &b) == 0) {
            s0->st = 0;
            break;
        }
        Dma_SprCopy(sound_bank_load_bss_0022F090, b.x0, ((b.x8 + 15) & ~15) >> 4);
        if (Bgm_SetTrackParam(1, sound_bank_load_bss_0022F090, b.x8, b.x4, b.xC, b.xE) == 0) {
            s0->st = 0;
            break;
        }
        s0->st = 4;
        ret = 0;
        break;
    case 4:
        v = D_0022EBD9[0] * 129;
        Bgm_ApplyVolume(v, v);
        s0->st = 5;
        ret = 0;
        break;
    case 5:
        if (Bgm_GetState() == 7) {
            s0->st = 6;
        } else {
            ret = 0;
            break;
        }
    case 6:
        s0->st = 0;
        ret = 1;
        break;
    default:
        s0->st = 0;
        break;
    }
    return ret;
}
