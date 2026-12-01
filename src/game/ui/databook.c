#include "m2c.h"
#include "game/ui.h"
#include "game/math.h"
#include "game/data.h"
#include "game/core.h"

extern u8 equip_draw_bss_00496B60[0x1000];

typedef struct {
    s32 id;
    s32 off;
} Word2C;

typedef struct {
    s32 x0;
    u32 n;
    u8 pad8[8];
    Word2C e[1];
} Pack1952B0;

typedef UiArg Arg;

typedef struct {
    s32 x0;
    u32 n;
    s32 x8;
    s32 xC;
    Word3B e[1];
} Tbl;

typedef struct {
    char p0[4];
    u32 n;
    char p8[8];
    E_DbChar_Find e[1];
} T_DbChar_Find;

typedef struct {
    s32 id;
    s32 x4;
    s32 off;
} Ent_DbChar_FindEntry;

typedef struct {
    s32 x0;
    u32 n;
    s32 x8;
    s32 xC;
    Ent_DbChar_FindEntry e[1];
} Hdr;

typedef struct {
    s16 v;
    s16 id;
} E_DbMap_GetKillRate;

typedef struct {
    char p0[4];
    u32 n;
    char p8[8];
    Word2C e[1];
} T_Msg_GetText;

typedef struct {
    s16 n;
    s8 v[14];
} E_ItemSort_GetEntry;

extern Tbl *databook_sbss_0020215C;
extern u32 sound_sbss_002022B8;
extern E_ItemSort_GetEntry *databook_sbss_0020217C;
extern Pack1952B0 **databook_sbss_00202180;
extern T_DbChar_Find **databook_sbss_00202168;
extern E_DbMap_GetKillRate **databook_sbss_0020216C;

void Databook_Update(Rec10c *arg0);
void DbCharProc_Layout(s32 i, f32 *a1, f32 *a2);
void Menu_DrawFrame(f32, s32, s32, s32);
void Text_Draw(f32, s32, f32, f32, u32, u32);
s32 UiAnim_SetTarget(f32, s32, s32);
void Snd_PlaySe(s32, u8);
void Arc_LoadFile(s8 *, s8 *, void *, void *);

/* .data */
/* .rodata */
const s8 databook_rodata_001FD268[0x8] = { 0, 0, 0, 0, 0, 0, 0, 0 };

u8 databook_data_001F2E00[0x40] = { 0, 0, 0x40, 0xc0, 0xa6, 0xf, 0, 0, 0, 0, 0, 0xc0, 0xa5, 0xf, 0,
    0, 0, 0, 0x80, 0xbf, 0xa4, 0xf, 0, 0, 0, 0, 0, 0, 0xa3, 0xf, 0, 0, 0, 0, 0x80, 0x3f, 0xa2, 0xf,
    0, 0, 0, 0, 0, 0x40, 0xa1, 0xf, 0, 0, 0, 0, 0x40, 0x40, 0xa0, 0xf, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0 };

Qword2 databook_data_001F2E40 = { .w = { 0, 5, 0, (u32)databook_data_001F2E00, 7, 0xc0400000, 0,
                                          0 } };

s32 databook_data_001F2E60[0x4] = { 0, 1, 2, 0 };
Pack1952B0 **databook_sbss_00202180;
E_ItemSort_GetEntry *databook_sbss_0020217C;
s32 *databook_sbss_00202178;
s16 *databook_sbss_00202174;
s32 *databook_sbss_00202170;
E_DbMap_GetKillRate **databook_sbss_0020216C;
T_DbChar_Find **databook_sbss_00202168;
s32 *databook_sbss_00202164;
s32 *databook_sbss_00202160;
Tbl *databook_sbss_0020215C;
s8 *volatile databook_sbss_00202158;
s32 databook_sbss_00202154;

static inline s8 *find(s32 id) {
    u32 i;
    Word2C *e;
    Pack1952B0 *p;

    p = *databook_sbss_00202180;
    if (p == NULL) {
        return NULL;
    }
    for (e = p->e, i = 0; i < p->n; i++, e++) {
        if (e->id == id) {
            return (s8 *)p + e->off;
        }
    }
    return NULL;
}

void Databook_Draw(Obj1952B0 *o) {
    Word1b col;

    Menu_SetFlags(4);
    if (o->x8 == 0x18) {
        databook_sdata_00201D30 = Approachf(databook_sdata_00201D30, -0.02f, 3.5f);
    } else {
        databook_sdata_00201D30 = Approachf(databook_sdata_00201D30, -2.99f, 3.5f);
    }
    if (!(databook_sdata_00201D30 <= -2.99f)) {
        col.w = 0x80FFFFFF;
        if (databook_sbss_00202154 >= 0) {
            Text_Draw(
                    622.0f, (s32)find(databook_sbss_00202154 + 0x1E), 17.0f, 1.0f, 2, *(u32 *)&col);
        }
        UiAnim_UpdateAll();
    }
    Menu_DrawFrame(databook_sdata_00201D30, 1, 3, databook_sbss_00202154);
}

void Databook_UpdateWrap(s32 arg0) {
    Databook_Update((void *)arg0);
}

s32 D_001F2E70[0x4] = { (s32) "MAP", (s32) "CREATURE", (s32) "ITEM" };

s32 Databook_GetTab(s32 i) {
    if (i < 0 || i > 3) {
        return 0;
    }
    return D_001F2E70[i];
}

static inline Tbl *get_Databook_Update(void) {
    if (databook_sbss_0020215C != NULL) {
        return (Tbl *)databook_sbss_0020215C->x0;
    }
    return 0;
}

static inline s8 *find1_Databook_Update(Tbl *t, s32 id) {
    Word3B *e;
    u32 i;

    if (t == 0) {
        return (s8 *)databook_rodata_001FD268;
    }
    e = t->e;
    for (i = 0; i < t->n; i++, e++) {
        if (e->id == id) {
            return (s8 *)t + e->o1;
        }
    }
    return (s8 *)databook_rodata_001FD268;
}

static inline s8 *find2_Databook_Update(Tbl *t, s32 id) {
    Word3B *e;
    u32 i;

    if (t == 0) {
        return (s8 *)databook_rodata_001FD268;
    }
    e = t->e;
    for (i = 0; i < t->n; i++, e++) {
        if (e->id == id) {
            return (s8 *)t + e->o2;
        }
    }
    return (s8 *)databook_rodata_001FD268;
}

void Databook_Update(Rec10c *arg0) {
    Qword2 q;
    Arg a;
    s32 n;
    s32 k;
    Tbl *t;
    u32 id;

    if (arg0->x0 == 0x19) {
        id = sound_sbss_002022B8 / 10;
        t = get_Databook_Update();
        if (t != 0) {
            databook_sdata_00201D28 = find1_Databook_Update(t, id);
            databook_sdata_00201D2C = find2_Databook_Update(t, id);
            databook_sbss_00202154 = 0;
            q = databook_data_001F2E40;
            a.p = (s32)databook_data_001F2E60;
            a.n = 3;
            a.fn = Databook_GetTab;
            a.f = -3.0f;
            a.cb = DbCharProc_Layout;
            a.a = 0;
            a.b = 0;
            UiAnim_SetColor(3, &q, &a);
            UiAnim_SetVisible(3, 1, 1);
            UiAnim_SetTarget(databook_sbss_00202154, 3, 1);
        }
    }
    if (arg0->x0 == 0x16) {
        n = databook_sbss_00202154;
        k = n;
        if (arg0->x4 & 0x2000) {
            UiAnim_SetVisible(3, 0, 1);
            arg0->x4 &= ~0x2000;
            arg0->x8 = databook_sdata_00201D20[n];
            arg0->x4 = 0;
            arg0->x0 = 0x1F;
            Snd_PlaySe(0x69, arg0->xE);
        } else if (arg0->x4 & 0x4000) {
            UiAnim_SetVisible(3, 0, 1);
            arg0->x8 = 0x14;
            arg0->x4 = 0;
            arg0->x0 = 0x1F;
            Snd_PlaySe(0x69, arg0->xE);
        } else {
            if (arg0->x4 & 0x10) {
                k = n - 1;
            } else if (arg0->x4 & 0x40) {
                k = n + 1;
            }
            k = (k + 3) % 3;
            if (UiAnim_SetTarget(n, 3, 0)) {
                if (k != databook_sbss_00202154) {
                    Snd_PlaySe(0x66, arg0->xE);
                }
                databook_sbss_00202154 = k;
            }
        }
    }
}

E_DbChar_Find *DbChar_Find(s32 id) {
    T_DbChar_Find *t;
    E_DbChar_Find *e;
    u32 i;

    if (!databook_sbss_00202168) {
        return NULL;
    }
    t = *databook_sbss_00202168;
    e = t->e;
    for (i = 0; i < t->n; i++, e++) {
        if (e->id == id) {
            return e;
        }
    }
    return NULL;
}

s8 *DbTable_FindA(s32 t_in, s32 id) {
    Tbl *t = (Tbl *)t_in;
    Word3B *e;
    u32 i;

    if (t == 0) {
        return (s8 *)databook_rodata_001FD268;
    }
    e = t->e;
    for (i = 0; i < t->n; i++, e++) {
        if (e->id == id) {
            return (s8 *)t + e->o2;
        }
    }
    return (s8 *)databook_rodata_001FD268;
}

s8 *DbTable_FindB(void *t_in, s32 id) {
    Tbl *t = (Tbl *)t_in;
    Word3B *e;
    u32 i;

    if (t == 0) {
        return (s8 *)databook_rodata_001FD268;
    }
    e = t->e;
    for (i = 0; i < t->n; i++, e++) {
        if (e->id == id) {
            return (s8 *)t + e->o1;
        }
    }
    return (s8 *)databook_rodata_001FD268;
}

s32 DbItem_GetCount(void) {
    if (databook_sbss_00202160 != NULL) {
        return *databook_sbss_00202160;
    }
    return 0;
}

s32 DbChar_GetCount(void) {
    if (databook_sbss_00202164 != NULL) {
        return *databook_sbss_00202164;
    }
    return 0;
}

s32 DbMap_GetCount(void) {
    if (((s32 *)databook_sbss_0020215C) != NULL) {
        return *((s32 *)databook_sbss_0020215C);
    }
    return 0;
}

static inline s32 get_DbChar_FindEntry(void) {
    if (databook_sbss_00202164 != NULL) {
        return *databook_sbss_00202164;
    }
    return 0;
}

s32 *DbChar_FindEntry(s32 id) {
    Hdr *h = (Hdr *)get_DbChar_FindEntry();
    Ent_DbChar_FindEntry *e;
    u32 i;

    if (h == NULL) {
        return databook_rodata_001FD268;
    }
    e = h->e;
    for (i = 0; i < h->n; i++, e++) {
        if (e->id == id) {
            return (s32 *)((u8 *)h + e->off);
        }
    }
    return databook_rodata_001FD268;
}

static inline Tbl *get_DbChar_GetName(void) {
    if (((Tbl **)databook_sbss_00202164) != NULL) {
        return *((Tbl **)databook_sbss_00202164);
    }
    return 0;
}

static inline s8 *find1_DbChar_GetName(Tbl *t, s32 id) {
    Word3B *e;
    u32 i;

    if (t == 0) {
        return (s8 *)databook_rodata_001FD268;
    }
    e = t->e;
    for (i = 0; i < t->n; i++, e++) {
        if (e->id == id) {
            return (s8 *)t + e->o1;
        }
    }
    return (s8 *)databook_rodata_001FD268;
}

char *DbChar_GetName(s32 id) {
    return find1_DbChar_GetName(get_DbChar_GetName(), id);
}

s32 DbMap_GetKillRate(s32 id) {
    s32 i;
    E_DbMap_GetKillRate *base = *databook_sbss_0020216C;
    E_DbMap_GetKillRate *e = base;

    for (i = 0; i < 24; i++, e++) {
        if (id == e->id) {
            return base[i].v;
        }
    }
    return -1;
}

static inline Tbl *get_DbMap_GetName(void) {
    if (databook_sbss_0020215C != NULL) {
        return (Tbl *)databook_sbss_0020215C->x0;
    }
    return 0;
}

static inline s8 *find2_DbMap_GetName(Tbl *t, s32 id) {
    Word3B *e;
    u32 i;

    if (t == 0) {
        return (s8 *)databook_rodata_001FD268;
    }
    e = t->e;
    for (i = 0; i < t->n; i++, e++) {
        if (e->id == id) {
            return (s8 *)t + e->o2;
        }
    }
    return (s8 *)databook_rodata_001FD268;
}

s8 *DbMap_GetName(s32 id) {
    return find2_DbMap_GetName(get_DbMap_GetName(), id);
}

static inline Tbl *get_DbMap_GetLocationName(void) {
    if (databook_sbss_0020215C != NULL) {
        return (Tbl *)databook_sbss_0020215C->x0;
    }
    return 0;
}

static inline s8 *find1_DbMap_GetLocationName(Tbl *t, s32 id) {
    Word3B *e;
    u32 i;

    if (t == 0) {
        return (s8 *)databook_rodata_001FD268;
    }
    e = t->e;
    for (i = 0; i < t->n; i++, e++) {
        if (e->id == id) {
            return (s8 *)t + e->o1;
        }
    }
    return (s8 *)databook_rodata_001FD268;
}

char *DbMap_GetLocationName(s32 id) {
    return find1_DbMap_GetLocationName(get_DbMap_GetLocationName(), id);
}

void *Msg_GetText(int id_in) {
    s32 id = (s32)id_in;
    u32 i;
    Word2C *e;
    T_Msg_GetText *t = *databook_sbss_00202180;

    if (!t) {
        return NULL;
    }
    e = t->e;
    for (i = 0; i < t->n; i++, e++) {
        if (e->id == id) {
            return (u8 *)t + e->off;
        }
    }
    return NULL;
}

s32 ItemSort_GetEntry(s32 i, s32 *p) {
    s32 k = *p;

    if (k < 0) {
        k = databook_sbss_0020217C[i].n - 1;
    }
    if (k > databook_sbss_0020217C[i].n - 1) {
        k = 0;
    }
    *p = k;
    return databook_sbss_0020217C[i].v[k];
}

s32 ItemSort_GetCount(s32 i) {
    return databook_sbss_00202174[i];
}

void Databook_LoadRes(s8 *arg0) {
    u32 sp1C;

    databook_sbss_00202158 = arg0;
    if (databook_sbss_0020215C == NULL) {
        Arc_LoadFile((s8 *)File_HashName((s8 *)("menu/dbmap.txm")), databook_sbss_00202158,
                &databook_sbss_0020215C, &sp1C);
    }
    if (databook_sbss_00202164 == NULL) {
        Arc_LoadFile((s8 *)File_HashName((s8 *)("menu/dbchar.txm")), databook_sbss_00202158,
                &databook_sbss_00202164, &sp1C);
    }
    if (databook_sbss_00202160 == NULL) {
        Arc_LoadFile((s8 *)File_HashName((s8 *)("menu/dbitem.txm")), databook_sbss_00202158,
                &databook_sbss_00202160, &sp1C);
    }
    if (databook_sbss_00202180 == NULL) {
        Arc_LoadFile((s8 *)File_HashName((s8 *)("menu/help.txm")), databook_sbss_00202158,
                &databook_sbss_00202180, &sp1C);
    }
    if (databook_sbss_00202168 == NULL) {
        Arc_LoadFile((s8 *)File_HashName((s8 *)("menu/dbchar.sta")), databook_sbss_00202158,
                &databook_sbss_00202168, &sp1C);
    }
    if (databook_sbss_0020216C == NULL) {
        Arc_LoadFile((s8 *)File_HashName((s8 *)("menu/dbmap.sta")), databook_sbss_00202158,
                &databook_sbss_0020216C, &sp1C);
    }
    if (databook_sbss_00202170 == NULL) {
        Arc_LoadFile((s8 *)File_HashName((s8 *)("menu/itemsort.tbl")), databook_sbss_00202158,
                &databook_sbss_00202170, &sp1C);
        (*(s32 *)&databook_sbss_00202174) = *databook_sbss_00202170;
    }
    if (databook_sbss_00202178 == NULL) {
        Arc_LoadFile((s8 *)File_HashName((s8 *)("menu/itemmenu.tbl")), databook_sbss_00202158,
                &databook_sbss_00202178, &sp1C);
        (*(s32 *)&databook_sbss_0020217C) = *databook_sbss_00202178;
    }
}

void DbCharProc_Layout(s32 i, f32 *a1, f32 *a2) {
    s32 sp;
    f32 f;

    UiAnim_Get(3, &sp);
    if (i >= databook_sbss_00202154 - 3 && i <= databook_sbss_00202154 + 3) {
        f = a2[2] - (f32)i;
        databook_sdata_00201D24[i] = f;
        a1[5] = f;
        return;
    }
    databook_sdata_00201D24[i] = -5.0f;
    a1[5] = -5.0f;
}

/* .rodata */
u8 databook_sdata_00201D20[0x4] = { 0x19, 0x1a, 0x1b, 0 };
f32 *databook_sdata_00201D24 = (f32 *)equip_draw_bss_00496B60;
s8 *databook_sdata_00201D28 = (s8 *)databook_rodata_001FD268;
s8 *databook_sdata_00201D2C = (s8 *)databook_rodata_001FD268;
f32 databook_sdata_00201D30 = -2.99f;
