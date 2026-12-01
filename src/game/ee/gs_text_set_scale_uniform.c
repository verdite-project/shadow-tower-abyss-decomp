#include "game/ee.h"

void GsText_SetScaleUniform(f32 x) {
    Vec2 v;

    x /= gs_text_00201E5C->font->height;
    v.x = x;
    v.y = x;
    GsText_SetScale(&v);
}
