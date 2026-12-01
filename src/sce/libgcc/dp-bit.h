#ifndef DP_BIT_H
#define DP_BIT_H
#include "libgcc2.h"

#define CLASS_SNAN 0
#define CLASS_QNAN 1
#define CLASS_ZERO 2
#define CLASS_NUMBER 3
#define CLASS_INFINITY 4

#define NO_DENORMALS

/* The double number in unpacked form.  FRAC_NBITS is 64 and NGARDS is 8, so the
   implicit one sits at bit 60 and the fraction is a 64-bit field at 0x10. */
typedef struct {
    unsigned int class;
    int sign;
    int normal_exp;
    int pad;
    /* libgcc's fp_number_type keeps the fraction in a union of the 64-bit
       value and its two 32-bit halves (public GCC fp-bit.c). */
    union {
        unsigned long long ll;
        unsigned int l[2];
    } fraction;
} fp_number_type_d;

static __inline__ int isnan_d(fp_number_type_d *x) {
    return x->class == CLASS_SNAN || x->class == CLASS_QNAN;
}

static __inline__ int isinf_d(fp_number_type_d *x) {
    return x->class == CLASS_INFINITY;
}

static __inline__ int iszero_d(fp_number_type_d *x) {
    return x->class == CLASS_ZERO;
}

extern const fp_number_type_d __thenan_df;

static __inline__ fp_number_type_d *nan_d(void) {
    return (fp_number_type_d *)&__thenan_df;
}

typedef union {
    struct {
        unsigned long long fraction : 52;
        unsigned int exp : 11;
        unsigned int sign : 1;
    } bits;
    long long value;
} FLO_union_type_d;

long long __pack_d(void *s);
fp_number_type_d *_fpadd_parts(fp_number_type_d *a, fp_number_type_d *b, fp_number_type_d *tmp);
int __fpcmp_parts_d(fp_number_type_d *a, fp_number_type_d *b);
int dpcmp(DFtype arg_a, DFtype arg_b);
#endif
