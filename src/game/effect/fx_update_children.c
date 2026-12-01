#include "game/fx.h"

void Fx_EvalTrackB(s8 *, FxEmitter *, f32);
s32 Fx_SpawnBurst(FxParticle *, s32, FxInstance *, FxEmitter *, FxSample *, FxNode *, s32);

static inline u16 childSpawnCount(s32 frame, s32 period, f32 rate, u8 loop, s32 emitted) {
    s32 count;
    f32 periodFrames;

    if (rate == 0.0f) {
        return 0;
    }
    if (!loop) {
        if (rate <= (f32)emitted) {
            return 0;
        }
        if (period < frame) {
            return 0;
        }
    }
    if (0.0f < rate && rate <= 1.0f && emitted == 0) {
        return 1;
    }
    periodFrames = period;
    if (rate < periodFrames) {
        s32 interval = (s32)(periodFrames / rate);

        /* Schedule the next child relative to the start of this period. */
        emitted -= rate * (f32)(frame / period);
        count = (s32)((u32)interval * (u32)emitted) <= frame % period;
    } else if (frame % period < (s32)rate % period) {
        count = (s32)(1.0f + rate / periodFrames);
    } else {
        count = (s32)(rate / periodFrames);
    }
    return count;
}

void Fx_UpdateChildren(FxInstance *manager, s32 index, f32 dt) {
    FxNode *channel;
    FxEmitter *track;
    FxSample *sample;
    FxSample evaluated;
    s32 count;
    s32 remaining;

    channel = &manager->nodes[index];
    track = manager->emitters[index];
    if (track->curveMask != 0) {
        evaluated = channel->sample;
        sample = &evaluated;
        Fx_EvalTrackB((s8 *)(&evaluated), (FxEmitter *)(track), manager->time);
    } else {
        sample = &channel->sample;
    }
    count = childSpawnCount((s32)(30.0f * manager->time), track->period,
            sample->rate * manager->rateScale, track->x7 & 1, (s32)channel->emitted);
    channel->emitted += (f32)count;
    remaining = Fx_SpawnBurst(NULL, count, manager, track, sample, channel, index);
    if (remaining) {
        channel->emitted -= (f32)remaining;
    }
    if (manager->nodes[index].next != 0) {
        Fx_UpdateChildren(manager, manager->nodes[index].next, dt);
    }
}

void Fx_UpdateChildrenEx(FxParticle *owner, s32 index, s32 depth, f32 dt) {
    FxInstance *manager;
    FxNode *channel;
    FxEmitter *track;
    FxSample *sample;
    FxSample evaluated;
    s32 count;
    s32 remaining;

    manager = owner->inst;
    channel = &manager->nodes[index];
    track = manager->emitters[index];
    if (track->curveMask != 0) {
        evaluated = channel->sample;
        sample = &evaluated;
        Fx_EvalTrackB((s8 *)(&evaluated), (FxEmitter *)(track), owner->time);
    } else {
        sample = &channel->sample;
    }
    count = childSpawnCount((s32)(30.0f * owner->time), track->period,
            sample->rate * manager->rateScale, track->x7 & 1, owner->emitted[depth]);
    owner->emitted[depth] += count;
    remaining = Fx_SpawnBurst(owner, count, manager, track, sample, channel, index);
    if (remaining) {
        owner->emitted[depth] -= remaining;
    }
    if (manager->nodes[index].next != 0) {
        Fx_UpdateChildrenEx(owner, manager->nodes[index].next, depth + 1, dt);
    }
}
