#include <libgraph.h>
#include <eeregs.h>
#include <eekernel.h>

int sceGsSyncV(int mode) {
    sceGsGParam *gp = sceGsGetGParam();
    long field;

    if (gp->sceGsVSCfunc == 0) {
        VSync();
        if (gp->sceGsInterMode != 1) {
            return 1;
        }
        return (int)((*GS_CSR >> 13) & 1);
    }
    field = VSync2();
    field = (field >> 13) & 1;
    if (gp->sceGsInterMode != 1) {
        return 1;
    }
    return (int)field;
}
