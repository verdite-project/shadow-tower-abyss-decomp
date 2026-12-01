#ifndef LIBDEV_INTERNAL_H
#define LIBDEV_INTERNAL_H

#include <eeregs.h>
#include <libdev.h>

#define CFC2(dst, vi) __asm__ __volatile__("cfc2.ni %0, $" #vi : "=r"(dst))
#define CTC2(src, vi) __asm__ __volatile__("ctc2.ni %0, $" #vi : : "r"(src))
#endif
