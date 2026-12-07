#include "sdk/string.h"
#include "game/sound.h"

ImageLoadJob image_load_jobs[16];
ImageSlot image_slots[0xc0 / sizeof(ImageSlot)];
s32 image_load_current = -1;
MemPool *image_pool;

/* The buffer size of an archive file, by name, into *out_size when out_size is not NULL. */
static void ImageLoader_Update(void) {
    ImageSlot *slot;
    ImageLoadJob *job;
    s32 i;
    u32 len;

    if (image_pool != NULL && (!image_pool->planned || image_pool->dead_count == 0)) {
        if (image_load_current == -1) {
            for (i = 0; i < 16; i++) {
                if (image_load_jobs[i].done == 0 && image_load_jobs[i].requested != 0) {
                    image_load_current = i;

                    return;
                }
            }

            return;
        }

        job = &image_load_jobs[image_load_current];
        slot = &image_slots[image_load_current];
        if (job->block == NULL) {
            File_GetSizeByName(job->name, &job->size);
            job->task = Res_StartRead(job->name, 0xFE, load_buf);
            job->block = Pool_Alloc(image_pool, job->size);
            Res_SetContinuous(job->task, 0);
            job->loaded = 0;
            slot->loading = 1;

            return;
        }

        switch ((u8)Res_GetState(job->task)) {
        case RES_TASK_FREE:
            break;
        case RES_TASK_CHUNK_READY:
            len = job->size - job->loaded;
            len = (len > 524288) ? 524288 : len;
            memcpy(job->block->addr + job->loaded, load_buf, len);
            job->loaded += len;
            Res_Resume(job->task);
            break;
        case RES_TASK_CLOSED:
        case RES_TASK_READ_DONE:
            if (job->done == 0) {
                slot->image = image_load_jobs[image_load_current].block;
                slot->loading = 0;
                slot->ready = 1;
                i = image_load_current;
                if (image_load_jobs[i].task) {
                    Res_Free(image_load_jobs[i].task);
                    image_load_jobs[i].task = 0;
                }

                memset(&image_load_jobs[i], 0, sizeof(image_load_jobs[i]));
                job->done = 1;
                job->requested = 0;
                image_load_current = -1;
            }

            break;
        case RES_TASK_READING:
        case RES_TASK_WAITING:
        case RES_TASK_READING_B:
            game_settings.loading = 4;
            break;
        }
    }
}

ImageSlot *ImageLoader_Request(const char *name, s32 idx) {
    ImageSlot *slot;

    slot = &image_slots[idx];
    if (slot->image) {
        if (slot->image && slot->ready) {
            Pool_Free(image_pool, slot->image);
            slot->image = 0;
            slot->ready = 0;
            slot->loading = 0;
            slot->used = 0;
            slot->freed = 1;
        }

        if (slot->image) {
            Pool_Free(image_pool, slot->image);
        }

        if (image_load_jobs[idx].task) {
            Res_Free(image_load_jobs[idx].task);
            image_load_jobs[idx].task = 0;
        }

        memset(&image_load_jobs[idx], 0, sizeof(image_load_jobs[idx]));
    }

    strcpy(image_load_jobs[idx].name, name);
    slot->ready = 0;
    slot->loading = 1;
    slot->used = 0;
    image_load_jobs[idx].requested = 1;

    return slot;
}

void ImageLoader_SetPool(MemPool *pool) {
    image_pool = pool;
}

void ImageLoader_Init(void) {
    s32 i;
    ImageLoadJob *job;

    memset(image_load_jobs, 0, sizeof(image_load_jobs));
    memset(image_slots, 0, sizeof(image_slots));
    Res_RegisterPoller((void (*)(s32))ImageLoader_Update);
    job = image_load_jobs;
    for (i = 0; i < 16; i++, job++) {
        if (job->task) {
            Res_Free(job->task);
            job->task = 0;
        }

        memset(job, 0, sizeof(*job));
    }
}

void MapSe_BindBank(StamChunk *root, void *file) {
    u32 i;
    u32 j;
    StamChunk *child;
    StamChunk *sub;

    switch (root->tag) {
    case TAG_STAM:
        child = (StamChunk *)((u8 *)root + root->child_offset);
        for (i = 0; i < root->child_count; i++) {
            if (child->tag == CHUNK_TAG("STSE")) {
                sub = (StamChunk *)((u8 *)child + child->child_offset);
                for (j = 0; j < child->child_count; j++) {
                    switch (sub->tag) {
                    case TAG_SNDA:
                        Snd_SetBank1Offset((u8 *)sub - (u8 *)file, 0);
                        break;
                    case TAG_SNDB:
                        Snd_SetBank2Offset((u8 *)sub - (u8 *)file, 0);
                        break;
                    }

                    sub = (StamChunk *)((u8 *)sub + sub->size);
                }
            }

            child = (StamChunk *)((u8 *)child + child->size);
        }
    }
}
