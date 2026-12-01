#include "game/ee.h"

typedef struct {
    char pad[8];
    u16 h;
} T;

typedef struct {
    char pad[0x28];
    T *t;
} S;

extern S *gs_text_00201E5C;

void GsText_SetScaleUniform(f32 x) {
    Vec2 v;

    x /= gs_text_00201E5C->t->h;
    v.x = x;
    v.y = x;
    GsText_SetScale(&v);
}
