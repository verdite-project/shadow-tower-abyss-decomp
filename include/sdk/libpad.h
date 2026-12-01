#ifndef SDK_LIBPAD_H
#define SDK_LIBPAD_H

#include "types.h"

int scePadEnd(void);
int scePadEnterPressMode(int port, int slot);
int scePadExitPressMode(int port, int slot);
int scePadGetButtonMask(int port, int slot);
int scePadGetDmaStr(int port, int slot);
int scePadGetFrameCount(int port, int slot);
int scePadGetModVersion(void);
int scePadGetPortMax(void);
int scePadGetReqState(int port, int slot);
int scePadGetSlotMax(int port);
int scePadGetState(int port, int slot);
int scePadInfoAct(int port, int slot, int act, int term);
int scePadInfoComb(int port, int slot, int comb, int term);
int scePadInfoMode(int port, int slot, int term, int index);
int scePadInfoPressMode(int port, int slot);
int scePadInit(int a0);
int scePadInit2(int a0);
int scePadPortClose(int port, int slot);
int scePadPortOpen(int port, int slot, void *addr);
int scePadRead(int port, int slot, void *data);
void scePadReqIntToStr(unsigned int state, char *str);
int scePadSetActAlign(int port, int slot, char *act);
int scePadSetActDirect(int port, int slot, unsigned char *act);
int scePadSetButtonInfo(int port, int slot, int mask);
int scePadSetMainMode(int port, int slot, int mode, int option);
int scePadSetReqState(int port, int slot, int state);
int scePadSetVrefParam(int port, int slot, void *param);
int scePadSetWarningLevel(int level);
void scePadStateIntToStr(unsigned int state, char *str);
#endif
