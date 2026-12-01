#ifndef SDK_LIBMC_H
#define SDK_LIBMC_H

#include "types.h"

s32 sceMcInit(void);
s32 sceMcSync(s32, s32 *, s32 *);
s32 sceMcOpen(s32, s32, void *, s32);
s32 sceMcClose(s32);
s32 sceMcRead(s32, void *, s32);
s32 sceMcWrite(s32, void *, s32);
#endif
