#ifndef SDK_LIBMPEG_H
#define SDK_LIBMPEG_H

#include "types.h"

int sceMpegDemuxPss(void *mp, void *buf, int size);
void sceMpegInit(void);
#endif
