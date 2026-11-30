#include "game/script.h"
#include "m2c.h"

/* A script value: type 6 is a float, everything else is used as an int. */
typedef struct { s32 type; union { s32 i; f32 f; } v; } Val;
typedef struct { u8 pad[8]; u32 *pc; } Ctx;

enum { VAL_FLOAT = 6, OP_NONE = 0xFF, TOKEN_OPERATOR = 4, TOKEN_END = 0xFF };

void Script_FetchOperand_2_00165940(void *, Ctx *, u32 *, Val *);
void Script_LoadLocal_1_00165400(Val *, s32, s32);
void Script_StoreLocal_0_00165260(void *, Val *, Ctx *, s32, s32);
void Script_StoreGlobal_0_00165340(void *, Val *, s32, s32);

/* Evaluate `dst = operand (op operand)*` left to right, without precedence.
 * The destination's type picks int or float arithmetic for the whole
 * expression; the destination word's low byte says where the result goes. */
void Script_OpArith_1_00165A30(void *o, Ctx *s) {
    f32 f;
    Val a;
    Val b;
    s32 x;
    s32 isf;
    u8 op;
    u8 cont;
    s32 acc;
    u8 done;
    u32 w;
    u32 c;
    u32 *p;
    u32 k;

    op = OP_NONE;
    cont = 1;
    s->pc++;
    w = s->pc[0];
    x = s->pc[1];
    acc = 0;
    Script_FetchOperand_2_00165940(o, s, s->pc, &a);
    done = 0;
    s->pc += 2;
    isf = a.type == VAL_FLOAT;
    do {
        if (done == 0) {
            /* an operand: apply the pending operator */
            Script_FetchOperand_2_00165940(o, s, s->pc, &b);
            s->pc += 2;
            if (!isf) {
                switch (op) {
                case OP_NONE: acc = b.v.i; break;
                case 0: acc += b.v.i; break;
                case 1: acc -= b.v.i; break;
                case 2: acc *= b.v.i; break;
                case 3: acc /= b.v.i; break;
                case 4: acc %= b.v.i; break;
                case 5: acc <<= b.v.i; break;
                case 6: acc >>= b.v.i; break;
                case 7: acc &= b.v.i; break;
                case 8: acc |= b.v.i; break;
                }
            } else {
                switch (op) {
                case OP_NONE: f = b.v.f; break;
                case 0: f += b.v.f; break;
                case 1: f -= b.v.f; break;
                case 2: f *= b.v.f; break;
                case 3: f /= b.v.f; break;
                }
            }
            op = OP_NONE;
        } else {
            /* an operator, or the end of the expression */
            p = s->pc;
            c = *p;
            switch (c & 0xFF) {
            case TOKEN_END:
                s->pc = p + 1;
                cont = 0;
                break;
            case TOKEN_OPERATOR:
                op = c >> 8;
                s->pc = p + 1;
                break;
            }
        }
        done = !done;
    } while (cont);
    /* `isf == 0`, not `!isf`: retail keeps the int arm as an empty block */
    a.v.i = (isf == 0) ? acc : *(s32 *)&f;
    k = (w & ~0xFF) >> 8;
    switch (w & 0xFF) {
    case 1: Script_LoadLocal_1_00165400(&a, k, x); break;
    case 2: Script_StoreLocal_0_00165260(o, &a, s, k, x); break;
    case 3: Script_StoreGlobal_0_00165340(o, &a, k, x); break;
    }
}
