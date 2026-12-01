#include "game/mdl.h"

typedef struct {
    s32 off;
    s32 x4;
} Ent;

f32 Mdl_GetMotionLength(MdlRes *t, u16 i) {
    f32 r;

    if (t->motion_count == 0) {
        r = 0.0f;
    } else {
        r = 0.00041666668f * (f32) *
            (s32 *)(*t->base + ((Ent(*)[2])((s32)t + 0x40))[t->mesh_count][i].off + 4);
    }
    return r;
}
