#include <eekernel.h>
#include <stdio.h>
#include <sifrpc.h>
#include <libcdvd_internal.h>
#include <libcdvd.h>

int sceCdReadClock(sceCdCLOCK *rtc) {
    int *p;
    int v;

    if (_sceCd_scmd_prechk(0xF) == 0) {
        return 0;
    }
    if (SCE_CD_debug > 0) {
        scePrintf("Libcdvd call Clock read 1\n");
    }
    p = _sceCd_scmdrdata;
    if (sceSifCallRpc(&_sceCd_cd_scmd, 1, 0, 0, 0, p, 0x10, 0, 0) < 0) {
        SignalSema(*(volatile int *)&_sceCd_scmd_semid);
        return 0;
    }
    *rtc = *(sceCdCLOCK *)((int)(p + 1) | 0x20000000);
    if (SCE_CD_debug > 0) {
        scePrintf("Libcdvd call Clock read 2\n");
    }
    v = *(int *)((int)p | 0x20000000);
    SignalSema(*(volatile int *)&_sceCd_scmd_semid);
    return v;
}
