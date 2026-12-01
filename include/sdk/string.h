#ifndef SDK_STRING_H
#define SDK_STRING_H

#include "types.h"

void *memcpy(void *, const void *, u32);
void *memset(void *, s32, u32);
void bzero(void *, s32);
char *strcpy(void *, const void *);
char *strcat(void *, const void *);
s32 strcmp(const void *, const void *);
u32 strlen(const void *);
#endif
