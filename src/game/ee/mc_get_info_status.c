#include "game/ee.h"

s32 Mc_GetInfoStatus(s32 n) {
    McState *t = &mc_state_004B63B8;
    s32 i = t->port;
    s32 j = t->slot;
    s32 r;

    if (n >= 0) {
        if (t->format[i][j] == 0) {
            return t->type[i][j] != 3 ? 3 : 1;
        }
        return t->type[i][j] == 3;
    }
    if (n == -1) {
        return t->type[i][j] == 3 ? 1 : 2;
    }
    if (n == -2) {
        return t->type[i][j] == 3 ? 1 : 4;
    }
    if (n < -10 || n == -5) {
        return 1;
    }
    return 100;
}
