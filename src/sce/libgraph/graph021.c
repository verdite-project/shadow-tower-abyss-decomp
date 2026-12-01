#include <libgraph.h>

void sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff) {
    unsigned long long scissor = draw->scissor1;
    long long x, y, xoff, yoff, hi;

    y = (short)centery;
    y -= (unsigned long long)((int)((scissor >> 48) & 0x7FF) + 1) >> 1;
    yoff = y << 4;
    x = (short)centerx;
    x -= (unsigned long long)((int)((scissor >> 16) & 0x7FF) + 1) >> 1;
    xoff = x << 4;
    if (halfoff != 0) {
        hi = (yoff + 8) << 32;
    } else {
        hi = y << 36;
    }
    draw->xyoffset1 = xoff | hi;
}
