#include "game/script.h"

s8 *script_local_ptrs[16];
ScriptSlot *script_cur_slot;
ScriptMgr *script_cur_mgr;

static s8 *Script_ResolveOperand(ScriptMgr *mgr, ScriptSlot *slot, ScrVar *var);

void Script_ResetSlot(ScriptSlot *slot) {
    u8 i;
    u32 depth;

    if (slot != 0 && slot->event != 0) {
        depth = slot->depthu;
        for (i = 0; i < depth; i++) {
        }
    }
}

f32 Script_GetResultF32(ScriptMgr *mgr, u8 slot, s32 idx_in) {
    u8 idx = (u8)idx_in;
    ScrVar *vars = mgr->slots[slot].vars;

    return vars[idx].v.f;
}

s8 Script_GetResultS8(ScriptMgr *mgr, u8 slot, s32 idx_in) {
    u8 idx = (u8)idx_in;
    ScrVar *vars = mgr->slots[slot].vars;

    return vars[idx].v.c;
}

s32 Script_GetResultU8(ScriptMgr *mgr, u8 slot, u8 idx) {
    ScrVar *vars = mgr->slots[slot].vars;

    return vars[idx].v.uc;
}

/* stack is the last member, so the size difference is its offset. */
#define SCRIPT_SLOT_STACK_OFF (sizeof(ScriptSlot) - sizeof(((ScriptSlot *)0)->stack))

void Script_SetArgF32(ScriptMgr *mgr, u8 slot, s32 idx_in, f32 value) {
    u8 idx = (u8)idx_in;
    ScrVar *vars = mgr->slots[slot].vars;
    ScrVar *var = &vars[idx];

    var->type = SCR_VAR_F32;
    var->v.f = value;
}

void Script_SetArgS8(ScriptMgr *mgr, u8 slot, s32 idx_in, s32 value_in) {
    u8 idx = (u8)idx_in;
    s8 value = (s8)value_in;
    ScrVar *vars = mgr->slots[slot].vars;
    ScrVar *var = &vars[idx];

    var->type = SCR_VAR_S8;
    var->v.i = value;
}

void Script_SetArgU8(ScriptMgr *mgr, u8 slot, s32 idx_in, u32 value_in) {
    u8 idx = (u8)idx_in;
    u8 value = (u8)value_in;
    ScrVar *vars = mgr->slots[slot].vars;
    ScrVar *var = &vars[idx];

    var->type = SCR_VAR_U8;
    var->v.i = value;
}

void Script_SetArgS16(ScriptMgr *mgr, u8 slot, s32 idx_in, s32 value_in) {
    u8 idx = (u8)idx_in;
    s16 value = (s16)value_in;
    ScrVar *vars = mgr->slots[slot].vars;
    ScrVar *var = &vars[idx];

    var->type = SCR_VAR_S16;
    var->v.i = value;
}

void Script_SetArgU16(ScriptMgr *mgr, u8 slot, s32 idx_in, u16 value) {
    u8 idx = (u8)idx_in;
    ScrVar *vars = mgr->slots[slot].vars;
    ScrVar *var = &vars[idx];

    var->type = SCR_VAR_U16;
    var->v.i = value;
}

void *Script_GetArgPtr(ScriptCmd *cmd, s32 i) {
    return Script_ResolveOperand(script_cur_mgr, script_cur_slot, &cmd->args[i & 0xFF]);
}

static inline s8 *Script_TablePtr(u8 table, s32 off) {
    s8 *ptr = NULL;

    if (table < 0x40) {
        if (table >= 0x20) {
            ptr = script_map_ptrs[table - 0x20] + off;
        } else if (table >= 0x10) {
            ptr = script_enemy_ptrs[table - 0x10] + off;
        } else {
            ptr = script_local_ptrs[table] + off;
        }
    }

    return ptr;
}

static s8 *Script_ResolveOperand(ScriptMgr *mgr, ScriptSlot *slot, ScrVar *var) {
    s32 kind = (u8)var->type;
    s8 *ptr = NULL;

    switch ((s64)kind) {
    case SCR_OPERAND_TABLE_PTR:
        ptr = Script_TablePtr(kind, var->v.i);
        break;
    case SCR_OPERAND_STACK_PTR: {
        s32 off = var->v.i;
        u32 end = ((s32)off + 7) & ~3;

        if ((u32)slot->stack_top < end) {
            slot->stack_top = end;
        }

        ptr = (s8 *)(off + (slot->stack_base + (sptr)slot) + SCRIPT_SLOT_STACK_OFF);
        break;
    }
    case SCR_OPERAND_GLOBAL_PTR: {
        u8 *globals = mgr->globals;

        ptr = (s8 *)&globals[var->v.i];
        break;
    }
    }

    return ptr;
}

void Script_StoreStack(ScriptMgr *mgr, ScrVar *src, ScriptSlot *slot, s32 key, s32 off) {
    u16 type = (key & 0xFFFF00) >> 8;
    u32 end = (off + 7) & ~3;
    ScrVal *dst;

    if ((u32)slot->stack_top < end) {
        slot->stack_top = end;
    }

    dst = (ScrVal *)(off + (slot->stack_base + (sptr)slot) + SCRIPT_SLOT_STACK_OFF);
    switch (type) {
    case SCR_VAR_S8:
        dst->c = src->v.c;
        break;
    case SCR_VAR_U8:
        dst->uc = src->v.uc;
        break;
    case SCR_VAR_S16:
        dst->s = src->v.s;
        break;
    case SCR_VAR_U16:
        dst->us = src->v.us;
        break;
    case SCR_VAR_S32:
        dst->i = src->v.i;
        break;
    case SCR_VAR_U32:
        dst->u = src->v.u;
        break;
    case SCR_VAR_F32:
        dst->f = src->v.f;
        break;
    }
}

void Script_StoreGlobal(ScriptMgr *mgr, ScrVar *src, s32 key, s32 off) {
    u8 *globals = mgr->globals;
    ScrVal *dst = (ScrVal *)&globals[off];

    switch ((u16)((key & 0xFFFF00) >> 8)) {
    case SCR_VAR_S8:
        dst->c = src->v.c;
        break;
    case SCR_VAR_U8:
        dst->uc = src->v.uc;
        break;
    case SCR_VAR_S16:
        dst->s = src->v.s;
        break;
    case SCR_VAR_U16:
        dst->us = src->v.us;
        break;
    case SCR_VAR_S32:
        dst->i = src->v.i;
        break;
    case SCR_VAR_U32:
        dst->u = src->v.u;
        break;
    case SCR_VAR_F32:
        dst->f = src->v.f;
        break;
    }
}

void Script_StoreTable(ScrVar *src, s32 key, s32 off) {
    u16 type;
    ScriptMgr *mgr;
    u32 i;
    ScrVal *dst;
    s32 table;

    dst = 0;
    type = (key & 0xFFFF00) >> 8;
    table = key & 0xFF;
    if (table >= 0x40) {
        mgr = script_cur_mgr;
        if (mgr != 0) {
            for (i = 0; i < mgr->count; i++) {
                if (mgr->slots[i].event != 0) {
                    Script_ResetSlot(&mgr->slots[i]);
                }
            }
        }
    } else if (table >= 0x20) {
        dst = (ScrVal *)(script_map_ptrs[table - 0x20] + off);
    } else if (table >= 0x10) {
        dst = (ScrVal *)(script_enemy_ptrs[table - 0x10] + off);
    } else {
        dst = (ScrVal *)(script_local_ptrs[table] + off);
    }

    switch (type) {
    case SCR_VAR_S8:
        dst->c = src->v.c;
        break;
    case SCR_VAR_U8:
        dst->uc = src->v.uc;
        break;
    case SCR_VAR_S16:
        dst->s = src->v.s;
        break;
    case SCR_VAR_U16:
        dst->us = src->v.us;
        break;
    case SCR_VAR_S32:
        dst->i = src->v.i;
        break;
    case SCR_VAR_U32:
        dst->u = src->v.u;
        break;
    case SCR_VAR_F32:
        dst->f = src->v.f;
        break;
    }
}

void Script_LoadStack(ScriptMgr *mgr, ScrVar *out, ScriptSlot *slot, s32 key, s32 off) {
    u16 type;
    ScrVal *src;
    u32 end;

    type = (key & 0xFFFF00) >> 8;
    end = (off + 7) & ~3;
    if (slot->stack_top < end) {
        slot->stack_top = end;
    }

    src = (ScrVal *)(off + (slot->stack_base + (sptr)slot) + SCRIPT_SLOT_STACK_OFF);
    switch (type) {
    case SCR_VAR_S8:
        out->v.i = src->c;
        break;
    case SCR_VAR_U8:
        out->v.i = src->uc;
        break;
    case SCR_VAR_S16:
        out->v.i = src->s;
        break;
    case SCR_VAR_U16:
        out->v.i = src->us;
        break;
    case SCR_VAR_S32:
        out->v.i = src->i;
        break;
    case SCR_VAR_U32:
        out->v.u = src->u;
        break;
    case SCR_VAR_F32:
        out->v.f = src->f;
        break;
    }

    out->type = type;
}

void Script_LoadGlobal(ScriptMgr *mgr, ScrVar *out, s32 key, s32 off) {
    u16 type;
    ScrVal *src;
    u8 *globals = mgr->globals;

    src = (ScrVal *)&globals[off];
    type = (key & 0xFFFF00) >> 8;
    switch (type) {
    case SCR_VAR_S8:
        out->v.i = src->c;
        break;
    case SCR_VAR_U8:
        out->v.i = src->uc;
        break;
    case SCR_VAR_S16:
        out->v.i = src->s;
        break;
    case SCR_VAR_U16:
        out->v.i = src->us;
        break;
    case SCR_VAR_S32:
        out->v.i = src->i;
        break;
    case SCR_VAR_U32:
        out->v.u = src->u;
        break;
    case SCR_VAR_F32:
        out->v.f = src->f;
        break;
    }

    out->type = type;
}

void Script_LoadTable(ScrVar *out, s32 key, s32 off) {
    u16 type;
    ScriptMgr *mgr;
    u32 i;
    ScrVal *src;
    s32 table;

    src = 0;
    type = (key & 0xFFFF00) >> 8;
    table = key & 0xFF;
    if (table >= 0x40) {
        mgr = script_cur_mgr;
        if (mgr != 0) {
            for (i = 0; i < mgr->count; i++) {
                if (mgr->slots[i].event != 0) {
                    Script_ResetSlot(&mgr->slots[i]);
                }
            }
        }
    } else if (table >= 0x20) {
        src = (ScrVal *)(script_map_ptrs[table - 0x20] + off);
    } else if (table >= 0x10) {
        src = (ScrVal *)(script_enemy_ptrs[table - 0x10] + off);
    } else {
        src = (ScrVal *)(script_local_ptrs[table] + off);
    }

    switch (type) {
    case SCR_VAR_S8:
        out->v.i = src->c;
        break;
    case SCR_VAR_U8:
        out->v.i = src->uc;
        break;
    case SCR_VAR_S16:
        out->v.i = src->s;
        break;
    case SCR_VAR_U16:
        out->v.i = src->us;
        break;
    case SCR_VAR_S32:
        out->v.i = src->i;
        break;
    case SCR_VAR_U32:
        out->v.u = src->u;
        break;
    case SCR_VAR_F32:
        out->v.f = src->f;
        break;
    }

    out->type = type;
}

void Script_FetchOperand(ScriptMgr *mgr, ScriptSlot *slot, u32 *operand, ScrVar *out) {
    u32 word;
    u32 imm_type;
    u32 value;
    u32 key;

    word = operand[0];
    value = operand[1];
    imm_type = (word & 0xFFFF0000) >> 16;
    key = (word & 0xFFFFFF00) >> 8;
    switch (word & 0xFF) {
    case SCR_OPERAND_TABLE:
        Script_LoadTable(out, key, value);
        break;
    case SCR_OPERAND_STACK:
        Script_LoadStack(mgr, out, slot, key, value);
        break;
    case SCR_OPERAND_GLOBAL:
        Script_LoadGlobal(mgr, out, key, value);
        break;
    case SCR_OPERAND_IMMEDIATE:
        out->type = imm_type;
        out->v.u = value;
        break;
    case SCR_OPERAND_TABLE_PTR:
    case SCR_OPERAND_STACK_PTR:
    case SCR_OPERAND_GLOBAL_PTR:
        out->type = word;
        out->v.u = value;
        break;
    }
}
