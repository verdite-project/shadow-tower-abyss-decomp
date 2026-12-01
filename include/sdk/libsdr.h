#ifndef SDK_LIBSDR_H
#define SDK_LIBSDR_H

#include "types.h"

int sceSdRemote(int arg, ...);
int sceSdRemoteInit(void);
int sceSdTransToIOP(void *buff, unsigned int sendAddr, unsigned int size, unsigned int isBlock);
#endif
