#include "game/core.h"

static s32 Task_Wait(ResTask *task);

static inline void Task_FreeInline(ResTask *task) {
    s32 (*close_fn)(ResTask *);

    task->state = RES_TASK_FREE;
    task->request = RES_REQUEST_NONE;
    task->owner = -1;
    close_fn = res_io.close;
    if (close_fn != NULL) {
        close_fn(task);
    }
}

static inline void Task_StopReadsInline(ResTask *task) {
    u32 i;
    ResTask *cur;

    if (task == NULL) {
        for (i = 0; i < res_queue.count; i++) {
            cur = (ResTask *)(res_queue.tasks + res_queue.stride * i);
            if (cur->request == RES_REQUEST_READ) {
                cur->request = RES_REQUEST_STOP;
            }
        }
    } else if (task->request == RES_REQUEST_READ) {
        task->request = RES_REQUEST_STOP;
    }
}

s32 Task_Cancel(ResTask *task) {
    u32 i;
    s32 state;

    if (task == NULL) {
        if (res_queue_started != 0) {
            state = res_queue.state;
            if (state == RES_TASK_READING || state == RES_TASK_READING_B) {
                Task_StopReadsInline(NULL);
                if (Task_Wait(NULL) != 0) {
                    return 1;
                }
            }
        }

        res_queue.state = RES_TASK_FREE;
        for (i = 0; i < res_queue.count; i++) {
            Task_FreeInline((ResTask *)(res_queue.tasks + res_queue.stride * i));
        }
    } else {
        if (task->state == RES_TASK_READING || task->state == RES_TASK_READING_B) {
            Task_StopReadsInline(task);
            if (Task_Wait(task) != 0) {
                return 1;
            }
        }

        Task_FreeInline(task);
    }

    return 0;
}

s32 Task_Free(ResTask *task) {
    u32 i;
    s32 state;

    if (task == NULL) {
        state = res_queue.state;
        if ((state == RES_TASK_READING || state == RES_TASK_READING_B) && Task_Wait(NULL) != 0) {
            return 1;
        }

        res_queue.state = RES_TASK_FREE;
        for (i = 0; i < res_queue.count; i++) {
            Task_FreeInline((ResTask *)(res_queue.tasks + res_queue.stride * i));
        }
    } else {
        if ((task->state == RES_TASK_READING || task->state == RES_TASK_READING_B) &&
                Task_Wait(task) != 0) {
            return 1;
        }

        Task_FreeInline(task);
    }

    return 0;
}

static s32 Task_Wait(ResTask *task) {
    s32 state;

    if (!res_queue.no_schedule) {
        if (task == NULL) {
            while ((state = res_queue.state) == 1 || state == RES_TASK_READING_B) {
                if (res_queue.poller_current != -1) {
                    res_queue.current_only = 1;
                }

                Task_Update();
            }

            res_queue.current_only = 0;
        } else {
            while ((state = task->state) == 1 || state == RES_TASK_READING_B) {
                if (res_queue.poller_current != -1) {
                    res_queue.current_only = 1;
                }

                Task_Update();
            }

            res_queue.current_only = 0;
        }

        return 0;
    }

    return 0;
}

void Task_SetContinuous(ResTask *task, s32 value) {
    if (task != NULL) {
        task->continuous = value;
    }
}

void Task_Release(ResTask *task) {
    u32 i;

    if (task == 0) {
        for (i = 0; i < res_queue.count; i++) {
            ((ResTask *)(res_queue.tasks + res_queue.stride * i))->request = RES_REQUEST_RELEASE;
        }
    } else {
        task->request = RES_REQUEST_RELEASE;
    }
}

static inline void Task_ResumeInline(ResTask *task) {
    if (task->state == RES_TASK_WAITING || task->state == RES_TASK_CHUNK_READY) {
        task->request = RES_REQUEST_READ;
        task->state = RES_TASK_WAITING;
    }
}

void Task_Resume(ResTask *task) {
    u32 i;

    if (task == NULL) {
        for (i = 0; i < res_queue.count; i++) {
            Task_ResumeInline((ResTask *)(res_queue.tasks + res_queue.stride * i));
        }
    } else {
        Task_ResumeInline(task);
    }
}

s32 Task_GetState(ResTask *task) {
    if (task == NULL) {
        return (u8)res_queue.state;
    }

    return (s8)task->state;
}

ResTask *Task_Request(const char *name, s16 priority, u8 *buf) {
    s32 i;
    ResTask *task;
    s32 accepted;

    task = NULL;
    for (i = 0; i < res_queue.count; i++) {
        task = (ResTask *)((u8 *)res_queue.tasks + (u32)res_queue.stride * i);
        if (task->state == RES_TASK_FREE) {
            task->buf = buf;
            if (res_io.open != NULL) {
                accepted = res_io.open(task, name);
            } else {
                accepted = 0;
            }

            if (accepted == 0) {
                task = NULL;
            } else {
                task->state = RES_TASK_WAITING;
                task->request = RES_REQUEST_READ;
                task->priority = priority;
                task->continuous = 0;
                task->buf = buf;
                task->buf_start = buf;
                task->owner = res_queue.poller_current;
            }

            break;
        }

        task = NULL;
    }

    return task;
}

static void Task_Schedule(void);
static s32 Task_ReadChunk(ResTask *task);

static inline u8 *Task_SlotInline(u32 i) {
    ResQueue *queue = &res_queue;

    return queue->tasks + queue->stride * i;
}

void Task_Update(void) {
    u32 i;
    s32 j;
    u32 count;

    if (!res_queue.current_only) {
        for (i = 0; i < res_queue.poller_count; i++) {
            res_queue.poller_current = i;
            res_queue.pollers[i](0);
        }

        res_queue.poller_current = -1;
    } else if (res_queue.poller_current != -1) {
        res_queue.pollers[res_queue.poller_current](0);
    }

    res_queue.state = RES_TASK_FREE;
    count = res_queue.count;
    for (j = 0; j < count; j++) {
        u8 state = *Task_SlotInline(j);

        if (state == RES_TASK_READING) {
            res_queue.state = RES_TASK_READING;
            break;
        }

        if (state == RES_TASK_CLOSED) {
            res_queue.state = RES_TASK_CLOSED;
        }

        if (state == RES_TASK_READ_DONE) {
            res_queue.state = RES_TASK_READ_DONE;
        }

        if (state == RES_TASK_WAITING && res_queue.state != RES_TASK_CLOSED &&
                res_queue.state != RES_TASK_READ_DONE) {
            res_queue.state = RES_TASK_WAITING;
        }
    }

    if (!res_queue.no_schedule) {
        Task_Schedule();
    }
}

void Task_SetPollers(void (**pollers)(s32), s32 count) {
    if (pollers != NULL) {
        res_queue.pollers = pollers;
        res_queue.poller_count = count;
        res_queue.poller_current = -1;
    }
}

void Task_Init(ResTask *tasks, s32 stride, u32 count, ResIo *io) {
    if (res_queue_started == 0 && tasks != NULL && io != NULL) {
        res_io = *io;
        res_queue.count = count;
        res_queue.stride = stride;
        res_queue.tasks = (u8 *)tasks;
        res_queue.no_schedule = 0;
        res_queue.unk_1C_1 = 0;
        res_queue.current_only = 0;
        Task_Cancel(NULL);
        res_queue_started = 1;
    }
}

static inline s32 Task_WaitIoInline(ResTask *task) {
    s32 (*wait)(ResTask *) = res_io.wait;

    return wait ? wait(task) : 0;
}

static inline void Task_GetToInline(ResTask **out, u32 i) {
    *out = (ResTask *)(res_queue.tasks + res_queue.stride * i);
}

static inline ResTask *Task_GetInline(u32 i) {
    return (ResTask *)(res_queue.tasks + res_queue.stride * i);
}

static void Task_Schedule(void) {
    u32 i;
    ResTask *pending;
    u32 k;
    ResTask *released;
    ResTask *task;
    s32 j;
    s32 active_priority;
    s32 min_priority;
    u32 active;
    u32 min_index;

    min_priority = active_priority = 0x10000;
    min_index = active = -1;
    {
        for (j = 0; j < res_queue.count; j++) {
            Task_GetToInline(&task, j);
            if (task->state == RES_TASK_READING || task->state == RES_TASK_READING_B) {
                if (active != -1) {
                    return;
                }

                active_priority = task->priority;
                active = j;
            } else if (task->request == RES_REQUEST_READ && task->priority < min_priority) {
                min_priority = task->priority;
                min_index = j;
            }
        }
    }
    if (min_index != -1 && min_priority < active_priority) {
        if (active == -1) {
            task = Task_GetInline(min_index);
            task->state = RES_TASK_READING;
            Task_ReadChunk(task);
        } else {
            task = Task_GetInline(active);
            if (task->request == RES_REQUEST_READ) {
                task->request = RES_REQUEST_STOP;
            }
        }
    } else if (active != -1) {
        task = Task_GetInline(active);
        if (Task_WaitIoInline(task) == 0 && task->request == RES_REQUEST_READ) {
            Task_ReadChunk(task);
        }
    }

    for (i = 0; i < res_queue.count; i++) {
        released = Task_GetInline(i);
        if (released->request == RES_REQUEST_RELEASE) {
            if (released->state == RES_TASK_READING || released->state == RES_TASK_READING_B) {
                if (Task_WaitIoInline(released) == 0) {
                    released->state = RES_TASK_FREE;
                    released->request = RES_REQUEST_NONE;
                    released->owner = -1;
                    if (res_io.close) {
                        res_io.close(released);
                    }
                }
            } else {
                released->state = RES_TASK_FREE;
                released->request = RES_REQUEST_NONE;
                released->owner = -1;
                if (res_io.close) {
                    res_io.close(released);
                }
            }
        }
    }

    for (k = 0; k < res_queue.count; k++) {
        pending = Task_GetInline(k);
        if (pending->request == RES_REQUEST_STOP) {
            if (pending->state == RES_TASK_READING) {
                if (Task_WaitIoInline(pending) == 0) {
                    pending->state = RES_TASK_WAITING;
                    pending->request = RES_REQUEST_NONE;
                }
            } else if (pending->state == RES_TASK_READING_B) {
                if (Task_WaitIoInline(pending) == 0) {
                    pending->state = RES_TASK_CHUNK_READY;
                }
            } else {
                pending->request = RES_REQUEST_NONE;
            }
        }
    }

    for (k = 0; k < res_queue.count; k++) {
        pending = Task_GetInline(k);
        if (pending->request == RES_REQUEST_CLOSE) {
            if (pending->state == RES_TASK_READ_DONE) {
                if (res_io.close) {
                    res_io.close(pending);
                }

                pending->state = RES_TASK_CLOSED;
                pending->request = RES_REQUEST_NONE;
                pending->remaining = 0;
            } else {
                pending->request = RES_REQUEST_NONE;
            }
        }
    }
}

static s32 Task_ReadChunk(ResTask *task) {
    if (task == NULL) {
        return -1;
    }

    if (task->buf == NULL) {
        return -1;
    }

    if (task->state != RES_TASK_READING) {
        return -1;
    }

    if (task->request != RES_REQUEST_READ) {
        return -1;
    }

    if (res_io.read != NULL) {
        if (res_io.read(task, 0x20000) != 0) {
            if (task->continuous != 0) {
                task->buf += 0x20000;
                task->remaining -= 0x20000;
            } else {
                task->buf = task->buf_start;
                task->remaining -= 0x20000;
                task->state = RES_TASK_READING_B;
                task->request = RES_REQUEST_STOP;
            }

            return 0;
        }

        if (res_io.close != NULL) {
            if (res_io.close(task) != 0) {
                task->state = RES_TASK_CLOSED;
            } else {
                task->state = RES_TASK_READ_DONE;
            }
        } else {
            task->state = RES_TASK_READ_DONE;
        }

        task->request = RES_REQUEST_NONE;
        task->remaining = 0;

        return 1;
    }

    return -1;
}

ResQueue res_queue;
ResIo res_io;
s32 res_queue_started;
