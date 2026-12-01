#include <libdev_internal.h>

#define LQC2(vf, off, base) __asm__ __volatile__("lqc2 $" #vf ", " #off "(%0)" : : "r"(base))

int sceDevVu0PutCtx(sceDevVu0Cnd *cnd) {
    void *p = cnd;
    int v;

    if (sceDevVu0IsRunning()) {
        return 0;
    }
    LQC2(vf0, 0x0, p);
    LQC2(vf1, 0x10, p);
    LQC2(vf2, 0x20, p);
    LQC2(vf3, 0x30, p);
    LQC2(vf4, 0x40, p);
    LQC2(vf5, 0x50, p);
    LQC2(vf6, 0x60, p);
    LQC2(vf7, 0x70, p);
    LQC2(vf8, 0x80, p);
    LQC2(vf9, 0x90, p);
    LQC2(vf10, 0xA0, p);
    LQC2(vf11, 0xB0, p);
    LQC2(vf12, 0xC0, p);
    LQC2(vf13, 0xD0, p);
    LQC2(vf14, 0xE0, p);
    LQC2(vf15, 0xF0, p);
    LQC2(vf16, 0x100, p);
    LQC2(vf17, 0x110, p);
    LQC2(vf18, 0x120, p);
    LQC2(vf19, 0x130, p);
    LQC2(vf20, 0x140, p);
    LQC2(vf21, 0x150, p);
    LQC2(vf22, 0x160, p);
    LQC2(vf23, 0x170, p);
    LQC2(vf24, 0x180, p);
    LQC2(vf25, 0x190, p);
    LQC2(vf26, 0x1A0, p);
    LQC2(vf27, 0x1B0, p);
    LQC2(vf28, 0x1C0, p);
    LQC2(vf29, 0x1D0, p);
    LQC2(vf30, 0x1E0, p);
    LQC2(vf31, 0x1F0, p);
    v = cnd->status;
    CTC2(v, vi16);
    v = cnd->mac;
    CTC2(v, vi17);
    v = cnd->clipping;
    CTC2(v, vi18);
    v = cnd->r;
    CTC2(v, vi20);
    v = cnd->i;
    CTC2(v, vi21);
    v = cnd->q;
    CTC2(v, vi22);
    v = cnd->vi[0];
    CTC2(v, vi0);
    v = cnd->vi[1];
    CTC2(v, vi1);
    v = cnd->vi[2];
    CTC2(v, vi2);
    v = cnd->vi[3];
    CTC2(v, vi3);
    v = cnd->vi[4];
    CTC2(v, vi4);
    v = cnd->vi[5];
    CTC2(v, vi5);
    v = cnd->vi[6];
    CTC2(v, vi6);
    v = cnd->vi[7];
    CTC2(v, vi7);
    v = cnd->vi[8];
    CTC2(v, vi8);
    v = cnd->vi[9];
    CTC2(v, vi9);
    v = cnd->vi[10];
    CTC2(v, vi10);
    v = cnd->vi[11];
    CTC2(v, vi11);
    v = cnd->vi[12];
    CTC2(v, vi12);
    v = cnd->vi[13];
    CTC2(v, vi13);
    v = cnd->vi[14];
    CTC2(v, vi14);
    v = cnd->vi[15];
    CTC2(v, vi15);
    return 1;
}
