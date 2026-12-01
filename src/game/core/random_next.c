#include "game/data.h"

s32 Rand_Next(void) {
    random_next_sdata_00201C84 = random_next_sdata_00201C88 + (random_next_sdata_00201C84 * 0x85);
    random_next_sdata_00201C88 =
            (random_next_sdata_00201C84 * 5) + (random_next_sdata_00201C88 * 7);
    return random_next_sdata_00201C84 ^ random_next_sdata_00201C88;
}

s32 random_next_sdata_00201C84 = 0x74915435;
s32 random_next_sdata_00201C88 = -0x17cacaac;
