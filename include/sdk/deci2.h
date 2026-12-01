#ifndef DECI2_H
#define DECI2_H

int sceDeci2Open(unsigned short protocol, void *opt, void *handler);
void sceDeci2Close(int s);
int sceDeci2ReqSend(int s, signed char dest);
void sceDeci2Poll(int s);
int sceDeci2ExRecv(int s, void *buf, unsigned short len);
int sceDeci2ExSend(int s, void *buf, unsigned short len);
void sceDeci2ExReqSend(int s, signed char dest);
void sceDeci2ExLock(int s);
void sceDeci2ExUnLock(int s);
#endif
