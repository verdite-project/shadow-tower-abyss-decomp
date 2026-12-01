#ifndef LIBMC_H
#define LIBMC_H

typedef struct {
    unsigned char Resv2;
    unsigned char Sec;
    unsigned char Min;
    unsigned char Hour;
    unsigned char Day;
    unsigned char Month;
    unsigned short Year;
} sceMcStDateTime;

typedef struct {
    sceMcStDateTime _Create;
    sceMcStDateTime _Modify;
    unsigned int FileSizeByte;
    unsigned short AttrFile;
    unsigned short Reserve1;
    unsigned int Reserve2;
    unsigned int PdaAplNo;
    unsigned char EntryName[32];
} sceMcTblGetDir;

int sceMcInit(void);
int sceMcEnd(void);
int sceMcChangeThreadPriority(int level);
int sceMcGetSlotMax(int port);
int sceMcOpen(int port, int slot, char *name, int mode);
int sceMcMkdir(int port, int slot, char *name);
int sceMcClose(int fd);
int sceMcSeek(int fd, int offset, int mode);
int sceMcRead(int fd, void *buff, int size);
int sceMcWrite(int fd, void *buff, int size);
int sceMcSync(int mode, int *cmd, int *result);
int sceMcGetInfo(int port, int slot, int *type, int *free, int *format);
int sceMcGetDir(int port, int slot, char *name, int mode, int maxent, sceMcTblGetDir *table);
int sceMcChdir(int port, int slot, char *newDir, char *currentDir);
int sceMcFormat(int port, int slot);
int sceMcDelete(int port, int slot, char *name);
int sceMcFlush(int fd);
int sceMcSetFileInfo(int port, int slot, char *name, void *info, int valid);
int sceMcRename(int port, int slot, char *oldname, char *newname);
int sceMcUnformat(int port, int slot);
int sceMcGetEntSpace(int port, int slot, char *path);
#endif
