#include <math.h>
#include <math_private.h>

double pow(double x, double y) {
    return __ieee754_pow(x, y);
}
