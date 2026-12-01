#include "common.h"
#include "sdk/math.h"

f32 Vec_YawAngle(Vec *v) {
    f32 a = atan2f(v->x, v->z) + PI;

    return WRAP(a);
}
