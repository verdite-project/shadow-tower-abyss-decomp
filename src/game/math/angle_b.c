#include "common.h"
#include "game/math.h"

f32 Angle_Wrap2PiB(f32 a) {
    a -= TWO_PI * (s32)(a / TWO_PI);
    if (a < 0.0f) {
        a += TWO_PI;
    }
    return angle_b_bss_00270560[(s32)(100.0f * a)];
}

/* .bss */
f32 angle_b_bss_00270560[0x278];
