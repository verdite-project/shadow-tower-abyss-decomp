#include "types.h"
#include "sdk/math.h"

void Color_Double(u8 *c) {
    s32 v;

    v = (c[0] * 256) / 128;
    c[0] = v < 0 ? 0 : (v > 0xFF ? 0xFF : v);
    v = (c[1] * 256) / 128;
    c[1] = v < 0 ? 0 : (v > 0xFF ? 0xFF : v);
    v = (c[2] * 256) / 128;
    c[2] = v < 0 ? 0 : (v > 0xFF ? 0xFF : v);
}

void Color_Pulse(u8 *p, f32 f) {
    s32 v = 96.0f + fabsf(128.0f * sinf(0.05f * f));

    p[0] = p[0] * v / 128;
    p[1] = p[1] * v / 128;
    p[2] = p[2] * v / 128;
}

void Color_PulseB(u8 *c, f32 t) {
    s32 k = fabsf(128.0f * sinf(0.05f * t));

    c[3] = c[3] * k / 128;
}
