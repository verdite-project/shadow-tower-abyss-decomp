#include <libgraph.h>
#include <eeregs.h>
#include <eekernel.h>

static char sceGsVersion[16] __attribute__((aligned(16))) = "PsIIlibgraph2500";
static sceGsGParam gsGParam = { 1, 2, 1, 3, 0, 0 };

void sceGsResetGraph(short mode, short inter, short omode, short ffmd) {
    sceGsGParam *gp;

    switch (mode) {
    case 0:
        gp = sceGsGetGParam();
        *GS_CSR = 0x200;
        gp->sceGsInterMode = inter;
        gp->sceGsOutMode = omode;
        gp->sceGsVersion = (*GS_CSR >> 16) & 0xFF;
        GsPutIMR(0xFF00);
        gp->sceGsFFMode = ffmd != 0;
        if (gp->sceGsVSCfunc != 0) {
            DisableIntc(2);
            RemoveIntcHandler(2, gp->sceGsVSCid);
            gp->sceGsVSCfunc = 0;
            gp->sceGsVSCid = 0;
        }
        SetGsCrt(inter & 1, omode & 0xFF, ffmd & 1);
        break;
    case 1:
        *GS_CSR = 0x100;
        break;
    case 5:
        gp = sceGsGetGParam();
        gp->sceGsInterMode = inter;
        gp->sceGsOutMode = omode;
        gp->sceGsVersion = (*GS_CSR >> 16) & 0xFF;
        gp->sceGsFFMode = ffmd != 0;
        SetGsCrt(inter & 1, omode & 0xFF, ffmd & 1);
        break;
    }
}

sceGsGParam *sceGsGetGParam(void) {
    return &gsGParam;
}
