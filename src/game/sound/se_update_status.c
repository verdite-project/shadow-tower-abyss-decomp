#include "game/data.h"
#include "game/sound.h"

extern s32 se_bss_004BAA28[];
extern s32 D_004BA044[];

/* .bss, from the top down (CodeWarrior writes it in reverse) */
/* .bss */
u8 se_flush_bss_004BA0E0[0x200];
u8 D_004BA040[0xa0];

void Se_FlushQueue(void) {
    s32 n = se_flush_sbss_00202328 - se_flush_bss_004BA0E0;

    if (n > 1) {
        SndDrv_CallWithData(4, 1, n, se_flush_sdata_00201E3C, 0x1100, se_flush_bss_004BA0E0);
        Se_ParseVoiceMap((s32)SndDrv_GetRecvBuffer());
    }
    se_flush_bss_004BA0E0[0] = 0;
    se_flush_sbss_00202328 = se_flush_bss_004BA0E0 + 1;
    se_flush_sdata_00201E3C = 1;
}

void Se_SetMode(s32 arg0) {
    (*se_bss_004BAA28) = arg0;
    (*se_dma_bss_004BAA24) = arg0;
}

void Se_SetMasterVolume(s32 arg0) {
    SndDrv_Call1(4, 1, 0x400, arg0 & 0xFFFF);
}

void Se_StopGroup(s32 arg0) {
    SndDrv_Call1(4, 1, 0x10300, arg0);
}

s32 Se_GetFlag(void) {
    return (*D_004BA044);
}

s32 Se_ReadStatus(void) {
    s32 r;
    u8 *s;
    s32 i;
    u8 *d;

    r = SndDrv_CallWithData(4, 1, 0, 0xA0, 0x810200, NULL);
    s = (u8 *)(s32)SndDrv_GetRecvBuffer();
    d = D_004BA040;
    for (i = 0; i < 0xA0; i++) {
        *d = *s;
        s = s + 1;
        d = d + 1;
    }
    return r;
}

/* The sound-effect tables at D_004BA500, as this function reads them. */
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 statusWord;
} SePort;

typedef struct {
    s8 bit;
    s8 port;
    s8 state;
    s8 x3;
} SeVoice;

typedef struct {
    char pad[0x200];
    SePort ports[8];
    SeVoice voices[64];
    char pad2[0xA0];
    s8 voiceMap[8][32]; /* voice index per port and status bit, or -1 */
} SeTables;

/* The driver's reply: eight status words, one bit per sounding voice. */
#define SE_STATUS_SIZE (8 * sizeof(u32))

extern SeTables D_004BA500;
extern u32 bgm_bss_004BA000[];

/* Fetch the driver's voice status and mark every voice that was playing
 * (state 1) and whose status bit has dropped as finished (-1). */
void Se_UpdateStatus(void) {
    s32 *reply;
    s32 bit;
    s32 i;
    s8 voice;
    SeVoice *v;

    reply = SndDrv_GetRecvBuffer();
    SndDrv_CallWithData(4, 1, 0, 0x20, 0x20700, NULL);
    /* The counter is shared with the loops below; a copy helper with its
     * own counter changes the registers of the port loop. */
    for (i = 0; i < SE_STATUS_SIZE; i++) {
        ((u8 *)bgm_bss_004BA000)[i] = ((u8 *)reply)[i];
    }
    for (i = 0; i < 8; i++) {
        for (bit = 0; bit < 32; bit++) {
            voice = D_004BA500.voiceMap[i][bit];
            if (!(0 > voice) && voice < 0x40) {
                if (D_004BA500.voices[voice].state == 1 &&
                        !((1 << bit) & bgm_bss_004BA000[D_004BA500.ports[i].statusWord])) {
                    D_004BA500.voices[voice].state = -1;
                    D_004BA500.voiceMap[i][bit] = -1;
                }
            }
        }
    }
    for (i = 0; i < 0x40; i++) {
        v = &D_004BA500.voices[i];
        if (v->state == 1 &&
                !((1 << v->bit) & bgm_bss_004BA000[D_004BA500.ports[v->port].statusWord])) {
            v->state = -1;
        }
    }
}

s32 se_flush_sdata_00201E3C = 1;
u32 bgm_bss_004BA000[0x10];
