#include "game/sound.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"

void Dma_SprCopy(s32 *, s8 *, u32);
s32 Se_TransferBank(s8, s32 *, u32);

typedef struct {
    s8 ch[0x20];
    s32 addr[4];
} Tb;

extern Tb sound_bank_load_bss_0022EBC0;

typedef struct {
    u32 off;
    s32 state;
    u32 n;
    u32 left;
    s32 buf[1];
} Ld;

extern Ld sound_bank_load_bss_0022F080;

s32 SndBank_IopTransferB(s8 *arg0, u32 arg1) {
    s32 r;
    s32 ret;
    u32 n;
    s8 *p;

    ret = -1;
    switch (sound_bank_load_bss_0022F080.state) {
    case 0:
        if (arg1 >= 4 || sound_bank_load_bss_0022EBC0.ch[arg1] == -1) {
            break;
        }
        sound_bank_load_bss_0022F080.left = *(u32 *)(arg0 + 4);
        sound_bank_load_bss_0022F080.state = 1;
        sound_bank_load_bss_0022F080.off = 0;
        sound_bank_load_bss_0022F080.n = 0;
    case 1:
        p = (s8 *)((s32)arg0 + 0x10) + ((*(s32 *)(arg0 + 0xC) + 0xF) & ~0xF) +
            sound_bank_load_bss_0022F080.off;
        sound_bank_load_bss_0022F080.n = (sound_bank_load_bss_0022F080.left > 0x40000)
                                                 ? 0x40000
                                                 : sound_bank_load_bss_0022F080.left;
        Se_SetBankSlot(sound_bank_load_bss_0022EBC0.ch[arg1],
                sound_bank_load_bss_0022EBC0.addr[arg1] + sound_bank_load_bss_0022F080.off);
        if (sound_bank_load_bss_0022F080.n > 0x1000) {
            FlushCache(0);
            Dma_SprCopy(sound_bank_load_bss_0022F080.buf, p,
                    ((sound_bank_load_bss_0022F080.n + 0xF) & ~0xF) >> 4);
        } else {
            memcpy(sound_bank_load_bss_0022F080.buf, p, sound_bank_load_bss_0022F080.n);
        }
        FlushCache(0);
        ret = 0;
        sound_bank_load_bss_0022F080.state = 2;
        break;
    case 2:
        r = Se_TransferBank(sound_bank_load_bss_0022EBC0.ch[arg1], sound_bank_load_bss_0022F080.buf,
                sound_bank_load_bss_0022F080.n);
        if (r == 1) {
            sound_bank_load_bss_0022F080.state = 3;
            goto three;
        }
        if (r == 0) {
            ret = 0;
            break;
        }
        sound_bank_load_bss_0022F080.state = 0;
        break;
    case 3:
three:
        sound_bank_load_bss_0022F080.left =
                sound_bank_load_bss_0022F080.left - (n = sound_bank_load_bss_0022F080.n);
        sound_bank_load_bss_0022F080.off += n;
        if (sound_bank_load_bss_0022F080.left != 0) {
            ret = 0;
            sound_bank_load_bss_0022F080.state = 1;
        } else {
            sound_bank_load_bss_0022F080.state = 0;
            ret = 1;
            Se_SetBankSlot(
                    sound_bank_load_bss_0022EBC0.ch[arg1], sound_bank_load_bss_0022EBC0.addr[arg1]);
        }
        break;
    default:
        sound_bank_load_bss_0022F080.state = 0;
        break;
    }
    FlushCache(0);
    return ret;
}
