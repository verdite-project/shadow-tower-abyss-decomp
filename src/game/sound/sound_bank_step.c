#include "m2c.h"
#include "game/data.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"

typedef struct {
    s32 a;
    u32 size;
    s32 b;
    s32 c;
    s8 data[];
} H_SndBank_IopTransferA;

extern Word4C sound_bank_load_bss_0022F040[];
extern u32 sound_bank_load_bss_0022F088[];
extern u32 sound_bank_load_bss_0022F08C[];

s32 SndBank_IopTransferA(H_SndBank_IopTransferA *arg0, u32 arg1);
s32 SndBank_IopTransferC(void *, u32);
s32 SndBank_IopTransferB(s8 *, u32);
s32 Se_SetChannel(s32, s32, s32);
s32 Se_BindBank(s32, s32);
s32 Se_UploadBank(s8, u8 *, u32);
s32 Se_FindFreeBank(void);

s32 SndBank_LoadStep(Word2B *a0, u32 idx) {
    Word2B *s3;
    Word2B *s2;
    s32 ret;
    s32 r;
    Word4C *s0;
    s32 x0, x1, x2;

    s0 = &sound_bank_load_bss_0022F040[idx];
    s3 = (Word2B *)((u8 *)a0 + a0->a);
    s2 = (Word2B *)((u8 *)s3 + s3->a);
    x0 = a0->b;
    x1 = s3->b;
    x2 = s2->b;
    if (x0 == 0 || x1 == 0 || x2 == 0) {
        return -1;
    }
    ret = -1;
    switch (s0->st) {
    case 0:
        r = SndBank_IopTransferC((void *)(a0), idx);
        if (r == 1) {
            s0->st = 1;
        } else if (r == 0) {
            ret = 0;
            break;
        } else {
            break;
        }
    case 1:
        r = SndBank_IopTransferB(s3, idx);
        if (r == 1) {
            s0->st = 2;
        } else if (r == 0) {
            ret = 0;
            break;
        } else {
            break;
        }
    case 2:
        if (Se_SetChannel(idx, sound_bank_load_bss_0022EBC0[idx], 0) == -1) {
            break;
        }
        s0->st = 3;
    case 3:
        r = SndBank_IopTransferA(s2, idx);
        if (r == 1) {
            s0->st = 4;
        } else if (r == 0) {
            ret = 0;
            break;
        } else {
            break;
        }
    case 4:
        if (Se_BindBank(sound_bank_load_bss_0022EBC8[idx], sound_bank_load_bss_0022EBC0[idx]) ==
                -1) {
            break;
        }
        s0->st = 5;
    case 5:
        s0->st = 0;
        ret = 1;
        break;
    default:
        s0->st = 0;
        break;
    }
    return ret;
}

s32 SndBank_IopTransferA(H_SndBank_IopTransferA *arg0, u32 arg1) {
    s32 ret;
    s32 r;
    s8 *p;
    s8 *q;

    ret = -1;
    switch (sound_bank_load_bss_0022F084[0]) {
    case 0:
        if (arg1 >= 4) {
            break;
        }
        p = &sound_bank_load_bss_0022EBC8[arg1];
        *p = Se_FindFreeBank();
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
    case 1:
        q = (s8 *)((s32)arg0->data + ((arg0->c + 0xF) & ~0xF));
        sound_bank_load_bss_0022F088[0] = sound_bank_load_bss_0022F08C[0];
        memcpy(sound_bank_load_bss_0022F090, q, sound_bank_load_bss_0022F088[0]);
        FlushCache(0);
        sound_bank_load_bss_0022F084[0] = 2;
    case 2:
        r = Se_UploadBank(sound_bank_load_bss_0022EBC8[arg1], sound_bank_load_bss_0022F090,
                sound_bank_load_bss_0022F088[0]);
        if (r == 1) {
            sound_bank_load_bss_0022F084[0] = 3;
        } else if (r == 0) {
            ret = 0;
            break;
        } else {
            sound_bank_load_bss_0022F084[0] = 0;
            break;
        }
    case 3:
        sound_bank_load_bss_0022F084[0] = 0;
        ret = 1;
        break;
    default:
        sound_bank_load_bss_0022F084[0] = 0;
        break;
    }
    FlushCache(0);
    return ret;
}
