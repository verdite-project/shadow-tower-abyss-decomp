#ifndef LIBCDVD_H
#define LIBCDVD_H

typedef struct {
    unsigned char trycount;
    unsigned char spindlctrl;
    unsigned char datapattern;
    unsigned char pad;
} sceCdRMode;

typedef struct sceCdlFILE sceCdlFILE;

typedef struct {
    unsigned char stat;
    unsigned char second;
    unsigned char minute;
    unsigned char hour;
    unsigned char pad;
    unsigned char day;
    unsigned char month;
    unsigned char year;
} sceCdCLOCK;

int sceCdInit(int init_mode);
int sceCdInitEeCB(int priority, void *stack, int stack_size);
int sceCdMmode(int media);
int sceCdDiskReady(int mode);
int sceCdNcmdDiskReady(void);
int sceCdSync(int mode);
int sceCdSyncS(int mode);
int sceCdGetError(void);
int sceCdCallback(int func);
int sceCdPOffCallback(int func, int arg);
int sceCdSearchFile(sceCdlFILE *fp, const char *name);
int sceCdLayerSearchFile(sceCdlFILE *fp, const char *name, int layer);
int sceCdRead(int lsn, int sectors, void *buf, sceCdRMode *mode);
int sceCdReadClock(sceCdCLOCK *rtc);
void sceCdDelayThread(unsigned short ticks);
int sceCdStInit(int bufmax, int bankmax, void *buf);
int sceCdStStart(int lsn, sceCdRMode *mode);
int sceCdStSeekF(int lsn);
int sceCdStSeek(int lsn);
int sceCdStStop(void);
int sceCdStRead(int sectors, void *buf, int mode, int *err);
int sceCdStPause(void);
int sceCdStResume(void);
int sceCdStStat(void);
int sceCdStream(int lsn, int sectors, void *buf, int cmd, sceCdRMode *mode);
#endif
