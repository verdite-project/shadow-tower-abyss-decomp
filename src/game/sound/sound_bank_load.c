#include "m2c.h"
#include "game/data.h"
#include "game/sound.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"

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
extern SndCh sound_bank_load_bss_0022CBC0[];
extern SndCh sound_bank_load_bss_0022EB40[];
extern s8 sound_bank_load_bss_0022EBD0[];
extern u8 sound_bank_load_bss_0022EBD8[];
extern u8 D_0022EBDA[];
extern u32 sound_bank_load_bss_0022EBDC[];
extern s32 sound_bank_load_bss_0022EBE0[0x8];
extern Vec sound_bank_load_bss_0022EC00[0x1];
extern u8 D_0022EC15[];
extern u8 D_0022EC17[];
extern u8 D_0022EC21[];
extern s8 D_0022EC22[];
extern Flags8 sound_bank_load_bss_0022EC40[];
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
void sceSdRemoteInit(void);
s32 sceSdRemote(s32, s32, s32, ...);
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

/* .bss */
u8 sound_bank_load_bss_0022F090[0x40000];
s32 sound_bank_load_bss_0022F080[0x4];
u8 sound_bank_load_bss_0022F070[0x10];
u8 sound_bank_load_bss_0022F060[0x10];
u8 sound_bank_load_bss_0022F050[0x10];
s32 sound_bank_load_bss_0022F040[0x4];
