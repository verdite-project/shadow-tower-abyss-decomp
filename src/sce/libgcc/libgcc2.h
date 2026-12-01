#ifndef SCE_LIBGCC_LIBGCC2_H
#define SCE_LIBGCC_LIBGCC2_H

typedef int SItype;
typedef unsigned int USItype;
typedef long long DItype;
typedef unsigned long long UDItype;
typedef float SFtype;
typedef double DFtype;

struct DIstruct {
    SItype low, high;
};

typedef union {
    struct DIstruct s;
    DItype ll;
} DIunion;

#define SI_TYPE_SIZE 32
#define __BITS4 (SI_TYPE_SIZE / 4)
#define __ll_B ((USItype)1 << (SI_TYPE_SIZE / 2))
#define __ll_lowpart(t) ((USItype)(t) % __ll_B)
#define __ll_highpart(t) ((USItype)(t) / __ll_B)
#define WORD_SIZE (sizeof(SItype) * 8)
#define HIGH_WORD_COEFF (((UDItype)1) << WORD_SIZE)

typedef void (*func_ptr)(void);

extern func_ptr __CTOR_LIST__[];
extern func_ptr __DTOR_LIST__[];

long long __fixunsdfdi(double a);
void __unpack_d(void *in, void *out);
int __make_dp(int class, int sign, int exp, long long frac);
void __make_fp(int class, int sign, int exp, int frac);
#endif /* SCE_LIBGCC_LIBGCC2_H */
