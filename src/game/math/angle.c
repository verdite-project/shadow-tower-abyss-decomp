#include "common.h"

f32 Angle_Wrap2Pi(f32 a) {
    a -= TWO_PI * (s32)(a / TWO_PI);
    if (a < 0.0f) {
        a += TWO_PI;
    }
    return a;
}
