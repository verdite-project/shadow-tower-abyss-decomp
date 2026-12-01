#ifndef SIFCMD_H
#define SIFCMD_H

typedef struct {
    unsigned int psize : 8;
    unsigned int dsize : 24;
    void *dest;
    unsigned int cid;
    unsigned int opt;
} sceSifCmdHdr;

typedef struct {
    void (*func)();
    void *data;
} sceSifCmdData;

typedef struct {
    sceSifCmdHdr chdr;
    int newaddr;
} sceSifCmdCSData;

typedef struct {
    sceSifCmdHdr chdr;
    int rno;
    int value;
} sceSifCmdSRData;

typedef struct {
    sceSifCmdHdr chdr;
    int size;
    int mode;
    char arg[80];
} sceSifCmdResetData;

void sceSifInitCmd(void);
void sceSifExitCmd(void);
int sceSifGetSreg(int reg);
int sceSifSetSreg(int reg, int val);
void *sceSifGetDataTable(void);
sceSifCmdData *sceSifSetCmdBuffer(sceSifCmdData *db, int size);
sceSifCmdData *sceSifSetSysCmdBuffer(sceSifCmdData *db, int size);
void sceSifAddCmdHandler(int cid, void (*func)(), void *data);
void sceSifRemoveCmdHandler(int cid);
unsigned int sceSifSendCmd(int cid, void *pkt, int pktsize, void *src, void *dest, int size);
unsigned int isceSifSendCmd(int cid, void *pkt, int pktsize, void *src, void *dest, int size);
#endif
