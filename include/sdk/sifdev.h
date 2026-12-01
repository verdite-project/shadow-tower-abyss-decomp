#ifndef SIFDEV_H
#define SIFDEV_H

int sceOpen(unsigned char *filename, int flag, ...);
int sceClose(unsigned int fd);
int sceRead(int fd, void *buf, int nbyte);
int sceWrite(int fd, void *buf, int nbyte);
int sceLseek(unsigned int fd, int offset, int where);
long long sceLseek64(int fd, long long offset, int where);
int sceIoctl(unsigned int fd, int req, void *arg);
int sceIoctl2(
        unsigned int fd, int req, void *arg, unsigned int arglen, void *bufp, unsigned int buflen);
int sceRemove(void *name);
int sceMkdir(char *name, int mode);
int sceRmdir(void *name);
int sceFormat(unsigned char *path, unsigned char *blkdevname, unsigned char *arg, int arglen);
int sceAddDrv(void *drv);
int sceDelDrv(void *name);
int sceDopen(void *dirname);
int sceDclose(unsigned int fd);
int sceDread(unsigned int fd, int buf);
int sceGetstat(unsigned char *name, void *buf);
int sceChstat(unsigned char *name, void *buf, int cbit);
int sceRename(unsigned char *oldname, unsigned char *newname);
int sceChdir(void *name);
int sceSync(unsigned char *path, int flag);
int sceMount(unsigned char *fsdevname, unsigned char *blkdevname, int flag, unsigned char *arg,
        int arglen);
int sceUmount(void *fsdevname);
int sceDevctl(unsigned char *devname, int cmd, unsigned char *arg, unsigned int arglen, void *bufp,
        unsigned int buflen);
int sceSymlink(unsigned char *existing, unsigned char *newname);
int sceReadlink(unsigned char *path, void *buf, unsigned int bufsize);
int sceFsInit(void);
int sceFsReset(void);
void *sceFsSetIntrCallback(void (*func)(void *), void *arg);
int sceSifLoadFileReset(void);
int sceSifLoadModule(void *filename, int args, int argp);
int sceSifLoadStartModule(void *filename, int args, int argp, int result);
void sceSifLoadModuleBuffer(void *addr, int args, int argp);
int sceSifLoadStartModuleBuffer(void *addr, int args, int argp, void *result);
int sceSifStopModule(int modid, int args, int argp, void *result);
int sceSifUnloadModule(int modid);
int sceSifSearchModuleByName(const char *modulename);
int sceSifSearchModuleByAddress(const void *addr);
int sceSifLoadElf(void *name, int data);
int sceSifLoadElfPart(void *name, int section, int data);
int sceSifGetIopAddr(int addr, void *data, int type);
int sceSifSetIopAddr(int addr, void *data, int type);
int sceSifInitIopHeap(void);
int sceSifAllocIopHeap(int size);
void *sceSifAllocSysMemory(int type, int size, void *addr);
int sceSifFreeIopHeap(int addr);
int sceSifFreeSysMemory(int addr);
int sceSifLoadIopHeap(char *filename, void *addr);
unsigned int sceSifQueryMemSize(void);
unsigned int sceSifQueryMaxFreeMemSize(void);
unsigned int sceSifQueryTotalFreeMemSize(void);
unsigned int sceSifQueryBlockTopAddress(void *addr);
unsigned int sceSifQueryBlockSize(void *addr);
int sceSifResetIop(char *arg, int mode);
int sceSifRebootIop(const char *img);
int sceSifIsAliveIop(void);
int sceSifSyncIop(void);
#endif
