#include <stdlib.h>
#include <reent.h>
#include <libc_internal.h>

void *memalign(unsigned int align, unsigned int nbytes) {
    void *p;

    __malloc_lock(_impure_ptr);
    p = _memalign_r(_impure_ptr, align, nbytes);
    __malloc_unlock(_impure_ptr);
    return p;
}
