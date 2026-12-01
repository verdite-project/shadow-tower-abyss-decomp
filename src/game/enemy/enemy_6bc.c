#include "common.h"
#include "game/enemy.h"

f32 Enemy_Get6BC(s8 *arg0) {
    return M2C_FIELD(arg0, f32 *, 0x6BC);
}
