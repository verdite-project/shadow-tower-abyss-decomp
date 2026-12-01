#ifndef SDK_LIBIPU_H
#define SDK_LIBIPU_H

#include "types.h"

void sceIpuInit(void);
int sceIpuSync(int mode, unsigned short timeout);
#endif
