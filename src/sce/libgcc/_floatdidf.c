#include "libgcc2.h"

#define HIGH_HALFWORD_COEFF (((unsigned long long)1) << (WORD_SIZE / 2))

DFtype __floatdidf(DItype u) {
    DFtype d;

    d = (SItype)(u >> WORD_SIZE);
    d *= HIGH_HALFWORD_COEFF;
    d *= HIGH_HALFWORD_COEFF;
    d += (USItype)(u & (HIGH_WORD_COEFF - 1));
    return d;
}
