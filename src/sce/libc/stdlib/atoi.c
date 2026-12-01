#include <stdlib.h>
#include <string.h>
#include <reent.h>

int atoi(const char *str) {
    return (int)strtol(str, 0, 0xA);
}
