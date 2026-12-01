#include <libgraph.h>

short sceGszbufaddr(short psm, short w, short h) {
    sceGsGParam *gp = sceGsGetGParam();
    int fbw;
    int fbh;

    fbw = (w + 63) / 64;
    if (psm & 2) {
        fbh = (h + 63) / 64;
    } else {
        fbh = (h + 31) / 32;
    }
    if (gp->sceGsInterMode == 1 && gp->sceGsFFMode == 0) {
        return fbw * fbh;
    }
    return fbw * fbh * 2;
}
