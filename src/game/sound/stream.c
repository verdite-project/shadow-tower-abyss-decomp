#include "game/sound.h"
#include "sdk/string.h"

extern u16 stream_sbss_0020230C;

s32 Strm_DrvGetStatus(void) {
    SndDrv_Call(5, 1, 0x03030000);
}

void Strm_DrvSetParamA(s32 arg0) {
    SndDrv_Call1(5, 1, 0x03040000, arg0);
}

void Strm_DrvStop(s32 arg0) {
    SndDrv_Call1(5, 1, 0x03070000, arg0);
}

void Strm_DrvSetVolume(s32 a, u16 b, u16 c) {
    SndDrv_CallArgs(5, 1, 0x3090000, a, b, c);
}

s32 Strm_DrvSetMode(s32 d, s32 e) {
    SndDrv_CallArgs(5, 1, 0x3060000, d, e);
}

s32 Strm_DrvOpen(s32 x, s32 y, s32 z) {
    return SndDrv_CallArgs(5, 1, 0x3020000, x, y, z) != 0;
}

s32 Strm_DrvOpenFile(s32 a0, void *s, s32 a2) {
    s32 n = strlen(s);

    if (!SndDrv_CallArgs(5, 1, 0x3010000, a0, a2)) {
        SndDrv_CallArgs(5, 1, 0x3040000, a0);
        return 0;
    }
    if (!SndDrv_CallWithData(5, 1, n + 1, 0, a0 | 0x30C0000, s)) {
        SndDrv_Call1(5, 1, 0x3040000, a0);
        return 0;
    }
    return 1;
}

void Strm_DrvClose(void) {
    if (stream_sbss_0020230C != 0) {
        SndDrv_Call(5, 1, 0x40000);
        stream_sbss_0020230C = 0;
    }
}

/* Turn the sound driver's output on once.
 * cf. KFIV's SoundDriver_EnableOutput (kfiv-decomp src/game/sound/sound.c),
 * which sends the same kind of remote command and sets the same flag. */

void Strm_DrvInit(void) {
    if (stream_sbss_0020230C != 1) {
        SndDrv_Call(5, 1, 0x30000);
        stream_sbss_0020230C = 1;
    }
}
