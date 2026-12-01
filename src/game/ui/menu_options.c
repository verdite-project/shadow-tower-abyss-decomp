#include "common.h"

extern s32 option_bss_004A1070[];

void Menu_RestoreOptions(void) {
    Option_Load((s32)option_bss_004A1070);
}

void Menu_SaveOptions(void) {
    Option_Store((s32)option_bss_004A1070);
}
