#include <eekernel.h>
#include <reent.h>
#include <libc_internal.h>

static int lock_owner = -1;
static int lock_count = 0;

void __malloc_lock(struct _reent *ptr) {
    int id = GetThreadId();

    if (lock_owner == id) {
        lock_count++;
        return;
    }
    WaitSema(__malloc_sema);
    lock_owner = id;
    lock_count++;
}

void __malloc_unlock(struct _reent *ptr) {
    if (--lock_count == 0) {
        lock_owner = -1;
        SignalSema(__malloc_sema);
    }
}
