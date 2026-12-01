#ifndef LIBPAD_H
#define LIBPAD_H

int scePadInit(int mode);
int scePadInit2(int mode);
int scePadEnd(void);
int scePadPortOpen(int port, int slot, void *addr);
int scePadPortClose(int port, int slot);
void *scePadGetDmaStr(int port, int slot);
int scePadGetFrameCount(int port, int slot);
int scePadRead(int port, int slot, void *rdata);
int scePadGetState(int port, int slot);
void scePadStateIntToStr(unsigned int state, char *str);
int scePadSetReqState(int port, int slot, int state);
int scePadGetReqState(int port, int slot);
void scePadReqIntToStr(unsigned int state, char *str);
int scePadInfoAct(int port, int slot, int actno, int term);
int scePadInfoComb(int port, int slot, int listno, int offs);
int scePadInfoMode(int port, int slot, int term, int offs);
int scePadSetMainMode(int port, int slot, int offs, int lock);
int scePadSetActDirect(int port, int slot, unsigned char *data);
int scePadSetActAlign(int port, int slot, char *data);
int scePadGetButtonMask(int port, int slot);
int scePadSetButtonInfo(int port, int slot, int info);
int scePadInfoPressMode(int port, int slot);
int scePadEnterPressMode(int port, int slot);
int scePadExitPressMode(int port, int slot);
int scePadSetVrefParam(int port, int slot, void *data);
int scePadGetPortMax(void);
int scePadGetSlotMax(int port);
int scePadGetModVersion(void);
int scePadSetWarningLevel(int level);
#endif
