#include "common.h"

/* The sound-effect tables at D_004BA500, as this function reads them. */
typedef struct { s32 x0; s32 x4; s32 x8; s32 statusWord; } SePort;
typedef struct { s8 bit; s8 port; s8 state; s8 x3; } SeVoice;
typedef struct {
    char pad[0x200];
    SePort ports[8];
    SeVoice voices[64];
    char pad2[0xA0];
    s8 voiceMap[8][32];     /* voice index per port and status bit, or -1 */
} SeTables;

/* The driver's reply: eight status words, one bit per sounding voice. */
#define SE_STATUS_SIZE (8 * sizeof(u32))

extern SeTables D_004BA500;
extern u32 gBgmBss_004BA000[];
s32 SndDrv_CallWithData_1_001D8350(s32 a, s32 b, s32 c, s32 d, s32 e, void *m);
s32 *SndDrv_GetRecvBuffer_1_001D8340(void);

/* Fetch the driver's voice status and mark every voice that was playing
 * (state 1) and whose status bit has dropped as finished (-1). */
void Se_UpdateStatus_0_001D9FC0(void) {
    s32 *reply;
    s32 bit;
    s32 i;
    s8 voice;
    SeVoice *v;

    reply = SndDrv_GetRecvBuffer_1_001D8340();
    SndDrv_CallWithData_1_001D8350(4, 1, 0, 0x20, 0x20700, NULL);
    /* The counter is shared with the loops below; a copy helper with its
     * own counter changes the registers of the port loop. */
    for (i = 0; i < SE_STATUS_SIZE; i++) {
        ((u8 *)gBgmBss_004BA000)[i] = ((u8 *)reply)[i];
    }
    for (i = 0; i < 8; i++) {
        for (bit = 0; bit < 32; bit++) {
            voice = D_004BA500.voiceMap[i][bit];
            if (!(0 > voice) && voice < 0x40) {
                if (D_004BA500.voices[voice].state == 1
                    && !((1 << bit) & gBgmBss_004BA000[D_004BA500.ports[i].statusWord])) {
                    D_004BA500.voices[voice].state = -1;
                    D_004BA500.voiceMap[i][bit] = -1;
                }
            }
        }
    }
    for (i = 0; i < 0x40; i++) {
        v = &D_004BA500.voices[i];
        if (v->state == 1 && !((1 << v->bit) & gBgmBss_004BA000[D_004BA500.ports[v->port].statusWord])) {
            v->state = -1;
        }
    }
}
