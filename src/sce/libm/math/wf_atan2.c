#include <math.h>
#include <math_private.h>

float atan2f(float y, float x) {
    return __ieee754_atan2f(y, x);
}
