#include <reent.h>
#include <errno.h>

int *__errno(void) {
    return &_impure_ptr->_errno;
}
