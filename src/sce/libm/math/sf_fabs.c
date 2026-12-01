#include <math_private.h>
#include <math.h>

float fabsf(float x) {
    unsigned int ix;

    GET_FLOAT_WORD(ix, x);
    SET_FLOAT_WORD(x, ix & 0x7fffffff);
    return x;
}
