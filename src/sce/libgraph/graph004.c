#include <libgraph.h>
#include <eeregs.h>

void sceGsPutDispEnv(sceGsDispEnv *disp) {
    if (sceGsGetGParam()->sceGsVersion == 1) {
        *GS_PMODE = disp->pmode;
        *GS_DISPFB1 = disp->dispfb;
        *GS_DISPLAY1 = disp->display;
        *GS_EXTDATA = disp->bgcolor;
    } else {
        *GS_PMODE = disp->pmode;
        *GS_SMODE2 = disp->smode2;
        *GS_DISPFB2 = disp->dispfb;
        *GS_DISPLAY2 = disp->display;
        *GS_BGCOLOR = disp->bgcolor;
    }
}
