// nn::atk unit 2772: pushes an emitter's changed parameters (priority, pitch, output gains, low-pass filter and
// the rest) to each of its channels, clearing each dirty flag as it goes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAtkEmitter.h"
#include "game/UnkTU2772.h"
#include "game/UnkTU99.h"
#include "types.h"

struct UnkAtkRamp_b0148;
struct UnkAtkChannelArray_o0319;

f32 fn_710121535c(UnkAtkRamp_b0148* self);
u16 fn_710122af68(f32 frequency);
void fn_710122d314(UnkAtkChannelArray_o0319* self);
void fn_710122e0c4(UnkAtkEmitter_b0147* self, UnkAtkMixTable_l22d048* out, const UnkAtkMixParams_l22d048* params,
                   UnkAtkVoice_l22db9c* voice, s32 channel, u32 output);
struct UnkAtkEmitter_l22e6f0;
struct UnkAtkMixParams_l22e6f0;
void fn_710122e6f0(UnkAtkEmitter_l22e6f0* self, UnkAtkMixTable_l22d048* out, s32 bus,
                   const UnkAtkMixParams_l22e6f0* params, UnkAtkVoice_l22db9c* voice,
                   const UnkAtkMixTable_l22d048* sends);
void fn_7101230480(UnkAtkEmitterChannel_l22d048* channel, bool enabled, u16 frequency);

void fn_710122d048(UnkAtkEmitter_b0147* self) {
    if (!self->active)
        return;

    if (self->dirty & UnkAtkEmitter_b0147::DirtyFlag_Priority) {
        for (s32 i = 0; i < self->channel_count; ++i)
            self->channels[i].priority = self->priority;
        self->dirty &= ~UnkAtkEmitter_b0147::DirtyFlag_Priority;
    }

    if (self->dirty & UnkAtkEmitter_b0147::DirtyFlag_Pitch) {
        const f32 pitch = self->pitch * fn_710121535c(static_cast<UnkAtkRamp_b0148*>(fn_71001039f8()));
        for (s32 i = 0; i < self->channel_count; ++i)
            self->channels[i].pitch = pitch;
        self->dirty &= ~UnkAtkEmitter_b0147::DirtyFlag_Pitch;
    }

    if (self->dirty & UnkAtkEmitter_b0147::DirtyFlag_Mix) {
        for (s32 i = 0; i < self->channel_count; ++i) {
            UnkAtkMixTable_l22d048 sends;
            fn_710122e0c4(self, &sends, &self->mix, self->voice, i, 0);
            UnkAtkMixTable_l22d048 output = {};
            fn_710122e6f0(reinterpret_cast<UnkAtkEmitter_l22e6f0*>(self), &output, 0,
                          reinterpret_cast<const UnkAtkMixParams_l22e6f0*>(&self->mix), self->voice, &sends);
            self->channels[i].output = output;
        }
        self->dirty &= ~UnkAtkEmitter_b0147::DirtyFlag_Mix;
    }

    if (self->dirty & UnkAtkEmitter_b0147::DirtyFlag_LowPass) {
        const u16 frequency = fn_710122af68(self->low_pass);
        for (s32 i = 0; i < self->channel_count; ++i) {
            // Sixteen kilohertz and up leaves the sound as it is.
            if (frequency >= 16000)
                fn_7101230480(&self->channels[i], false, 0);
            else
                fn_7101230480(&self->channels[i], true, frequency);
        }
        self->dirty &= ~UnkAtkEmitter_b0147::DirtyFlag_LowPass;
    }

    if (self->dirty & UnkAtkEmitter_b0147::DirtyFlag_BandPass) {
        fn_710122d314(reinterpret_cast<UnkAtkChannelArray_o0319*>(self));
        self->dirty &= ~UnkAtkEmitter_b0147::DirtyFlag_BandPass;
    }
}
