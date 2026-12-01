#include "m2c.h"
#include "game/script.h"

typedef struct {
    f32 v;
    char pad[8 - sizeof(f32)];
} E_Script_GetResultF32;

typedef struct {
    char pad[0x370];
    E_Script_GetResultF32 e[1][75];
} Obj_Script_GetResultF32;

typedef struct {
    s8 v;
    char pad[8 - sizeof(s8)];
} E_Script_GetResultS8;

typedef struct {
    char pad[0x370];
    E_Script_GetResultS8 e[1][75];
} Obj_Script_GetResultS8;

typedef struct {
    u8 v;
    char pad[8 - sizeof(u8)];
} E_Script_GetResultU8;

typedef struct {
    char pad[0x370];
    E_Script_GetResultU8 e[1][75];
} Obj_Script_GetResultU8;

typedef struct {
    s32 a;
    f32 b;
} E_Script_SetArgF32;

typedef struct {
    char pad[0x36C];
    E_Script_SetArgF32 e[1][75];
} Obj_Script_SetArgF32;

typedef struct {
    u8 pad[0x258];
} S_Script_SetArgU8;

typedef struct {
    u8 type;
    u8 pad[3];
    s32 val;
} Ent;

typedef ScrVal Val;

extern s32 script_event_sbss_00201FA4;
extern ScriptSlot *enemy_script_sbss_00201FA8;
extern s8 *script_data_001F1C50[];

s8 *D_001F2300[0x10] = { (s8 *)ScrCmd_NopE, (s8 *)ScrCmd_NopE, (s8 *)ScrCmd_NopE, (s8 *)ScrCmd_NopE,
    (s8 *)ScrCmd_NopE, (s8 *)ScrCmd_NopE, (s8 *)ScrCmd_NopE, (s8 *)ScrCmd_NopE, (s8 *)ScrCmd_NopE,
    (s8 *)ScrCmd_NopE, (s8 *)ScrCmd_NopE, (s8 *)ScrCmd_NopE, (s8 *)ScrCmd_NopE, (s8 *)ScrCmd_NopE,
    (s8 *)ScrCmd_NopE, (s8 *)ScrCmd_NopE };

/* .bss, from the top down (CodeWarrior writes it in reverse) */
s8 *D_0033F500[0x10];
ScriptSlot *enemy_script_sbss_00201FA8;
s32 script_event_sbss_00201FA4;

s8 *Script_ResolveOperand(s32 arg0, ScriptSlot *arg1, Ent *arg2);

void Script_ResetSlot(ScriptSlot *a) {
    u8 i;
    u32 n;

    if (a != 0 && a->event != 0) {
        n = a->depthu;
        for (i = 0; i < n; i++) {
        }
    }
}

f32 Script_GetResultF32(void *o_in, u8 i, s32 j_in) {
    Obj_Script_GetResultF32 *o = (Obj_Script_GetResultF32 *)o_in;
    u8 j = (u8)j_in;
    E_Script_GetResultF32 *row = o->e[i];

    return row[j].v;
}

s8 Script_GetResultS8(void *o_in, u8 i, s32 j_in) {
    Obj_Script_GetResultS8 *o = (Obj_Script_GetResultS8 *)o_in;
    u8 j = (u8)j_in;
    E_Script_GetResultS8 *row = o->e[i];

    return row[j].v;
}

u8 Script_GetResultU8(Obj_Script_GetResultU8 *o, u8 i, u8 j) {
    E_Script_GetResultU8 *row = o->e[i];

    return row[j].v;
}

void Script_SetArgF32(void *o_in, u8 i, s32 j_in, f32 f) {
    Obj_Script_SetArgF32 *o = (Obj_Script_SetArgF32 *)o_in;
    u8 j = (u8)j_in;
    E_Script_SetArgF32 *row = o->e[i];
    E_Script_SetArgF32 *p = &row[j];

    p->a = 6;
    p->b = f;
}

void Script_SetArgS8(void *a0_in, u8 a1, s32 a2_in, s32 a3_in) {
    u8 *a0 = (u8 *)a0_in;
    u8 a2 = (u8)a2_in;
    s8 a3 = (s8)a3_in;
    Word2B *p = (Word2B *)(a0 + 0x36C + a1 * 0x258) + a2;

    p->a = 0;
    p->b = a3;
}

void Script_SetArgU8(void *p_in, u8 i, s32 j_in, u32 v_in) {
    u8 *p = (u8 *)p_in;
    u8 j = (u8)j_in;
    u8 v = (u8)v_in;
    Rec8 *e = &((Rec8 *)((u8 *)&((S_Script_SetArgU8 *)p)[i] + 0x36C))[j];

    e->a = 1;
    e->b = v;
}

void Script_SetArgS16(void *a0_in, u8 a1, s32 a2_in, s32 a3_in) {
    u8 *a0 = (u8 *)a0_in;
    u8 a2 = (u8)a2_in;
    s16 a3 = (s16)a3_in;
    u8 *e = (u8 *)(a2 * 8 + (s32)(a0 + a1 * 0x258));

    *(s32 *)(e + 0x36C) = 2;
    *(s32 *)(e + 0x370) = a3;
}

void Script_SetArgU16(void *o_in, u8 i, s32 j_in, u16 v) {
    u8 *o = (u8 *)o_in;
    u8 j = (u8)j_in;
    u8 *p = (u8 *)(j * 8 + (s32)(o + i * 0x258));

    *(s32 *)(p + 0x36C) = 3;
    *(s32 *)(p + 0x370) = v;
}

void Script_GetArgPtr(s32 arg0, s32 arg1) {
    Script_ResolveOperand(script_event_sbss_00201FA4, enemy_script_sbss_00201FA8,
            (void *)(arg0 + ((arg1 & 0xFF) * 8) + 4));
}

static inline s8 *get(u8 i, s32 v) {
    s8 *r = NULL;

    if (i < 0x40) {
        if (i >= 0x20) {
            r = (s8 *)(D_001F2300[i] + v);
        } else if (i >= 0x10) {
            r = (s8 *)(script_data_001F1C50[i] + v);
        } else {
            r = (s8 *)(D_0033F500[i] + v);
        }
    }
    return r;
}

s8 *Script_ResolveOperand(s32 arg0, ScriptSlot *arg1, Ent *arg2) {
    s32 t = arg2->type;
    s8 *ret = NULL;

    switch ((s64)t) {
    case 0x11:
        ret = get(t, arg2->val);
        break;
    case 0x12: {
        s32 v = arg2->val;
        u32 sz = ((s32)v + 7) & ~3;

        if ((u32)arg1->stackTop < sz) {
            arg1->stackTop = sz;
        }
        ret = (s8 *)(v + (arg1->stackBase + (s32)arg1) + 0x158);
        break;
    }
    case 0x13:
        ret = (s8 *)(arg2->val + arg0 + 0x14);
        break;
    }
    return ret;
}

void Script_StoreLocal(s32 a0, ScrVar *src, ScriptSlot *h, s32 a3, s32 v) {
    u16 t = (a3 & 0xFFFF00) >> 8;
    u32 sz = (v + 7) & ~3;
    Val *d;

    if ((u32)h->stackTop < sz) {
        h->stackTop = sz;
    }
    d = (Val *)(v + (h->stackBase + (s32)h) + 0x158);
    switch (t) {
    case 0:
        d->c = src->v.c;
        break;
    case 1:
        d->uc = src->v.uc;
        break;
    case 2:
        d->s = src->v.s;
        break;
    case 3:
        d->us = src->v.us;
        break;
    case 4:
        d->i = src->v.i;
        break;
    case 5:
        d->u = src->v.u;
        break;
    case 6:
        d->f = src->v.f;
        break;
    }
}

void Script_StoreGlobal(void *a0_in, Rec8c *a1_in, s32 a2, s32 a3) {
    s32 a0 = (s32)a0_in;
    u8 *a1 = (u8 *)a1_in;
    u8 *d = (u8 *)(a3 + a0) + 0x14;

    switch ((u16)((a2 & 0xFFFF00) >> 8)) {
    case 0:
        *(s8 *)d = *(s8 *)(a1 + 4);
        break;
    case 1:
        *(u8 *)d = *(u8 *)(a1 + 4);
        break;
    case 2:
        *(s16 *)d = *(s16 *)(a1 + 4);
        break;
    case 3:
        *(u16 *)d = *(u16 *)(a1 + 4);
        break;
    case 4:
        *(s32 *)d = *(s32 *)(a1 + 4);
        break;
    case 5:
        *(u32 *)d = *(u32 *)(a1 + 4);
        break;
    case 6:
        *(f32 *)d = *(f32 *)(a1 + 4);
        break;
    }
}

void Script_LoadLocal(Rec8c *a0_in, s32 a1, s32 a2) {
    u8 *a0 = (u8 *)a0_in;
    u16 k;
    u8 *p;
    u32 i;
    u8 *dst;
    u8 *q;
    s32 t;

    dst = 0;
    k = (a1 & 0xFFFF00) >> 8;
    t = a1 & 0xFF;
    if (t >= 0x40) {
        p = ((u8 *)script_event_sbss_00201FA4);
        if (p != 0) {
            i = 0;
            if (i < *(u32 *)(p + 4)) {
                q = p;
                do {
                    if (*(u32 *)(q + 0x294) != 0) {
                        Script_ResetSlot(q + 0x294);
                    }
                    q += 0x258;
                    i++;
                } while (i < *(u32 *)(p + 4));
            }
        }
    } else if (t >= 0x20) {
        dst = D_001F2300[t] + a2;
    } else if (t >= 0x10) {
        dst = script_data_001F1C50[t] + a2;
    } else {
        dst = D_0033F500[t] + a2;
    }
    switch (k) {
    case 0:
        *(s8 *)dst = *(s8 *)(a0 + 4);
        break;
    case 1:
        *(u8 *)dst = *(u8 *)(a0 + 4);
        break;
    case 2:
        *(s16 *)dst = *(s16 *)(a0 + 4);
        break;
    case 3:
        *(u16 *)dst = *(u16 *)(a0 + 4);
        break;
    case 4:
        *(s32 *)dst = *(s32 *)(a0 + 4);
        break;
    case 5:
        *(u32 *)dst = *(u32 *)(a0 + 4);
        break;
    case 6:
        *(f32 *)dst = *(f32 *)(a0 + 4);
        break;
    }
}

void Script_LoadStack(void *a0, ScrVar *out, ScriptSlot *h, s32 key, s32 off) {
    u16 type;
    u8 *p;
    u32 end;

    type = (key & 0xFFFF00) >> 8;
    end = (off + 7) & ~3;
    if (h->stackTop < end) {
        h->stackTop = end;
    }
    p = (u8 *)(off + (h->stackBase + (s32)h) + 0x158);
    switch (type) {
    case 0:
        out->v.i = *(s8 *)p;
        break;
    case 1:
        out->v.i = *(u8 *)p;
        break;
    case 2:
        out->v.i = *(s16 *)p;
        break;
    case 3:
        out->v.i = *(u16 *)p;
        break;
    case 4:
        out->v.i = *(s32 *)p;
        break;
    case 5:
        out->v.u = *(u32 *)p;
        break;
    case 6:
        out->v.f = *(f32 *)p;
        break;
    }
    out->type = type;
}

void Script_LoadGlobal(u8 *a0, ScrVar *out, s32 key, s32 off) {
    u16 type;
    u8 *p;

    p = (u8 *)(off + (s32)a0 + 0x14);
    type = (key & 0xFFFF00) >> 8;
    switch (type) {
    case 0:
        out->v.i = *(s8 *)p;
        break;
    case 1:
        out->v.i = *(u8 *)p;
        break;
    case 2:
        out->v.i = *(s16 *)p;
        break;
    case 3:
        out->v.i = *(u16 *)p;
        break;
    case 4:
        out->v.i = *(s32 *)p;
        break;
    case 5:
        out->v.u = *(u32 *)p;
        break;
    case 6:
        out->v.f = *(f32 *)p;
        break;
    }
    out->type = type;
}

void Script_LoadLocalB(u8 *a0, s32 a1, s32 a2) {
    u16 k;
    u8 *p;
    u32 i;
    u8 *src;
    u8 *q;
    s32 t;

    src = 0;
    k = (a1 & 0xFFFF00) >> 8;
    t = a1 & 0xFF;
    if (t >= 0x40) {
        p = ((u8 *)script_event_sbss_00201FA4);
        if (p != 0) {
            i = 0;
            if (i < *(u32 *)(p + 4)) {
                q = p;
                do {
                    if (*(u32 *)(q + 0x294) != 0) {
                        Script_ResetSlot(q + 0x294);
                    }
                    q += 0x258;
                    i++;
                } while (i < *(u32 *)(p + 4));
            }
        }
    } else if (t >= 0x20) {
        src = D_001F2300[t] + a2;
    } else if (t >= 0x10) {
        src = script_data_001F1C50[t] + a2;
    } else {
        src = D_0033F500[t] + a2;
    }
    switch (k) {
    case 0:
        *(s32 *)(a0 + 4) = *(s8 *)src;
        break;
    case 1:
        *(s32 *)(a0 + 4) = *(u8 *)src;
        break;
    case 2:
        *(s32 *)(a0 + 4) = *(s16 *)src;
        break;
    case 3:
        *(s32 *)(a0 + 4) = *(u16 *)src;
        break;
    case 4:
        *(s32 *)(a0 + 4) = *(s32 *)src;
        break;
    case 5:
        *(u32 *)(a0 + 4) = *(u32 *)src;
        break;
    case 6:
        *(f32 *)(a0 + 4) = *(f32 *)src;
        break;
    }
    *(u32 *)a0 = k;
}

void Script_FetchOperand(void *a0, void *a1, void *a2_in, void *a3_in) {
    u32 *a2 = (u32 *)a2_in;
    u32 *a3 = (u32 *)a3_in;
    u32 w;
    u32 hi;
    u32 w1;
    u32 mid;

    w = a2[0];
    w1 = a2[1];
    hi = (w & 0xFFFF0000) >> 16;
    mid = (w & 0xFFFFFF00) >> 8;
    switch (w & 0xFF) {
    case 1:
        Script_LoadLocalB(a3, mid, w1);
        break;
    case 2:
        Script_LoadStack(a0, a3, a1, mid, w1);
        break;
    case 3:
        Script_LoadGlobal(a0, a3, mid, w1);
        break;
    case 0:
        a3[0] = hi;
        a3[1] = w1;
        break;
    case 0x11:
    case 0x12:
    case 0x13:
        a3[0] = w;
        a3[1] = w1;
        break;
    }
}
