#include <math.h>
#include <math_private.h>

#define tiny ((float)1.0e-30)

#define pi_o_2 ((float)1.5707963705e+00)

#define pi ((float)3.1415925026e+00)

#define pi_lo ((float)1.5099578832e-07)

float __ieee754_atan2f(float y, float x) {
    float z;
    int k, m, hx, hy, ix, iy;

    GET_FLOAT_WORD(hx, x);
    ix = hx & 0x7fffffff;
    GET_FLOAT_WORD(hy, y);
    iy = hy & 0x7fffffff;
    if (hx == 0x3f800000) {
        return atanf(y);
    }
    m = ((hy >> 31) & 1) | ((hx >> 30) & 2);
    if (iy < 0x00800000) {
        switch (m) {
        case 0:
        case 1:
            return y;
        case 2:
            return pi + tiny;
        case 3:
            return -pi - tiny;
        }
    }
    if (ix < 0x00800000) {
        return (hy < 0) ? -pi_o_2 - tiny : pi_o_2 + tiny;
    }
    k = (iy - ix) >> 23;
    if (k > 60) {
        z = pi_o_2 + (float)0.5 * pi_lo;
    } else if (hx < 0 && k < -60) {
        z = 0.0f;
    } else {
        z = atanf(fabsf(y / x));
    }
    switch (m) {
    case 0:
        return z;
    case 1: {
        unsigned int zh;

        GET_FLOAT_WORD(zh, z);
        SET_FLOAT_WORD(z, zh ^ 0x80000000);
    }
        return z;
    case 2:
        return pi - (z - pi_lo);
    default:
        return (z - pi_lo) - pi;
    }
}
