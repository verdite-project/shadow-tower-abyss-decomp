#include "actor.h"
#include "game/enemy.h"

u32 Enemy_GetPartFlagS(Actor *o, u8 i) {
    return o->partDefs[i]->unk_2D.f.b3;
}

s32 Enemy_GetMotionFrame(Actor *arg0) {
    s32 var_v0_2;
    u16 temp_a2;
    s8 **temp_a1;
    s8 *var_v0;

    temp_a1 = M2C_FIELD(arg0, s8 ***, 0x4A8);
    temp_a2 = M2C_FIELD(arg0, u16 *, 0x4AC);
    if (temp_a1 != NULL) {
        var_v0_2 = M2C_FIELD(*temp_a1, s32 *, 0x13C) + ((temp_a2 & 0xFFFF) * 0x54);
    } else {
        var_v0_2 = 0;
    }
    if (var_v0_2 != 0) {
        var_v0 = NULL;
        if (temp_a1 != NULL) {
            var_v0 = (signed char *)(M2C_FIELD(*temp_a1, s32 *, 0x13C) +
                                     ((temp_a2 & 0xFFFF) * 0x54));
        }
        return M2C_FIELD(var_v0, u8 *, 0x2F);
    }
    return 0U;
}
