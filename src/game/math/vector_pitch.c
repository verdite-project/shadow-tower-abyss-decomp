#include "common.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"

void Vec_GetYawPitchBetween(Vec *p0_in, Vec *p1_in, Vec *p2_in, f32 *o1, f32 *o2) {
    f32 *p0 = (f32 *)p0_in;
    f32 *p1 = (f32 *)p1_in;
    f32 *p2 = (f32 *)p2_in;
    Vec r;
    f32 a, c, b, e, d, w;

    sceVu0SubVector(&r, p2, p0);
    sceVu0Normalize(&r, &r);
    a = atan2f(p1[0], p1[2]);
    c = -asinf(p1[1]);
    b = atan2f(r.x, r.z);
    e = -asinf(r.y);
    if (o1 != NULL) {
        d = b - a;
        w = d - TWO_PI * (s32)(d / TWO_PI);
        if (w > PI) {
            w -= TWO_PI;
        } else if (w < -PI) {
            w += TWO_PI;
        }
        *o1 = w;
    }
    if (o2 != NULL) {
        d = e - c;
        w = d - TWO_PI * (s32)(d / TWO_PI);
        if (w > PI) {
            w -= TWO_PI;
        } else if (w < -PI) {
            w += TWO_PI;
        }
        *o2 = w;
    }
}
