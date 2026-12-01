#ifndef SCE_LIBC_CTYPE_H
#define SCE_LIBC_CTYPE_H
#define _U 01
#define _L 02
#define _N 04
#define _S 010
#define _P 020
#define _C 040
#define _X 0100
#define _B 0200

extern const char _ctype_[];

#define isspace(c) ((_ctype_ + 1)[(int)(c)] & _S)
#define isupper(c) ((_ctype_ + 1)[(int)(c)] & _U)
#define islower(c) ((_ctype_ + 1)[(int)(c)] & _L)
#define toupper(c)                              \
    ({                                          \
        int __x = (c);                          \
        islower(__x) ? (__x - 'a' + 'A') : __x; \
    })
#define tolower(c)                              \
    ({                                          \
        int __x = (c);                          \
        isupper(__x) ? (__x - 'A' + 'a') : __x; \
    })
#endif /* SCE_LIBC_CTYPE_H */
