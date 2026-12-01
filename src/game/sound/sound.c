#include "common.h"
#include "m2c.h"
#include "actor.h"
#include "game/data.h"
#include "game/sound.h"
#include "game/ui.h"
#include "game/sound_types.h"
#include "sdk/libvu0.h"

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

    return (p->status->x94 & 1) == 0 ? ((s8 *)p->x3C0) : ((s8 *)p->x3C4);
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

/* .bss */
u8 sound_bank_load_bss_00222B50[0x10];
