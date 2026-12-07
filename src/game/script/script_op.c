#include "game/enemy.h"
#include "sdk/string.h"
#include "game/script.h"
#include "game/core.h"

/* A script value: SCR_VAR_F32 is a float, everything else is used as an int. */

enum {
    OP_NONE = 0xFF,
    TOKEN_OPERATOR = 4,
    TOKEN_END = 0xFF
};

/* Script_OpArith's operators, after the token byte's high byte. */
typedef enum ScriptArithOp {
    SCR_ARITH_ADD = 0,
    SCR_ARITH_SUB = 1,
    SCR_ARITH_MUL = 2,
    SCR_ARITH_DIV = 3,
    SCR_ARITH_MOD = 4,
    SCR_ARITH_SHL = 5,
    SCR_ARITH_SHR = 6,
    SCR_ARITH_AND = 7,
    SCR_ARITH_OR = 8
} ScriptArithOp;

/* Script_OpCompare's mode byte: how the per-operand results combine. */
typedef enum ScriptCompareMode {
    SCR_COMPARE_ANY = 0, /* OR the results */
    SCR_COMPARE_ALL = 1 /* AND the results */
} ScriptCompareMode;

/* Script_OpCompare's per-operand comparison operators. */
typedef enum ScriptCompareOp {
    SCR_CMP_EQ = 0,
    SCR_CMP_NE = 1,
    SCR_CMP_GT = 2,
    SCR_CMP_LT = 3,
    SCR_CMP_GE = 4,
    SCR_CMP_LE = 5
} ScriptCompareOp;

/* Evaluate `dst = operand (op operand)*` left to right, without precedence.
 * The destination's type picks int or float arithmetic for the whole
 * expression; the destination word's low byte says where the result goes. */
void Script_OpArith(ScriptMgr *mgr, ScriptSlot *slot) {
    f32 acc_f;
    ScrVar dst;
    ScrVar operand;
    s32 dst_off;
    s32 is_float;
    u8 op;
    u8 cont;
    s32 acc;
    u8 at_operator;
    u32 dst_word;
    u32 token;
    u32 *pc;
    u32 dst_key;

    op = OP_NONE;
    cont = 1;
    slot->pcp++;
    dst_word = slot->pcp[0];
    dst_off = slot->pcp[1];
    acc = 0;
    Script_FetchOperand(mgr, slot, slot->pcp, &dst);
    at_operator = 0;
    slot->pcp += 2;
    is_float = dst.type == SCR_VAR_F32;
    do {
        if (at_operator == 0) {
            /* an operand: apply the pending operator */
            Script_FetchOperand(mgr, slot, slot->pcp, &operand);
            slot->pcp += 2;
            if (!is_float) {
                switch (op) {
                case OP_NONE:
                    acc = operand.v.i;
                    break;
                case SCR_ARITH_ADD:
                    acc += operand.v.i;
                    break;
                case SCR_ARITH_SUB:
                    acc -= operand.v.i;
                    break;
                case SCR_ARITH_MUL:
                    acc *= operand.v.i;
                    break;
                case SCR_ARITH_DIV:
                    acc /= operand.v.i;
                    break;
                case SCR_ARITH_MOD:
                    acc %= operand.v.i;
                    break;
                case SCR_ARITH_SHL:
                    acc <<= operand.v.i;
                    break;
                case SCR_ARITH_SHR:
                    acc >>= operand.v.i;
                    break;
                case SCR_ARITH_AND:
                    acc &= operand.v.i;
                    break;
                case SCR_ARITH_OR:
                    acc |= operand.v.i;
                    break;
                }
            } else {
                switch (op) {
                case OP_NONE:
                    acc_f = operand.v.f;
                    break;
                case SCR_ARITH_ADD:
                    acc_f += operand.v.f;
                    break;
                case SCR_ARITH_SUB:
                    acc_f -= operand.v.f;
                    break;
                case SCR_ARITH_MUL:
                    acc_f *= operand.v.f;
                    break;
                case SCR_ARITH_DIV:
                    acc_f /= operand.v.f;
                    break;
                }
            }

            op = OP_NONE;
        } else {
            /* an operator, or the end of the expression */
            pc = slot->pcp;
            token = *pc;
            switch (token & 0xFF) {
            case TOKEN_END:
                slot->pcp = pc + 1;
                cont = 0;
                break;
            case TOKEN_OPERATOR:
                op = token >> 8;
                slot->pcp = pc + 1;
                break;
            }
        }

        at_operator = !at_operator;
    } while (cont);

    /* `is_float == 0`, not `!is_float`: retail keeps the int arm as an empty block */
    dst.v.i = (is_float == 0) ? acc : *(s32 *)&acc_f;
    dst_key = (dst_word & ~0xFF) >> 8;
    switch (dst_word & 0xFF) {
    case 1:
        Script_StoreTable(&dst, dst_key, dst_off);
        break;
    case 2:
        Script_StoreStack(mgr, &dst, slot, dst_key, dst_off);
        break;
    case 3:
        Script_StoreGlobal(mgr, &dst, dst_key, dst_off);
        break;
    }
}

ScriptOpFn script_cmd_table_100[100];

void Script_OpCompare(ScriptMgr *mgr, ScriptSlot *slot) {
    u8 results[32];
    ScrVar lhs;
    ScrVar rhs;
    u16 i;
    u32 word;
    s32 skip;
    s32 count;
    u8 mode;
    u8 op;
    u8 result;
    f32 lhs_f;
    f32 rhs_f;

    word = *slot->pcp;
    slot->pcp++;
    mode = word & 0xFF;
    skip = *slot->pcp;
    slot->pcp++;
    count = (u8)((word & 0xFF00) >> 8);
    for (i = 0; i < count; i++) {
        Script_FetchOperand(mgr, slot, slot->pcp, &lhs);
        slot->pcp += 2;
        op = *(u8 *)slot->pcp;
        slot->pcp++;
        Script_FetchOperand(mgr, slot, slot->pcp, &rhs);
        slot->pcp += 2;
        if (lhs.type == SCR_VAR_F32 || rhs.type == SCR_VAR_F32) {
            lhs_f = lhs.v.f;
            rhs_f = rhs.v.f;
            switch (op) {
            case SCR_CMP_EQ:
                results[i] = lhs_f == rhs_f;
                break;
            case SCR_CMP_NE:
                results[i] = lhs_f != rhs_f;
                break;
            case SCR_CMP_GT:
                results[i] = lhs_f > rhs_f;
                break;
            case SCR_CMP_LT:
                results[i] = lhs_f < rhs_f;
                break;
            case SCR_CMP_GE:
                results[i] = lhs_f >= rhs_f;
                break;
            case SCR_CMP_LE:
                results[i] = lhs_f <= rhs_f;
                break;
            }
        } else {
            switch (op) {
            case SCR_CMP_EQ:
                results[i] = lhs.v.i == rhs.v.i;
                break;
            case SCR_CMP_NE:
                results[i] = lhs.v.i != rhs.v.i;
                break;
            case SCR_CMP_GT:
                results[i] = lhs.v.i > rhs.v.i;
                break;
            case SCR_CMP_LT:
                results[i] = lhs.v.i < rhs.v.i;
                break;
            case SCR_CMP_GE:
                results[i] = lhs.v.i >= rhs.v.i;
                break;
            case SCR_CMP_LE:
                results[i] = lhs.v.i <= rhs.v.i;
                break;
            }
        }
    }

    if (count == 1) {
        result = results[0];
    } else {
        result = results[0];
        if (mode == SCR_COMPARE_ANY) {
            for (i = 1; i < count; i++) {
                result = result || results[i];
            }
        } else {
            for (i = 1; i < count; i++) {
                result = result && results[i];
            }
        }
    }

    if (!result) {
        slot->pcp += skip;
    }
}

static inline s8 Script_PopFrame(ScriptMgr *mgr, ScriptSlot *slot) {
    if (slot->depth == 0) {
        return -1;
    }

    slot->depth--;
    slot->pc = (sptr)mgr->file->addr + slot->frames[slot->depth].pc;
    slot->label = slot->frames[slot->depth].label;
    slot->stack_base = slot->frames[slot->depth].stack_base;
    slot->stack_top = slot->frames[slot->depth].stack_top;

    return slot->depth;
}

static inline void Script_PushFrame(ScriptMgr *mgr, ScriptSlot *slot) {
    if (slot->depth != 16) {
        slot->frames[slot->depth].pc = slot->pc - (sptr)mgr->file->addr;
        slot->frames[slot->depth].label = slot->label;
        slot->frames[slot->depth].stack_base = slot->stack_base;
        slot->frames[slot->depth].stack_top = slot->stack_top;
        slot->depth++;
        slot->pc = 0;
    }
}

static inline void Script_Jump(ScriptSlot *slot, u16 delta) {
    slot->pc += 4;
    slot->pc += (s16)delta * 4;
}

static inline void Script_FetchArgs(
        ScriptMgr *mgr, ScriptSlot *slot, ScriptCmd *cmd, u16 op, u16 count) {
    u16 i;

    cmd->op = op;
    slot->pc += 4;
    for (i = 0; i < count; i++) {
        Script_FetchOperand(mgr, slot, slot->pcp, &cmd->args[i]);
        slot->pc += 8;
    }

    memset(cmd->x84, 0, sizeof(cmd->x84));
}

s8 Script_Exec(ScriptMgr *mgr, ScriptSlot *slot) {
    s8 result;
    u16 run;
    u32 word;
    u32 op;
    u32 arg;
    sptr pc;
    s32 i;

    run = 1;
    result = 0;
    if (Script_PopFrame(mgr, slot) == -1) {
        result = 0;
        run = 0;
    }

    while (run) {
        pc = slot->pc;
        word = *(u32 *)pc;
        op = (word & 0xFFFF0000) >> 16;
        arg = word & 0xFFFF;
        switch (op) {
        case SCR_OP_LABEL:
            slot->pc += 4;
            break;
        case SCR_OP_RETURN:
            if (Script_PopFrame(mgr, slot) == -1) {
                result = 0;
                run = 0;
            }

            break;
        case SCR_OP_194:
            slot->pc += 4;
            break;
        case SCR_OP_YIELD:
            slot->pc += 4;
            result = 1;
            slot->wait = 0;
            run = 0;
            Script_PushFrame(mgr, slot);
            break;
        case SCR_OP_IF:
            Script_OpCompare(mgr, slot);
            break;
        case SCR_OP_JUMP:
            Script_Jump(slot, arg);
            break;
        case SCR_OP_ARITH:
            Script_OpArith(mgr, slot);
            break;
        case SCR_OP_DATA:
            pc += 8;
            for (i = 0; i < (s32)arg; i++) {
                pc += 4;
            }

            slot->pc = pc;
            break;
        case SCR_OP_WAIT: {
            ScriptCmd cmd;

            Script_FetchArgs(mgr, slot, &cmd, op, arg);
            slot->wait = cmd.args[0].v.i;
            result = 1;
            run = 0;
            Script_PushFrame(mgr, slot);
            break;
        }
        case SCR_OP_CALL: {
            ScriptCmd cmd;

            Script_FetchArgs(mgr, slot, &cmd, op, arg);
            Script_PushFrame(mgr, slot);
            slot->label = Script_FindLabel(mgr, cmd.args[0].v.us);
            if (slot->label == -1) {
                return 0;
            }

            slot->pc = (sptr)mgr->file->addr + slot->label;
            slot->stack_base += slot->stack_top;
            slot->stack_top = 0;
            break;
        }
        case SCR_OP_END:
            result = 0;
            run = 0;
            break;
        default: {
            ScriptCmd cmd;

            Script_FetchArgs(mgr, slot, &cmd, op, arg);
            if (cmd.op != 0 && !(cmd.op & 0x8000)) {
                if (cmd.op >= SCR_CMD_BASE_MAP) {
                    map_cmd_table[cmd.op - SCR_CMD_BASE_MAP](&cmd);
                } else if (cmd.op >= SCR_CMD_BASE_ENEMY) {
                    enemy_cmd_table[cmd.op - SCR_CMD_BASE_ENEMY](&cmd);
                } else if (cmd.op >= SCR_CMD_BASE_100) {
                    script_cmd_table_100[cmd.op - SCR_CMD_BASE_100](&cmd);
                } else {
                    scr_cmd_table[cmd.op](&cmd);
                }
            }

            break;
        }
        }
    }

    return result;
}

enum {
    LABEL_END = 0x7FFE,
    LABEL_CACHE_SIZE = 32
};

/* Step over one command word and its operands. */
static inline u32 *Script_SkipCommand(u32 *p, u32 op, s32 arg) {
    p++;
    switch (op) {
    case SCR_OP_LABEL:
    case SCR_OP_RETURN:
    case SCR_OP_194:
    case SCR_OP_YIELD:
    case SCR_OP_JUMP:
        break;
    case SCR_OP_IF:
        p += (arg >> 8) * 5 + 1;
        break;
    case SCR_OP_ARITH:
        p += arg;
        break;
    case SCR_OP_DATA:
        p += arg + 1;
        break;
    default:
        p += arg * 2;
        break;
    }

    return p;
}

/* Put the label at the front of the cache and return its address. Both
 * exits of the search go through here: retail's registers at the second
 * one are those of an inlined helper, not of code written out twice. */
static inline s32 Script_CacheLabel(ScriptMgr *mgr, u16 key, s32 off) {
    mgr->label_cache[0].key = key;
    mgr->label_cache[0].off = (u32)off >> 2;

    return mgr->start + off;
}

/* The offset of label `key` in the script file, or -1. A script either
 * starts with a table (0xFFFF, count; then one id/offset word per label)
 * or is scanned for its SCR_OP_LABEL commands. */
s32 Script_FindLabel(ScriptMgr *mgr, u16 key) {
    u32 *p;
    u16 i;
    u32 word;
    u16 count;
    u32 off;
    s32 arg;
    u32 op;

    for (i = 0; i < LABEL_CACHE_SIZE; i++) {
        if (mgr->label_cache[i].key == key) {
            off = mgr->label_cache[i].off << 2;
            for (; i > 0; i--) {
                mgr->label_cache[i] = mgr->label_cache[i - 1];
            }

            return Script_CacheLabel(mgr, key, off);
        }
    }

    p = (u32 *)(mgr->file->addr + mgr->start);
    word = *p;
    if ((word & 0xFFFF0000) == 0xFFFF0000) {
        count = word & 0xFFFF;
        p++;
        for (i = 0; i < count; i++) {
            if (key == (p[i] >> 16)) {
                p += count + *(u16 *)&p[i];
                break;
            }
        }

        if (i == count) {
            return -1;
        }
    } else {
        for (;;) {
            word = *p;
            arg = word & 0xFFFF;
            op = (word & 0xFFFF0000) >> 16;
            if (op == SCR_OP_LABEL) {
                if (arg == key) {
                    break;
                }

                if (arg == LABEL_END) {
                    return -1;
                }
            }

            p = Script_SkipCommand(p, op, arg);
        }
    }

    off = (u8 *)p - mgr->file->addr - mgr->start;
    for (i = LABEL_CACHE_SIZE - 1; i > 0; i--) {
        if (mgr->label_cache[i - 1].key) {
            mgr->label_cache[i] = mgr->label_cache[i - 1];
        }
    }

    return Script_CacheLabel(mgr, key, off);
}
