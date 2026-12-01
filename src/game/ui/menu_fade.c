#include "game/ui.h"

void Menu_FadeListA(f32 t) {
    u32 i;
    UiList *l;
    UiSpriteGroup *b;

    l = MenuLayout_Get(0)->lists[3];
    b = MenuLayout_GetGroups(0);
    for (i = 0; i < l->count; i++) {
        l->elems[i].angle = t;
        Ui_DrawElem(&l->elems[i], &b[l->elems[i].group]);
    }
}

void Menu_FadeListB(f32 t) {
    u32 i;
    UiList *l;
    UiSpriteGroup *b;

    l = MenuLayout_Get(0)->lists[2];
    b = MenuLayout_GetGroups(0);
    for (i = 0; i < l->count; i++) {
        l->elems[i].angle = t;
        Ui_DrawElem(&l->elems[i], &b[l->elems[i].group]);
    }
}

void Menu_FadeListC(f32 t) {
    u32 i;
    UiList *l;
    UiSpriteGroup *b;

    l = MenuLayout_Get(0)->lists[1];
    b = MenuLayout_GetGroups(0);
    for (i = 0; i < l->count; i++) {
        l->elems[i].angle = t;
        Ui_DrawElem(&l->elems[i], &b[l->elems[i].group]);
    }
}

void Menu_FadeListD(f32 t) {
    u32 i;
    UiList *l;
    UiSpriteGroup *b;

    l = MenuLayout_Get(0)->lists[0];
    b = MenuLayout_GetGroups(0);
    for (i = 0; i < l->count; i++) {
        l->elems[i].angle = t;
        Ui_DrawElem(&l->elems[i], &b[l->elems[i].group]);
    }
}
