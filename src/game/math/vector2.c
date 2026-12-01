#include "types.h"
#include "sdk/math.h"

f32 Vec2_Angle(f32 *a, f32 *b) {
    f32 dx = a[0] - b[0];
    f32 dy = a[1] - b[1];
    f32 r;

    if (0.0f == dx) {
        r = 0.0f;
    } else {
        r = atanf(dx / dy);
    }
    if (dy < 0.0f) {
        r += 3.141592f;
    }
    return r;
}
