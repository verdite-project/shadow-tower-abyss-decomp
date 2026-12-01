#include <stdlib.h>
#include <string.h>
#include <reent.h>
#include <errno.h>
#include <unistd.h>

long _lseek_r(struct _reent *ptr, int fd, long pos, int whence) {
    long ret;

    errno = 0;
    ret = lseek(fd, pos, whence);
    if (ret == -1) {
        if (errno != 0) {
            ptr->_errno = errno;
        }
    }
    return ret;
}
