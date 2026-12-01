#ifndef SDK_LIBDEV_H
#define SDK_LIBDEV_H

#include "types.h"

int sceDevVif0Continue(void);
unsigned int sceDevVif0GetErr(void);
int sceDevVif0GetRegs(void *cnd);
int sceDevVif0GetStat(void);
int sceDevVif0Pause(int mode);
unsigned int sceDevVif0PutErr(unsigned int me0, unsigned int me1, unsigned int mii);
int sceDevVif0PutFifo(void *src, int qwc);
void sceDevVif0Reset(void);
int sceDevVu0Continue(void);
int sceDevVu0GetCtx(void *cnd);
int sceDevVu0GetDbf(void);
int sceDevVu0GetStat(void);
int sceDevVu0GetStop(void);
unsigned int sceDevVu0GetTpc(void);
int sceDevVu0IsRunning(void);
void sceDevVu0Pause(void);
int sceDevVu0PutCtx(void *cnd);
void sceDevVu0PutDbf(int on);
void sceDevVu0PutStop(int on);
int sceDevVu0Reset(void);
void sceDevVu0Start(unsigned int addr);
#endif
