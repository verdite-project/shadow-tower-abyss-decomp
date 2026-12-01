#include <libdev_internal.h>

#define GET_VI(dst, vi) __asm__("cfc2.ni %0, $" #vi : "=r"(dst))

int sceDevVu0GetCtx(sceDevVu0Cnd *cnd) {
    int v;

    if (sceDevVu0IsRunning()) {
        return 0;
    }
    GET_VI(v, vi16);
    cnd->status = v;
    GET_VI(v, vi17);
    cnd->mac = v;
    GET_VI(v, vi18);
    cnd->clipping = v;
    GET_VI(v, vi20);
    cnd->r = v;
    GET_VI(v, vi21);
    cnd->i = v;
    GET_VI(v, vi22);
    cnd->q = v;
    GET_VI(v, vi0);
    cnd->vi[0] = v;
    GET_VI(v, vi1);
    cnd->vi[1] = v;
    GET_VI(v, vi2);
    cnd->vi[2] = v;
    GET_VI(v, vi3);
    cnd->vi[3] = v;
    GET_VI(v, vi4);
    cnd->vi[4] = v;
    GET_VI(v, vi5);
    cnd->vi[5] = v;
    GET_VI(v, vi6);
    cnd->vi[6] = v;
    GET_VI(v, vi7);
    cnd->vi[7] = v;
    GET_VI(v, vi8);
    cnd->vi[8] = v;
    GET_VI(v, vi9);
    cnd->vi[9] = v;
    GET_VI(v, vi10);
    cnd->vi[10] = v;
    GET_VI(v, vi11);
    cnd->vi[11] = v;
    GET_VI(v, vi12);
    cnd->vi[12] = v;
    GET_VI(v, vi13);
    cnd->vi[13] = v;
    GET_VI(v, vi14);
    cnd->vi[14] = v;
    GET_VI(v, vi15);
    cnd->vi[15] = v;
    return 1;
}
