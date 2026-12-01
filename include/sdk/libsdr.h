#ifndef LIBSDR_H
#define LIBSDR_H

int sceSdRemoteInit(void);
int sceSdRemote(int arg, ...);
int sceSdTransToIOP(void *buff, unsigned int sendAddr, unsigned int size, unsigned int isBlock);
void (*sceSdRemoteSetEndFunc(void (*func)(void *)))(void *);
#endif
