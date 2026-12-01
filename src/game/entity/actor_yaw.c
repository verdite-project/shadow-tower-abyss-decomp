#include "sdk/math.h"
#include "game/entity.h"

void Actor_GetYawPitch(void *a, void *yaw_in, void *pitch_in) {
    f32 *yaw = (f32 *)yaw_in;
    f32 *pitch = (f32 *)pitch_in;
    f32 v[4];

    Actor_GetDir(a, v);
    if (yaw) {
        *yaw = atan2f(v[0], v[2]);
    }
    if (pitch) {
        *pitch = -asinf(v[1]);
    }
}
