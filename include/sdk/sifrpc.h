#ifndef SIFRPC_H
#define SIFRPC_H

typedef struct {
    unsigned int src;
    unsigned int dest;
    int size;
    union {
        int attr;
    } u;
} sceSifDmaData;

typedef void (*sceSifEndFunc)(void *param);
typedef void *(*sceSifRpcFunc)(int fno, void *buff, int size);

typedef struct {
    void *pkt;
    int pid;
    int sema;
    unsigned int mode;
    unsigned int command;
    unsigned int buff;
    unsigned int cbuff;
    sceSifEndFunc endFunc;
    void *endParam;
    unsigned int serve;
} sceSifRpcClientData;

typedef struct {
    void *pkt;
    int pid;
    int sema;
    unsigned int mode;
    void *src;
    void *dest;
    int size;
} sceSifReceiveData;

typedef struct sceSifServeData {
    unsigned int command;
    sceSifRpcFunc func;
    void *buff;
    int size;
    sceSifRpcFunc cfunc;
    void *cbuff;
    int csize;
    sceSifRpcClientData *client;
    void *paddr;
    unsigned int fno;
    void *receive;
    int rsize;
    int rmode;
    unsigned int rid;
    struct sceSifServeData *link;
    struct sceSifServeData *next;
    struct sceSifQueueData *base;
} sceSifServeData;

typedef struct sceSifQueueData {
    int key;
    int active;
    struct sceSifServeData *link;
    struct sceSifServeData *start;
    struct sceSifServeData *end;
    struct sceSifQueueData *next;
} sceSifQueueData;

unsigned int sceSifSetDma(sceSifDmaData *sdd, int len);
unsigned int isceSifSetDma(sceSifDmaData *sdd, int len);
int sceSifDmaStat(unsigned int id);
void sceSifSetDChain(void);
void sceSifStopDma(void);
void sceSifWriteBackDCache(void *ptr, int size);
unsigned int sceSifGetReg(unsigned int reg);
unsigned int sceSifSetReg(int reg, int val);
void sceSifInitRpc(int mode);
void sceSifExitRpc(void);
int sceSifGetOtherData(sceSifReceiveData *rd, void *src, void *dest, int size, int mode);
int sceSifBindRpc(sceSifRpcClientData *cd, unsigned int request, int mode);
int sceSifCallRpc(sceSifRpcClientData *cd, unsigned int rpc_number, unsigned int mode,
        void *sendbuf, int ssize, void *recvbuf, int rsize, sceSifEndFunc end_func,
        void *end_param);
int sceSifCheckStatRpc(sceSifRpcClientData *cd);
void sceSifSetRpcQueue(sceSifQueueData *qd, int key);
void sceSifRegisterRpc(sceSifServeData *sd, unsigned int request, sceSifRpcFunc func, void *buff,
        sceSifRpcFunc cfunc, void *cbuff, sceSifQueueData *qd);
sceSifServeData *sceSifRemoveRpc(sceSifServeData *sd, sceSifQueueData *qd);
sceSifQueueData *sceSifRemoveRpcQueue(sceSifQueueData *qd);
sceSifServeData *sceSifGetNextRequest(sceSifQueueData *qd);
void sceSifExecRequest(sceSifServeData *sd);
void sceSifRpcLoop(sceSifQueueData *qd);
#endif
