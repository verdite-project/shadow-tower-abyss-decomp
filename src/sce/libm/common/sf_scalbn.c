#include <math_private.h>
#include <math.h>

#define huge ((float)1.0e+30)
#define tiny 0x1.4484bep-100f

float scalbnf(float x, int n) {
    int ix, k;
    unsigned int hx;

    GET_FLOAT_WORD(ix, x);
    hx = ix & 0x7fffffff;
    k = hx >> 23; /* extract exponent */
    if (hx < 0x00800000) {
        return x; /* +-0 */
    }
    k = k + n;
    if (k > 0xff) {
        return huge * copysignf(huge, x); /* overflow  */
    }
    if (k > 0) { /* normal result */
        SET_FLOAT_WORD(x, (ix & 0x807fffff) | (k << 23));
        return x;
    }
    if (n > 50000) { /* in case integer overflow in n+k */
        return huge * copysignf(huge, x); /*overflow*/
    } else {
        return tiny * copysignf(tiny, x); /*underflow*/
    }
}
