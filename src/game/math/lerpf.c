#include "common.h"

f32 Lerpf(f32 fparg0, f32 fparg1, f32 fparg2) {
    return fparg0 + (fparg2 * (fparg1 - fparg0));
}
