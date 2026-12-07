#include "game/ee.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "game/save.h"

#ifdef __clang__
/* Retail passes arguments its format strings do not use. */
#pragma clang diagnostic ignored "-Wformat-extra-args"
#endif

s32 save_poll_port;
s32 save_port;
s32 save_mc_slot;
s32 save_request;
u8 save_icon_sys[976];
u8 save_dir_probe[896];
char save_path_buf[64];
SaveCard save_cards[2];
u8 save_system_step_unused[16];
s32 save_step;
s32 save_file_no;
void *save_io_buf;
s32 save_io_size;
s8 *save_icon_file;
s32 save_icon_size;
s32 save_files_found;
s32 load_files_found;
s32 save_sys_ready;
s32 save_retries;

static void SaveSys_ClassifyEntry(s32 port, s32 *out_files, s32 *out_empty);

#define FAIL()                                             \
    {                                                      \
        save_step = SAVE_STEP_DONE;                        \
        save_cards[save_port].status = SAVE_STATUS_FAILED; \
    }

static inline s32 SaveSys_Advance(s32 mc_result) {
    s32 step = save_step;

    if (mc_result != 0) {
        if (!(++save_retries < 5)) {
            return 2;
        }

        return 1;
    }

    save_step = step + 1;
    save_retries = 0;

    return 0;
}

static inline void SaveSys_DropWrittenFile(void) {
    s32 len;
    s32 file_no;
    s32 i;
    s32 count;
    sceMcTblGetDir *dir;

    file_no = save_file_no;
    dir = save_cards[save_port].dir;
    count = save_cards[save_port].dir_count;
    for (i = 2; i < count; i++) {
        s32 file_digit;

        len = strlen("GAMEDATA");
        if (strncmp((char *)dir[i].EntryName, "GAMEDATA", len) == 0) {
            file_digit = dir[i].EntryName[len] - '0';
            if (file_digit == file_no) {
                dir[i].FileSizeByte = 0;
            }
        }
    }

    SaveSys_ClassifyEntry(
            save_port, &save_cards[save_port].files, &save_cards[save_port].empty_files);
}

void SaveSys_StepSave(s32 result) {
    s32 status;
    s32 port;
    s32 state;
    s32 state_b, has_icon;

    switch (save_step) {
    case 0:
        Mc_StartGetInfo(save_port, save_mc_slot);
        save_step++;
        break;
    case 1:
        status = Mc_GetCardStatus(save_port, 0);
        if (status < 0) {
            save_cards[save_port].present = 0;
            save_cards[save_port].formatted = 0;
        } else if (status == 2) {
            save_cards[save_port].present = 1;
            save_cards[save_port].formatted = 0;
        }

        if (status == 0) {
            save_cards[save_port].present = 1;
            state = Mc_GetError();
            save_cards[save_port].formatted = 1;
            switch (state) {
            case 3:
                save_cards[save_port].formatted = 0;
                break;
            }
        } else {
            save_cards[save_port].present = 0;
            save_cards[save_port].formatted = 0;
        }

        /* Read through a pointer cast: a plain read of save_port compiles to other code. */
        port = *(s32 *)&save_port;
        save_cards[port].free_clusters = Mc_GetFreeClusters(save_port, save_mc_slot);
        save_cards[port].info_valid = 1;
        if (save_cards[port].formatted == 0) {
            save_step = SAVE_STEP_DONE;
            save_cards[port].status = SAVE_STATUS_FAILED;

            return;
        }

        save_step++;
        break;
    case 2:
        if (SaveSys_Advance(Mc_StartGetDir(save_port, save_mc_slot, "BISLPS-25217", 0, 0xE,
                    (sceMcTblGetDir *)save_dir_probe)) == 2) {
            FAIL();

            return;
        }

        break;
    case 3:
        status = Mc_GetResult() > 0;
        save_cards[save_port].dir_exists = status;
        if (status) {
            sprintf(save_path_buf, "/%s/*", "BISLPS-25217");
            save_step = 8;
        } else {
            sprintf(save_path_buf, "%s", "BISLPS-25217");
            Mc_StartMkdir(save_port, save_mc_slot, save_path_buf);
            save_step++;
        }

        break;
    case 4:
        if (Mc_GetError() == 0x64) {
            FAIL();

            return;
        }

        if (result != 0) {
            FAIL();

            return;
        }

        save_cards[save_port].dir_exists = 1;
        sprintf(save_path_buf, "/%s/*", "BISLPS-25217");
        save_step++;
        break;
    case 5:
        if (SaveSys_Advance(Mc_StartGetDir(save_port, save_mc_slot, save_path_buf, 0, 0xE,
                    save_cards[save_port].dir)) == 2) {
            FAIL();

            return;
        }

        break;
    case 6:
        if (Mc_GetError() == 0x64) {
            FAIL();

            return;
        }

        if (result != 0) {
            FAIL();

            return;
        }

        port = save_port;
        save_cards[port].dir_count = Mc_GetResult();
        SaveSys_ClassifyEntry(port, &save_files_found, &save_cards[port].empty_files);
        save_cards[save_port].files = save_files_found;
        save_step++;
    case 7:
        has_icon = save_files_found & SAVE_ENTRY_ICON;
        if (!(save_files_found & SAVE_ENTRY_DIR)) {
            sprintf(save_path_buf, "/%s/%s", "BISLPS-25217", "BISLPS-25217");
            Mc_StartWriteChecked(save_port, save_mc_slot, save_path_buf, 0, 0);
            while (0 < (status = Mc_Update())) {
            }

            if (status < 0) {
                FAIL();

                return;
            }

            save_files_found |= SAVE_ENTRY_DIR;

            return;
        }

        if (!has_icon) {
            sprintf(save_path_buf, "/%s/%s", "BISLPS-25217", "sta_abyss.ico");
            Mc_StartWrite(save_port, save_mc_slot, save_path_buf, save_icon_file, save_icon_size);
            while (0 < (status = Mc_Update())) {
            }

            if (status < 0) {
                FAIL();

                return;
            }

            save_files_found |= SAVE_ENTRY_ICON;

            return;
        }

        save_step++;
        break;
    case 8:
        if (save_file_no < 0) {
            sprintf(save_path_buf, "/%s/%s", "BISLPS-25217", "SYSTEMDATA", save_file_no);
        } else {
            sprintf(save_path_buf, "/%s/%s%d", "BISLPS-25217", "GAMEDATA", save_file_no);
        }

        save_step++;
    case 9:
        if (SaveSys_Advance(Mc_StartWriteChecked(
                    save_port, save_mc_slot, save_path_buf, save_io_buf, save_io_size)) == 2) {
            FAIL();

            return;
        }

        break;
    case 10:
        status = Mc_GetError();
        if (status != 0x3E) {
            FAIL();
        }

        if (status == 0x64) {
            SaveSys_DropWrittenFile();
            FAIL();

            return;
        }

        if (result != 0) {
            SaveSys_DropWrittenFile();
            FAIL();

            return;
        }

        sprintf(save_path_buf, "/%s/*", "BISLPS-25217");
        save_step++;
        break;
    case 11:
        if (SaveSys_Advance(Mc_StartGetDir(save_port, save_mc_slot, save_path_buf, 0, 0xE,
                    save_cards[save_port].dir)) == 2) {
            FAIL();

            return;
        }

        break;
    case 12:
        if (!(save_files_found & SAVE_ENTRY_ICON_SYS)) {
            sprintf(save_path_buf, "/%s/icon.sys", "BISLPS-25217");
            Mc_StartWrite(save_port, save_mc_slot, save_path_buf, save_icon_sys, 0x3C4);
            while (0 < (status = Mc_Update())) {
            }

            if (status < 0) {
                FAIL();

                return;
            }

            save_files_found |= SAVE_ENTRY_ICON_SYS;

            return;
        }

        save_step++;
        break;
    case 13:
        state_b = Mc_GetError();
        port = save_port;
        save_cards[port].free_clusters = Mc_GetFreeClusters(port, save_mc_slot);
        save_cards[port].dir_count = Mc_GetResult();
        SaveSys_ClassifyEntry(port, &save_cards[port].files, &save_cards[port].empty_files);
        if (state_b == 0x64) {
            SaveSys_DropWrittenFile();
            FAIL();

            return;
        }

        if (result != 0) {
            SaveSys_DropWrittenFile();
            FAIL();

            return;
        }

        save_cards[save_port].status = SAVE_STATUS_DONE;
        save_step = SAVE_STEP_DONE;
        break;
    }
}

static inline s32 SaveSys_AdvanceB(s32 mc_result) {
    s32 step = save_step;

    if (mc_result != 0) {
        if (++save_retries >= 5) {
            return 2;
        }

        return 1;
    }

    save_step = step + 1;
    save_retries = 0;

    return 0;
}

/* SaveSys_StepLoad indexes the members of save_cards[0] by card_word, the card's offset in
   words (port << 8): retail keeps that offset in a register. */
void SaveSys_StepLoad(s32 result) {
    s32 status;
    s32 card_word;
    s32 port;

    switch (save_step) {
    case 0:
        Mc_StartGetInfo(save_port, save_mc_slot);
        save_step++;
        break;
    case 1:
        status = Mc_GetCardStatus(save_port, 0);
        if (status < 0) {
            card_word = save_port << 8;
            (&save_cards->present)[card_word] = 0;
            (&save_cards->formatted)[card_word] = 0;
        } else if (status == 2) {
            card_word = save_port << 8;
            (&save_cards->present)[card_word] = 1;
            (&save_cards->formatted)[card_word] = 0;
        }

        if (status == 0) {
            card_word = save_port << 8;
            (&save_cards->present)[card_word] = 1;
            (&save_cards->formatted)[card_word] = 1;
        } else {
            card_word = save_port << 8;
            (&save_cards->present)[card_word] = 0;
            (&save_cards->formatted)[card_word] = 0;
        }

        (&save_cards->free_clusters)[card_word] = Mc_GetFreeClusters(save_port, save_mc_slot);
        (&save_cards->info_valid)[card_word] = 1;
        /* The cast keeps retail's second computation of the member's address. */
        if (((s32 *)&save_cards->formatted)[card_word] == 0) {
            save_step = SAVE_STEP_DONE;
            (&save_cards->status)[card_word] = SAVE_STATUS_FAILED;
        } else {
            save_step++;
        }

        break;
    case 2:
        if (SaveSys_AdvanceB(Mc_StartGetDir(save_port, save_mc_slot, "BISLPS-25217", 0, 0xE,
                    (sceMcTblGetDir *)save_dir_probe)) == 2) {
            save_step = SAVE_STEP_DONE;
            save_cards[save_port].status = SAVE_STATUS_FAILED;
        }

        break;
    case 3:
        status = Mc_GetResult() > 0;
        save_cards[save_port].dir_exists = status;
        sprintf(save_path_buf, "/%s/*", "BISLPS-25217", status);
        save_step++;
        break;
    case 4:
        if (SaveSys_AdvanceB(Mc_StartGetDir(save_port, save_mc_slot, save_path_buf, 0, 0xE,
                    save_cards[save_port].dir)) == 2) {
            save_step = SAVE_STEP_DONE;
            save_cards[save_port].status = SAVE_STATUS_FAILED;
        }

        break;
    case 5:
        Mc_GetError();
        port = save_port;
        card_word = port << 8;
        (&save_cards->dir_count)[card_word] = Mc_GetResult();
        SaveSys_ClassifyEntry(port, &load_files_found, &(&save_cards->empty_files)[card_word]);
        card_word = save_port << 8;
        (&save_cards->files)[card_word] = load_files_found;
        if ((save_file_no < 0 ? (load_files_found & SAVE_ENTRY_SYSTEM) != 0
                              : (load_files_found & SAVE_ENTRY_GAMEDATA(save_file_no)) != 0) == 0) {
            save_step = SAVE_STEP_DONE;
            (&save_cards->status)[card_word] = SAVE_STATUS_FAILED;
            break;
        }

        if (save_file_no < 0) {
            sprintf(save_path_buf, "/%s/%s", "BISLPS-25217", "SYSTEMDATA", save_file_no);
        } else {
            sprintf(save_path_buf, "/%s/%s%d", "BISLPS-25217", "GAMEDATA", save_file_no);
        }

        save_step++;
        break;
    case 6:
        /* volatile: retail reads it from memory each time it is named, in source order. */
        status = *(volatile s32 *)&save_io_size;
        if (SaveSys_AdvanceB(Mc_StartReadChecked(
                    save_port, save_mc_slot, save_path_buf, save_io_buf, status)) == 2) {
            save_step = SAVE_STEP_DONE;
            save_cards[save_port].status = SAVE_STATUS_FAILED;
        }

        break;
    case 7:
        status = Mc_GetError();
        if (status == 0x64) {
            save_step = SAVE_STEP_DONE;
            save_cards[save_port].status = SAVE_STATUS_FAILED;
        } else if (status == 1) {
            card_word = save_port << 8;
            (&save_cards->present)[card_word] = 0;
            save_step = SAVE_STEP_DONE;
            (&save_cards->status)[card_word] = SAVE_STATUS_FAILED;
        } else if (result != 0) {
            save_step = SAVE_STEP_DONE;
            save_cards[save_port].status = SAVE_STATUS_FAILED;
        } else {
            save_cards[save_port].status = SAVE_STATUS_DONE;
            save_step = SAVE_STEP_DONE;
        }

        break;
    }
}

void SaveSys_StepScan(s32 result) {
    s32 status;
    s32 dir_found;

    switch (save_step) {
    case 0:
        Mc_StartGetInfo(save_port, save_mc_slot);
        save_step++;
        break;
    case 1:
        status = Mc_GetError();
        save_cards[save_port].present = 1;
        save_cards[save_port].formatted = 1;
        switch (status) {
        case 3:
            save_cards[save_port].formatted = 0;
        }

        status = Mc_GetCardStatus(save_port, 0);
        if (status < 0) {
            save_cards[save_port].present = 0;
            save_cards[save_port].formatted = 0;
        } else if (status == 2) {
            save_cards[save_port].present = 1;
            save_cards[save_port].formatted = 0;
        }

        save_cards[save_port].free_clusters = Mc_GetFreeClusters(save_port, save_mc_slot);
        save_cards[save_port].info_valid = 1;
        if (save_cards[save_port].formatted == 0) {
            save_step = SAVE_STEP_DONE;
            save_cards[save_port].status = SAVE_STATUS_FAILED;
            break;
        }

        Mc_StartGetDir(
                save_port, save_mc_slot, "BISLPS-25217", 0, 0xE, (sceMcTblGetDir *)save_dir_probe);
        save_step++;
        break;
    case 2:
        if (Mc_GetError() == 0x64) {
            save_step = SAVE_STEP_DONE;
            save_cards[save_port].status = SAVE_STATUS_FAILED;
            break;
        }

        dir_found = Mc_GetResult() > 0;
        save_cards[save_port].dir_exists = dir_found;
        if (dir_found == 0) {
            save_step = SAVE_STEP_DONE;
            save_cards[save_port].dir_valid = 1;
            save_cards[save_port].status = SAVE_STATUS_DONE;
            break;
        }

        sprintf(save_path_buf, "/%s/*", "BISLPS-25217");
        Mc_StartGetDir(save_port, save_mc_slot, save_path_buf, 0, 0xE, save_cards[save_port].dir);
        save_step++;
        break;
    case 3:
        if (Mc_GetError() == 0x64) {
            save_step = SAVE_STEP_DONE;
            save_cards[save_port].status = SAVE_STATUS_FAILED;
            break;
        }

        status = Mc_GetResult();
        save_cards[save_port].dir_count = status;
        save_cards[save_port].dir_valid = 1;
        SaveSys_ClassifyEntry(
                save_port, &save_cards[save_port].files, &save_cards[save_port].empty_files);
        save_cards[save_port].status = SAVE_STATUS_DONE;
        save_step = SAVE_STEP_DONE;
        break;
    }
}

void SaveSys_StepPollCards(s32 result) {
    s32 state;

    switch (save_step) {
    case 0:
        Mc_StartGetInfo(save_poll_port, save_mc_slot);
        save_step++;
        break;
    case 1:
        state = Mc_GetError();
        if (state == 1) {
            save_cards[save_poll_port].present = 0;
            save_cards[save_poll_port].formatted = 0;
            save_cards[save_poll_port].dir_valid = 0;
            save_cards[save_poll_port].dir_count = 0;
            save_cards[save_poll_port].files = 0;
            save_cards[save_poll_port].empty_files = 0;
        } else if (state == 3 || state == 4 || state == 0x15) {
            save_cards[save_poll_port].present = 1;
            save_cards[save_poll_port].formatted = 0;
            save_cards[save_poll_port].dir_valid = 0;
            save_cards[save_poll_port].dir_count = 0;
            save_cards[save_poll_port].files = 0;
            save_cards[save_poll_port].empty_files = 0;
        } else {
            save_cards[save_poll_port].present = 1;
            save_cards[save_poll_port].formatted = 1;
        }

        save_cards[save_poll_port].free_clusters = Mc_GetFreeClusters(save_poll_port, save_mc_slot);
        save_cards[save_poll_port].info_valid = 1;
        save_step = SAVE_STEP_DONE;
        save_poll_port = !(save_poll_port != 0);
        break;
    }
}

void SaveSys_StepUnformat(s32 result) {
    s32 status;
    s32 port;
    s32 port_b;

    switch (save_step) {
    case 0:
        Mc_StartGetInfo(save_port, save_mc_slot);
        save_step += 1;
        break;
    case 1:
        status = Mc_GetCardStatus(save_port, 0);
        if (status < 0) {
            port = save_port;
            save_cards[port].present = 0;
            save_cards[port].formatted = 0;
            save_cards[port].info_valid = 0;
            save_cards[port].dir_valid = 0;
            save_cards[port].free_clusters = -1;
            save_cards[port].status = SAVE_STATUS_FAILED;
            save_step = SAVE_STEP_DONE;
            break;
        }

        sceMcUnformat(save_port, save_mc_slot);
        sceMcSync(0, 0, &status);
        save_step += 1;
        break;
    case 2:
        port_b = save_port;
        save_cards[port_b].present = 1;
        save_cards[port_b].formatted = 0;
        save_cards[port_b].dir_valid = 0;
        save_cards[port_b].dir_count = 0;
        save_cards[port_b].files = 0;
        save_cards[port_b].empty_files = 0;
        save_cards[port_b].status = SAVE_STATUS_DONE;
        save_step = SAVE_STEP_DONE;
        break;
    }
}

void SaveSys_StepFormat(s32 result) {
    s32 state;
    s32 port;

    switch (save_step) {
    case 0:
        Mc_StartGetInfo(save_port, save_mc_slot);
        save_step += 1;
        break;
    case 1:
        switch (Mc_GetError()) {
        case 3:
            if (++save_retries >= 5) {
                save_retries = 0;
                save_step += 1;
            }

            break;
        default:
            port = save_port;
            save_cards[port].present = 0;
            save_cards[port].formatted = 0;
            save_cards[port].info_valid = 0;
            save_cards[port].dir_valid = 0;
            save_cards[port].free_clusters = -1;
            save_cards[port].status = SAVE_STATUS_FAILED;
            save_step = SAVE_STEP_DONE;
            break;
        }

        break;
    case 2:
        if (Mc_GetCardStatus(save_port, 0) < 0) {
            port = save_port;
            save_cards[port].present = 0;
            save_cards[port].formatted = 0;
            save_cards[port].info_valid = 0;
            save_cards[port].dir_valid = 0;
            save_cards[port].free_clusters = -1;
            save_cards[port].status = SAVE_STATUS_FAILED;
            save_step = SAVE_STEP_DONE;
            break;
        }

        Mc_StartFormat(save_port, save_mc_slot);
        save_step += 1;
        break;
    case 3:
        state = Mc_GetError();
        if (state == 0x32) {
            port = save_port;
            save_cards[port].formatted = 0;
            save_step = SAVE_STEP_DONE;
            save_cards[port].status = SAVE_STATUS_FAILED;
        } else if (state != 0x33) {
            port = save_port;
            save_cards[port].info_valid = 1;
            save_cards[port].present = 1;
            save_cards[port].formatted = 1;
            save_cards[port].dir_exists = 0;
            save_cards[port].dir_valid = 1;
            save_cards[port].status = SAVE_STATUS_DONE;
            save_cards[port].dir_count = 0;
            save_cards[port].files = 0;
            save_cards[port].empty_files = 0;
            save_step = SAVE_STEP_DONE;
        }

        break;
    }
}

s32 SaveSys_GetPort(void) {
    return save_port;
}

s32 SaveSys_SetPort(s32 port) {
    /* volatile: retail keeps this local on the stack and reloads it at each use. */
    volatile s32 status;

    if (port < 0 || port > 1) {
        return 0;
    }

    status = save_cards[save_port].status;
    if (status == SAVE_STATUS_BUSY) {
        return 0;
    }

    save_port = port;

    return 1;
}

static void SaveSys_ClassifyEntry(s32 port, s32 *out_files, s32 *out_empty) {
    s32 count;
    s32 i;
    s32 files;
    s32 empty;
    s32 len;
    s32 is_empty;
    s32 file_no;

    i = 2;
    files = 0;
    count = save_cards[port].dir_count;
    empty = 0;
    for (; i < count; i++) {
        is_empty = save_cards[port].dir[i].FileSizeByte == 0;
        if (strcmp((char *)save_cards[port].dir[i].EntryName, "BISLPS-25217") == 0) {
            files |= 1;
        }

        if (strcmp((char *)save_cards[port].dir[i].EntryName, "icon.sys") == 0) {
            if (is_empty) {
                empty |= 2;
            } else {
                files |= 2;
            }
        }

        if (strcmp((char *)save_cards[port].dir[i].EntryName, "sta_abyss.ico") == 0) {
            if (is_empty) {
                empty |= 4;
            } else {
                files |= 4;
            }
        }

        if (strcmp((char *)save_cards[port].dir[i].EntryName, "SYSTEMDATA") == 0) {
            if (is_empty) {
                empty |= 8;
            } else {
                files |= 8;
            }
        }

        len = strlen("GAMEDATA");
        if (strncmp((char *)save_cards[port].dir[i].EntryName, "GAMEDATA", len) == 0) {
            file_no = save_cards[port].dir[i].EntryName[len] - '0';
            if (is_empty) {
                empty |= 1 << (file_no + 4);
            } else {
                files |= 1 << (file_no + 4);
            }
        }
    }

    if (out_files != NULL) {
        *out_files = files;
    }

    if (out_empty != NULL) {
        *out_empty = empty;
    }
}

s32 SaveSys_Update(void) {
    s32 result;

    if (save_step < 0) {
        save_step = 0;
        save_request = SAVE_REQUEST_POLL_CARDS;
    }

    result = Mc_Update();
    if (0 < result) {
        return 0;
    }

    switch (save_request) {
    case SAVE_REQUEST_NONE:
        break;
    case SAVE_REQUEST_POLL_CARDS:
        SaveSys_StepPollCards(result);
        break;
    case SAVE_REQUEST_SCAN:
        SaveSys_StepScan(result);
        break;
    case SAVE_REQUEST_WRITE:
        SaveSys_StepSave(result);
        break;
    case SAVE_REQUEST_READ:
        SaveSys_StepLoad(result);
        break;
    case SAVE_REQUEST_FORMAT:
        SaveSys_StepFormat(result);
        break;
    case SAVE_REQUEST_UNFORMAT:
        SaveSys_StepUnformat(result);
        break;
    }

    return 0;
}

s32 SaveSys_Init(s32 port, s32 slot, sceMcIconSys *icon_sys, s8 *icon_file, s32 icon_size) {
    s32 i;
    s32 *dst;
    s32 n;
    s32 *src;
    SaveCard *card;

    src = (s32 *)icon_sys;
    if (save_sys_ready != 0) {
        return -1;
    }

    if (Mc_Init() != 0) {
        return -1;
    }

    save_port = port;
    save_mc_slot = slot;
    save_poll_port = 0;
    save_io_buf = NULL;
    save_file_no = 0;
    memset(save_dir_probe, 0, 0x206);
    save_icon_file = icon_file;
    dst = (s32 *)save_icon_sys;
    save_icon_size = icon_size;
    n = 0xF1;
    save_io_size = 0;
    do {
        n -= 1;
        *dst++ = *src++;
    } while (n > 0);

    i = 0;
    card = save_cards;
    do {
        card->info_valid = 0;
        card->present = 0;
        i += 1;
        card->formatted = 0;
        card->dir_exists = 0;
        card->dir_valid = 0;
        card->free_clusters = 0;
        card->request = SAVE_REQUEST_NONE;
        card->status = SAVE_STATUS_DONE;
        card->dir_count = 0;
        card->files = 0;
        card->empty_files = 0;
        card++;
    } while (i < 2);

    save_step = 0;
    save_request = SAVE_REQUEST_POLL_CARDS;
    save_sys_ready = 1;

    return 0;
}
