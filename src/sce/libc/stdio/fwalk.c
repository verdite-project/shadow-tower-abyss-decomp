#include <reent.h>
#include <libc_internal.h>

int _fwalk(struct _reent *ptr, int (*function)()) {
    FILE *fp;
    int n, ret = 0;
    struct _glue *g;

    for (g = &ptr->glue; g != 0; g = g->next) {
        for (fp = g->iobs, n = g->niobs; --n >= 0; fp++) {
            if (fp->flags != 0) {
                ret |= function(fp);
            }
        }
    }
    return ret;
}
