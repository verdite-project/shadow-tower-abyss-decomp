#ifndef SDK_LIBCDVD_H
#define SDK_LIBCDVD_H

#include "types.h"

int sceCdCallback(int func);
void sceCdDelayThread(unsigned short ticks);
int sceCdDiskReady(int mode);
int sceCdGetError(void);
int sceCdInit(int mode);
int sceCdInitEeCB(int priority, void *stack, int stackSize);
int sceCdMmode(int media);
int sceCdNcmdDiskReady(void);
int sceCdPOffCallback(int func, int arg);
int sceCdStInit(int bufmax, int bankmax, void *buf);
int sceCdStPause(void);
int sceCdStRead(int sectors, void *buf, int mode, int *err);
int sceCdStResume(void);
int sceCdStSeek(int lsn);
int sceCdStSeekF(int lsn);
int sceCdStStat(void);
int sceCdStStop(void);
int sceCdSync(int mode);
int sceCdSyncS(int mode);
#endif
