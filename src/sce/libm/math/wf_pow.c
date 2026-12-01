#include <math.h>
#include <math_private.h>

float powf(float x, float y) {
    return __ieee754_powf(x, y);
}
