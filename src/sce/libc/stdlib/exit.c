#include <stdlib.h>
#include <unistd.h>
#include <reent.h>
#include <libc_internal.h>

void exit(int code) {
    register struct _atexit *p;
    register int n;

    for (p = _impure_ptr->atexit; p; p = p->next) {
        for (n = p->ind; --n >= 0;) {
            (*p->fns[n])();
        }
    }
    if (_impure_ptr->cleanup) {
        (*(void (*)(struct _reent *))_impure_ptr->cleanup)(_impure_ptr);
    }
    _exit(code);
}
