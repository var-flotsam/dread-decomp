// nn::atk unit 2772: brings an emitter's channels up to date: sets their priority, mix and pitch the first time, then
// updates each channel and switches its state when one is due.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAtkEmitter.h"
#include "game/UnkTU2772.h"
#include "game/UnkTU99.h"
#include "types.h"

struct UnkAtkRamp_b0148;
struct UnkAtkEmitter_l22e6f0;
struct UnkAtkMixParams_l22e6f0;

f32 fn_710121535c(UnkAtkRamp_b0148* self);
void fn_710122e0c4(UnkAtkEmitter_b0147* self, UnkAtkMixTable_l22d048* out, const UnkAtkMixParams_l22d048* params,
                   UnkAtkVoice_l22db9c* voice, s32 channel, u32 output);
void fn_710122e6f0(UnkAtkEmitter_l22e6f0* self, UnkAtkMixTable_l22d048* out, s32 bus,
                   const UnkAtkMixParams_l22e6f0* params, UnkAtkVoice_l22db9c* voice,
                   const UnkAtkMixTable_l22d048* sends);
void fn_7101230400(UnkAtkEmitterChannel_l22d048* channel);
void fn_7101230368(UnkAtkEmitterChannel_l22d048* channel, u32 state);

static inline void SetPriority(UnkAtkEmitter_b0147* self) {
    for (s32 i = 0; i < self->channel_count; ++i)
        self->channels[i].priority = self->priority;
}

static inline void SetMix(UnkAtkEmitter_b0147* self) {
    for (s32 i = 0; i < self->channel_count; ++i) {
        UnkAtkMixTable_l22d048 sends;
        fn_710122e0c4(self, &sends, &self->mix, self->voice, i, 0);
        UnkAtkMixTable_l22d048 output = {};
        fn_710122e6f0(reinterpret_cast<UnkAtkEmitter_l22e6f0*>(self), &output, 0,
                      reinterpret_cast<const UnkAtkMixParams_l22e6f0*>(&self->mix), self->voice, &sends);
        self->channels[i].output = output;
    }
}

static inline void SetPitch(UnkAtkEmitter_b0147* self) {
    const f32 pitch = self->pitch * fn_710121535c(static_cast<UnkAtkRamp_b0148*>(fn_71001039f8()));
    for (s32 i = 0; i < self->channel_count; ++i)
        self->channels[i].pitch = pitch;
}

static inline void SetState(UnkAtkEmitter_b0147* self, u32 state) {
    for (s32 i = 0; i < self->channel_count; ++i)
        fn_7101230368(&self->channels[i], state);
}

enum UnkAtkCommand_l22d3bc { kNone, kState0, kState2 };

void fn_710122d3bc(UnkAtkEmitter_b0147* self) {
    if (!self->field_0x1d8)
        return;

    UnkAtkCommand_l22d3bc command = kNone;
    if (self->dirty & UnkAtkEmitter_b0147::DirtyFlag_0x1) {
        if (self->active && !self->field_0x1da) {
            SetPriority(self);
            SetMix(self);
            SetPitch(self);
            command = kState0;
            self->field_0x1da = true;
            self->dirty &= ~(UnkAtkEmitter_b0147::DirtyFlag_0x1 | UnkAtkEmitter_b0147::DirtyFlag_Priority |
                             UnkAtkEmitter_b0147::DirtyFlag_Mix);
        }
    }
    if (self->field_0x1da && (self->dirty & UnkAtkEmitter_b0147::DirtyFlag_0x2) && self->active) {
        command = self->field_0x1db ? kState2 : kState0;
        self->field_0x1dc = self->field_0x1db;
        self->dirty &= ~UnkAtkEmitter_b0147::DirtyFlag_0x2;
    }

    for (s32 i = 0; i < self->channel_count; ++i)
        fn_7101230400(&self->channels[i]);

    switch (command) {
    case kState2:
        SetState(self, 2);
        break;
    case kState0:
        SetState(self, 0);
        break;
    default:
        break;
    }
}
