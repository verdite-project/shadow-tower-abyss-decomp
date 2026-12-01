#include "game/ee.h"

f32 Ease_In(EaseSpan *r, u32 x) {
    f32 t = (f32)(x - r->start) / (f32)(r->end - r->start);

    return t * (2.0f - t);
}
