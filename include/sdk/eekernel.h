#ifndef SDK_EEKERNEL_H
#define SDK_EEKERNEL_H

#include "types.h"

void FlushCache(s32);
void EnableIntc(s32);
void DisableIntc(s32);
void DeleteThread(s32);
void TerminateThread(s32);
#endif
