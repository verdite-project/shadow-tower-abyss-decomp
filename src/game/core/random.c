#include "common.h"
#include "game/core.h"

u32 Rand_Range(s32 arg0) {
    return Rand_Next() % (u32)(arg0 + 1);
}
