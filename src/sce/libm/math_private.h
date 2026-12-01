#ifndef MATH_PRIVATE_H
#define MATH_PRIVATE_H

#include <math.h>

typedef union {
    float value;
    unsigned int word;
} ieee_float_shape_type;

typedef union {
    double value;
    struct {
        unsigned int lsw;
        unsigned int msw;
    } parts;
} ieee_double_shape_type;

#define EXTRACT_WORDS(hi, lo, d)     \
    do {                             \
        ieee_double_shape_type ew_u; \
        ew_u.value = (d);            \
        (hi) = ew_u.parts.msw;       \
        (lo) = ew_u.parts.lsw;       \
    } while (0)
#define GET_HIGH_WORD(i, d)          \
    do {                             \
        ieee_double_shape_type gh_u; \
        gh_u.value = (d);            \
        (i) = gh_u.parts.msw;        \
    } while (0)
#define GET_LOW_WORD(i, d)           \
    do {                             \
        ieee_double_shape_type gl_u; \
        gl_u.value = (d);            \
        (i) = gl_u.parts.lsw;        \
    } while (0)
#define INSERT_WORDS(d, ix0, ix1)    \
    do {                             \
        ieee_double_shape_type iw_u; \
        iw_u.parts.msw = (ix0);      \
        iw_u.parts.lsw = (ix1);      \
        (d) = iw_u.value;            \
    } while (0)
#define SET_HIGH_WORD(d, v)          \
    do {                             \
        ieee_double_shape_type sh_u; \
        sh_u.value = (d);            \
        sh_u.parts.msw = (v);        \
        (d) = sh_u.value;            \
    } while (0)
#define SET_LOW_WORD(d, v)           \
    do {                             \
        ieee_double_shape_type sl_u; \
        sl_u.value = (d);            \
        sl_u.parts.lsw = (v);        \
        (d) = sl_u.value;            \
    } while (0)
#define GET_FLOAT_WORD(i, d)        \
    do {                            \
        ieee_float_shape_type gf_u; \
        gf_u.value = (d);           \
        (i) = gf_u.word;            \
    } while (0)
#define SET_FLOAT_WORD(d, i)        \
    do {                            \
        ieee_float_shape_type sf_u; \
        sf_u.word = (i);            \
        (d) = sf_u.value;           \
    } while (0)

double __ieee754_pow(double x, double y);
double __ieee754_sqrt(double x);
float __ieee754_acosf(float x);
float __ieee754_asinf(float x);
float __ieee754_atan2f(float y, float x);
float __ieee754_expf(float x);
float __ieee754_powf(float x, float y);
int __ieee754_rem_pio2f(float x, float *y);
float __ieee754_sqrtf(float x);
float __kernel_cosf(float x, float y);
int __kernel_rem_pio2f(float *x, float *y, int e0, int nx, int prec, const int *ipio2);
float __kernel_sinf(float x, float y, int iy);
float __kernel_tanf(float x, float y, int iy);
#endif /* SCE_LIBM_MATH_PRIVATE_H */
