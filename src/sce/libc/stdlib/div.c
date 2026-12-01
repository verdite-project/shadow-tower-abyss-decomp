#include <stdlib.h>

div_t div(int numer, int denom) {
    div_t r;

    r.quot = numer / denom;
    r.rem = numer % denom;
    if (numer >= 0 && r.rem < 0) {
        ++r.quot;
        r.rem -= denom;
    } else if (numer < 0 && r.rem > 0) {
        --r.quot;
        r.rem += denom;
    }
    return r;
}
