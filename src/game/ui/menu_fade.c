#include "common.h"

typedef struct {
    s32 idx;
    char p4[0x20];
    f32 t;
    char rest[0x18];
} E;

typedef struct {
    u32 n;
    E *e;
} L;

typedef struct {
    L *l[4];
} G;

G *MenuLayout_Get(s32 i);
void *MenuLayout_GetSub(s32);
void Ui_DrawElem(void *, void *);

void Menu_FadeListA(f32 t) {
    u32 i;
    L *l;
    u8 *b;

    l = MenuLayout_Get(0)->l[3];
    b = MenuLayout_GetSub(0);
    for (i = 0; i < l->n; i++) {
        l->e[i].t = t;
        Ui_DrawElem((void *)(&l->e[i]), (void *)(b + l->e[i].idx * 8));
    }
}

void Menu_FadeListB(f32 t) {
    u32 i;
    L *l;
    u8 *b;

    l = MenuLayout_Get(0)->l[2];
    b = MenuLayout_GetSub(0);
    for (i = 0; i < l->n; i++) {
        l->e[i].t = t;
        Ui_DrawElem((void *)(&l->e[i]), (void *)(b + l->e[i].idx * 8));
    }
}

void Menu_FadeListC(f32 t) {
    u32 i;
    L *l;
    u8 *b;

    l = MenuLayout_Get(0)->l[1];
    b = MenuLayout_GetSub(0);
    for (i = 0; i < l->n; i++) {
        l->e[i].t = t;
        Ui_DrawElem((void *)(&l->e[i]), (void *)(b + l->e[i].idx * 8));
    }
}

void Menu_FadeListD(f32 t) {
    u32 i;
    L *l;
    u8 *b;

    l = MenuLayout_Get(0)->l[0];
    b = MenuLayout_GetSub(0);
    for (i = 0; i < l->n; i++) {
        l->e[i].t = t;
        Ui_DrawElem((void *)(&l->e[i]), (void *)(b + l->e[i].idx * 8));
    }
}
