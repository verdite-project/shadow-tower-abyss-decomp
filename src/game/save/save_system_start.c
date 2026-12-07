#include "game/save.h"

s32 SaveSys_GetFileStates(CardFiles *files) {
    s32 *out = files->sys;
    SaveCard *card;
    s32 i;
    s32 *empty;
    s32 port;
    s32 *found;

    port = save_port;
    if (save_sys_ready == 0) {
        return -1;
    }

    card = &save_cards[port];
    empty = &card->empty_files;
    found = &card->files;
    for (i = 0; i < 12; i++, out++) {
        if ((*empty >> i) & 1) {
            *out = SAVE_FILE_DAMAGED;
        } else if ((*found >> i) & 1) {
            *out = SAVE_FILE_PRESENT;
        } else {
            *out = SAVE_FILE_NONE;
        }
    }

    return 0;
}

static inline s32 SaveSys_CardKindInline(void) {
    if (save_cards[save_port].present == 0) {
        return 1;
    }

    if (save_cards[save_port].formatted != 0) {
        return 0;
    }

    return 2;
}

s32 SaveSys_StartScan(sceMcTblGetDir **out_dir, s32 *out_count) {
    s32 not_scanning = save_request != SAVE_REQUEST_SCAN;
    s32 ready = SaveSys_CardKindInline() == 0;
    s32 ok;

    ok = save_sys_ready && (not_scanning || !ready);
    if (!ok) {
        return -1;
    }

    save_step = 0;
    save_request = SAVE_REQUEST_SCAN;
    save_cards[save_port].request = SAVE_REQUEST_SCAN;
    save_cards[save_port].status = SAVE_STATUS_BUSY;
    if (out_dir != NULL) {
        *out_dir = save_cards[save_port].dir;
    }

    if (out_count != NULL) {
        *out_count = save_cards[save_port].dir_count;
    }

    return 0;
}

s32 SaveSys_GetFreeClusters(s32 port) {
    return save_cards[port].free_clusters;
}

s32 SaveSys_GetCurFreeClusters(void) {
    return save_cards[save_port].free_clusters;
}

s32 SaveSys_GetRequest(s32 *out_status) {
    s32 i = save_port;

    if (out_status) {
        *out_status = save_cards[i].status;
    }

    return save_cards[i].request;
}

s32 SaveSys_GetCardKind(s32 port) {
    s32 kind;

    if (save_cards[port].present == 0) {
        return SAVE_CARD_ABSENT;
    }

    if (save_cards[port].formatted) {
        kind = SAVE_CARD_FORMATTED;
    } else {
        kind = SAVE_CARD_UNFORMATTED;
    }

    return kind;
}

s32 SaveSys_GetCurCardKind(void) {
    s32 kind;

    if (save_cards[save_port].present == 0) {
        kind = SAVE_CARD_ABSENT;
    } else if (save_cards[save_port].formatted != 0) {
        kind = SAVE_CARD_FORMATTED;
    } else {
        kind = SAVE_CARD_UNFORMATTED;
    }

    return kind;
}

s32 SaveSys_StartReadFile(s32 file_no, void *buf, s32 size) {
    s32 not_scanning;
    s32 ready;
    s32 ok;

    if (file_no < SAVE_FILE_SYSTEM || file_no > SAVE_SLOT_LAST) {
        return -3;
    }

    not_scanning = save_request != SAVE_REQUEST_SCAN;
    ready = SaveSys_CardKindInline() == 0;
    ok = save_sys_ready && (not_scanning || !ready);
    if (!ok) {
        return -1;
    }

    if (!((save_cards[save_port].files >> (file_no + 4)) & 1)) {
        return -2;
    }

    save_io_buf = buf;
    save_file_no = file_no;
    save_io_size = size;
    save_step = 0;
    save_request = SAVE_REQUEST_READ;
    save_cards[save_port].request = SAVE_REQUEST_READ;
    save_cards[save_port].status = SAVE_STATUS_BUSY;

    return 0;
}

s32 SaveSys_StartWriteFile(s32 file_no, void *buf, s32 size) {
    s32 not_scanning;
    s32 ready;
    s32 ok;
    s32 need;
    s32 free_kb;

    if (file_no < SAVE_FILE_SYSTEM || file_no > SAVE_SLOT_LAST) {
        return -3;
    }

    not_scanning = save_request != SAVE_REQUEST_SCAN;
    ready = SaveSys_CardKindInline() == 0;
    ok = save_sys_ready && (not_scanning || !ready);
    if (!ok) {
        return -1;
    }

    if (!((save_cards[save_port].files >> (file_no + 4)) & 1)) {
        free_kb = save_cards[save_port].free_clusters;
        need = size + 0x800;
        if (save_cards[save_port].dir_exists == 0) {
            need += 0x15E70;
        }

        if (need >= free_kb << 10) {
            return -2;
        }
    }

    save_io_buf = buf;
    save_file_no = file_no;
    save_io_size = size;
    save_step = 0;
    save_request = SAVE_REQUEST_WRITE;
    save_cards[save_port].request = SAVE_REQUEST_WRITE;
    save_cards[save_port].status = SAVE_STATUS_BUSY;

    return 0;
}

s32 SaveSys_StartFormat(s32 unused0) {
    s32 not_scanning = save_request != SAVE_REQUEST_SCAN;
    s32 ready = SaveSys_CardKindInline() == 0;
    s32 ok;

    ok = save_sys_ready && (not_scanning || !ready);
    if (!ok) {
        return -1;
    }

    save_step = 0;
    save_request = SAVE_REQUEST_FORMAT;
    save_cards[save_port].request = SAVE_REQUEST_FORMAT;
    save_cards[save_port].status = SAVE_STATUS_BUSY;

    return 0;
}
