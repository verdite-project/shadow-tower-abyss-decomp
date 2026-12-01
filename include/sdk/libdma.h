#ifndef LIBDMA_H
#define LIBDMA_H

typedef struct {
    unsigned char sts;
    unsigned char std;
    unsigned char mfd;
    unsigned char rcyc;
    unsigned short cde;
    unsigned short cpc;
    unsigned short sqwc;
    unsigned short tqwc;
    void *rbadr;
    int rbsize;
} sceDmaEnv;

typedef struct {
    volatile int chcr;
    unsigned int p0[3];
    unsigned int madr;
    unsigned int p1[3];
    int qwc;
    unsigned int p2[3];
    unsigned int tadr;
    unsigned int p3[3];
    unsigned int as0;
    unsigned int p4[3];
    unsigned int as1;
    unsigned int p5[3];
    unsigned int p6[4];
    unsigned int p7[4];
    unsigned int sadr;
    unsigned int p8[3];
} sceDmaChan;

sceDmaChan *sceDmaGetChan(unsigned int id);
int sceDmaReset(int mode);
int sceDmaPutEnv(sceDmaEnv *env);
sceDmaEnv *sceDmaGetEnv(sceDmaEnv *env);
int sceDmaPutStallAddr(unsigned int addr);
void sceDmaSend(sceDmaChan *d, unsigned int addr);
void sceDmaSendN(sceDmaChan *d, unsigned int addr, int size);
void sceDmaSendI(sceDmaChan *d, unsigned int addr, int size);
void sceDmaRecv(sceDmaChan *d);
void sceDmaRecvN(sceDmaChan *d, unsigned int addr, int size);
void sceDmaRecvI(sceDmaChan *d, unsigned int addr, int size);
int sceDmaSync(sceDmaChan *d, int mode, int timeout);
int sceDmaWatch(sceDmaChan *d, unsigned int addr, int mode, int timeout);
int sceDmaPause(sceDmaChan *d);
int sceDmaRestart(sceDmaChan *d, int chcr);
#endif
