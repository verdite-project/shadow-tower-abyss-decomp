#ifndef LIBKERNL_INTERNAL_H
#define LIBKERNL_INTERNAL_H

#include <eekernel.h>
#include <sifcmd.h>
#include <sifrpc.h>
#include <sifdev.h>
#include <deci2.h>

extern char __ps2_klibinfo__[];
extern char _kDebugException[];
extern char _kTLBTrap[];
extern int _kEntry3;

void _InitSys(void);
void InitAlarm(void);
int InitThread(void);
void InitOsd(void);
void InitTLBFunctions(void);
int InitTLB(void);
int InitTLB32MB(void);
void topThread(void *arg);
int _ExecPS2(void *entry, void *gp, int argc, char **argv);
void _LoadExecPS2(const char *name, int argc, char **argv);
void _Exit(int status);
void _ExecOSD(int argc, char **argv);
int Deci2Call(int req, void *args);
int _iSuspendThread(void);
int _iWakeupThread(void);
void _kExitTLBHandler(void);
void _kTLBException(void);
void _sceIDC(int start, int end);
void _sceSDC(int start, int end);
void kExpandScratchPad(void);
void kGetTLBEntry(void);
void kProbeTLBEntry(void);
void kPutTLBEntry(void);
void kSetTLBEntry(void);
void kputs(char *s);
void kprintf(char *fmt, ...);
void deci2Putchar(int c);
void sceResetttyinit(void);
void sceTtyHandler(int event, int param, void *opt);
int sceTtyInit(void);
int sceTtyRead(void *buf, int size);
int sceTtyWrite(const char *buf, int len);
void _set_sreg(void *pkt, void *data);
void _change_addr(void *pkt, void *data);
int _sceSifCmdIntrHdlr(int channel);
int _sceSifSendCmd(int cid, int mode, void *pkt, int pktsize, void *src, void *dest, int size);
void _request_end(void *pkt, void *data);
void _request_rdata(void *pkt, void *data);
void _request_bind(void *pkt, void *data);
void _request_call(void *pkt, void *data);
int _sceSifLoadModuleBuffer(void *addr, int arglen, int args, void *ret);
int _sceSifLoadModule(void *name, int arglen, int args, int ret, int rpcno);
int _sceSifLoadElfPart(void *name, int sec, int out, int rpcno);
int _sceCallCode(void *name, int code);
void _sceFsIobSemaMK(void);
void _sceFsSigSema(void);
void *get_iob(unsigned int i);
#endif
