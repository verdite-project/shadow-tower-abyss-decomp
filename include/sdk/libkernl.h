#ifndef SDK_LIBKERNL_H
#define SDK_LIBKERNL_H

#include "types.h"

int sceAddDrv(void *drv);
int sceChdir(void *name);
int sceChstat(unsigned char *name, void *stat, int mask);
int sceClose(unsigned int fd);
int sceDclose(unsigned int fd);
void sceDeci2Close(int s);
void sceDeci2ExLock(int s);
int sceDeci2ExRecv(int s, void *buf, unsigned short len);
void sceDeci2ExReqSend(int s, signed char a1);
int sceDeci2ExSend(int s, void *buf, unsigned short len);
void sceDeci2ExUnLock(int s);
int sceDeci2Open(unsigned short protocol, void *opt, void *handler);
void sceDeci2Poll(int s);
int sceDeci2ReqSend(int s, signed char a1);
int sceDelDrv(void *name);
int sceDevctl(unsigned char *name, int cmd, unsigned char *arg, unsigned int arglen, void *bufp,
        unsigned int buflen);
int sceDopen(void *name);
int sceDread(unsigned int fd, int dbuf);
int sceFormat(unsigned char *dev, unsigned char *blockdev, unsigned char *arg, int arglen);
int sceFsInit(void);
int sceFsReset(void);
void *sceFsSetIntrCallback(void (*func)(void *), void *arg);
int sceGetstat(unsigned char *name, void *stat);
int sceIoctl(unsigned int fd, int request, void *argp);
int sceIoctl2(unsigned int fd, int request, void *argp, unsigned int arglen, void *bufp,
        unsigned int buflen);
int sceLseek(unsigned int fd, int offset, int whence);
long long sceLseek64(int fd, long long offset, int whence);
int sceMkdir(char *name, int mode);
int sceMount(
        unsigned char *fsname, unsigned char *devname, int flag, unsigned char *arg, int arglen);
int sceOpen(unsigned char *name, int flags, ...);
void scePrintf(char *fmt, ...);
int sceRead(int fd, void *buf, int nbyte);
int sceReadlink(unsigned char *name, void *buf, unsigned int len);
int sceRemove(void *name);
int sceRename(unsigned char *oldname, unsigned char *newname);
void sceResetttyinit(void);
int sceRmdir(void *name);
void sceSifAddCmdHandler(int cid, void (*fn)(), void *data);
int sceSifAllocIopHeap(int size);
void *sceSifAllocSysMemory(int type, int size, void *addr);
void sceSifExitCmd(void);
void sceSifExitRpc(void);
int sceSifFreeIopHeap(int addr);
int sceSifFreeSysMemory(int addr);
void *sceSifGetDataTable(void);
int sceSifGetIopAddr(int addr, void *data, int type);
int sceSifGetSreg(int reg);
void sceSifInitCmd(void);
int sceSifInitIopHeap(void);
void sceSifInitRpc(int mode);
int sceSifIsAliveIop(void);
int sceSifLoadElf(void *name, int out);
int sceSifLoadElfPart(void *name, int sec, int out);
int sceSifLoadFileReset(void);
int sceSifLoadIopHeap(char *name, void *addr);
int sceSifLoadModule(void *name, int arglen, int args);
void sceSifLoadModuleBuffer(void *addr, int arglen, int args);
int sceSifLoadStartModule(void *name, int arglen, int args, int ret);
int sceSifLoadStartModuleBuffer(void *addr, int arglen, int args, void *ret);
unsigned int sceSifQueryBlockSize(void *addr);
unsigned int sceSifQueryBlockTopAddress(void *addr);
unsigned int sceSifQueryMaxFreeMemSize(void);
unsigned int sceSifQueryMemSize(void);
unsigned int sceSifQueryTotalFreeMemSize(void);
int sceSifRebootIop(const char *arg);
void sceSifRemoveCmdHandler(int cid);
int sceSifResetIop(char *arg, int mode);
int sceSifSearchModuleByAddress(const void *addr);
int sceSifSearchModuleByName(const char *name);
unsigned int sceSifSendCmd(int cid, void *pkt, int pktsize, void *src, void *dest, int size);
int sceSifSetIopAddr(int addr, void *data, int type);
int sceSifSetSreg(int reg, int val);
int sceSifStopModule(int modid, int arglen, int args, void *ret);
int sceSifSyncIop(void);
int sceSifUnloadModule(int modid);
int sceSymlink(unsigned char *existing, unsigned char *newpath);
int sceSync(unsigned char *name, int flag);
void sceTtyHandler(int event, int param, void *opt);
int sceTtyInit(void);
int sceTtyRead(void *buf, int size);
int sceTtyWrite(const char *buf, int len);
int sceUmount(void *name);
int sceWrite(int fd, void *buf, int nbyte);
#endif
