#include "game/ee.h"
#include "sdk/string.h"
#include "sdk/libgraph.h"

s32 Credits_GetWorkSize(CreditsFile *file) {
    s32 vram = GsText_GetWorkSize(0);

    return vram + GsText_GetPacketSize(1, 0x100) + file->entry_count * sizeof(CreditsNode);
}

s32 Credits_Load(CreditsFile *file, sptr work) {
    CreditsState *state;
    s32 i;
    u32 *res;
    u32 font_off, tim_off;

    memset(&credits_state, 0, sizeof(CreditsState));
    if (file != NULL && work != 0) {
        credits_state.heap = work;
        credits_state.file = file;
        switch (file->unk_B) {
        case CREDITS_60FPS:
        default:
            credits_state.step = credits_step_60fps;
            break;
        case CREDITS_50FPS:
            credits_state.step = 20.0f;
            break;
        case CREDITS_30FPS:
            credits_state.step = credits_step_30fps;
            break;
        case CREDITS_25FPS:
            credits_state.step = 40.0f;
            break;
        }

        state = &credits_state;
        if (state->file->res_offset != 0) {
            res = (u32 *)((u8 *)state->file + state->file->res_offset);
            for (i = 0; i < 3; i++) {
                if ((font_off = res[i + 4]) != 0 && (tim_off = res[i]) != 0) {
                    u8 *font = (u8 *)credits_state.file + font_off;
                    /* Read through its address: retail loads the file pointer again here. */
                    u8 *tim = (u8 *)*(&credits_state.file) + tim_off;

                    state->fonts[i] = (GsFont *)font;
                    state->tims[i] = tim;
                }
            }

            Credits_Setup();
        }

        Credits_SetSpeed(0);

        return Credits_Run();
    }

    return -1;
}

s32 Credits_Step(void) {
    CreditsNode *node;

    if (credits_state.nodes != NULL && credits_state.file != NULL &&
            credits_state.file->length >= (u32)credits_state.step) {
        *(s64 *)&credits_state.pen = 0;
        node = credits_state.nodes;
        goto check;
loop:
        node->update(node);
        if (node->hidden == 0) {
            node->draw(node);
        }

        node = node->next;
check:
        if (node != NULL) {
            goto loop;
        }

        credits_state.time += credits_state.step;

        return credits_state.file->length < (u32)credits_state.time;
    }

    return -1;
}

void Credits_SetSpeed(u32 speed) {
    if (speed > 8) {
        speed = 8;
    }

    credits_state.speed = speed;
}

void Credits_Nop(void) {}

void Credits_Setup(void) {
    s32 i;
    s32 work_size;
    s32 packet_size;

    work_size = GsText_GetWorkSize(0);
    packet_size = GsText_GetPacketSize(1, 0x100);
    GsText_Init((sptr)Credits_Alloc(work_size, 1), 1, 0x100);
    GsText_SetFlag(1);
    GsText_SetPacketBuf((sptr)Credits_Alloc(packet_size, 1), packet_size);
    GsText_SetFont(credits_state.fonts[0]);
    sceGsSyncPath(0, 0);
    for (i = 0; i < 3; i++) {
        if (credits_state.tims[i]) {
            Gs_UploadTim(credits_state.tims[i], &credits_state.tex0[i], &credits_state.tex1[i]);
        }
    }
}

s32 Credits_Run(void) {
    s32 left;
    s32 i;
    CreditsEntry *entries;
    CreditsNode *node;
    CreditsNode *last;

    entries = (CreditsEntry *)(credits_state.file + 1);
    left = credits_state.file->entry_count;
    credits_state.entries = entries;
    for (i = 0; --left != -1; i++) {
        node = Credits_AllocNode(&entries[i]);
        if (node == NULL) {
            break;
        }

        switch (entries[i].type) {
        case CREDITS_ENTRY_IMAGE:
            Credits_InitImageNode(node);
            break;
        case CREDITS_ENTRY_TEXT:
        case CREDITS_ENTRY_TEXT_B:
            Credits_InitTextNode(node);
            break;
        }

        if (credits_state.nodes == NULL) {
            credits_state.nodes = node;
        } else {
            last = credits_state.nodes;
            while (last->next != NULL) {
                last = last->next;
            }

            last->next = node;
        }
    }

    if (credits_state.nodes == NULL) {
        return -1;
    }

    return 0;
}

CreditsNode *Credits_AllocNode(CreditsEntry *entry) {
    CreditsNode *node = Credits_Alloc(sizeof(CreditsNode), 1);

    if (!node) {
        return NULL;
    }

    memset(node, 0, sizeof(CreditsNode));
    node->entry = entry;

    return node;
}

void *Credits_Alloc(s32 size, s32 align) {
    sptr ptr = credits_state.heap;

    if (align != 0) {
        ptr = AlignUpB(ptr, 0x10);
    }

    credits_state.heap = ptr + size;

    return (void *)ptr;
}
