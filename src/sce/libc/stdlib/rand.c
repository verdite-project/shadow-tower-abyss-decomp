#include <stdlib.h>
#include <string.h>
#include <reent.h>

#define RAND_NEXT(r) (*(unsigned long long *)((char *)(r) + 0xA8))

void srand(unsigned int seed) {
    RAND_NEXT(_impure_ptr) = seed;
}

int rand(void) {
    struct _reent *r = _impure_ptr;

    RAND_NEXT(r) = RAND_NEXT(r) * 6364136223846793005LL + 1;
    return (int)((RAND_NEXT(r) >> 32) & 0x7fffffff);
}
