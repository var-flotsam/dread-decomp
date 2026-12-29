// Unit 99 (CTunableSoundSystemATK): sets a channel's target value, ramping to it over a duration.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/UnkSoundMgr.h"
#include "base/tunable/CTunable.h"
#include "game/UnkTU99.h"
#include "types.h"

void fn_71000fbe1c(UnkRampTable* self, s32 channel, f32 value, f32 duration) {
    fn_7100132cd0();
    f32 current = self->target[channel];
    bool above = current + -0.001f <= value;
    bool below = current + 0.001f >= value;
    bool unchanged = below & above;
    if (!(duration <= 0.0f)) {
        if (unchanged)
            return;
        self->target[channel] = value;
        self->slope[channel] = (value - self->start[channel]) / duration;
        self->dirty = true;
    } else {
        if (unchanged)
            return;
        self->target[channel] = value;
        self->start[channel] = value;
        self->slope[channel] = 0.0f;
        self->dirty = true;
    }
}
