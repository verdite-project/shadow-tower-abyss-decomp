#ifndef SDK_SIFDEV_H
#define SDK_SIFDEV_H

#include "types.h"

s32 sceOpen(const void *, s32);
s32 sceClose(s32);
s32 sceLseek(s32, s32, s32);
s32 sceRead(s32, void *, s32);
#endif
