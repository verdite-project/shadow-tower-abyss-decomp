#include "game/ee.h"

int Mc_GetFormatRaw(int a, int b) {
    return mc_state_004B63B8.type[a * 4 + b];
}
