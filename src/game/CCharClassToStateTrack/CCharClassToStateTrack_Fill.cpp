// CCharClassToStateTrack (unit 2476 of tools/tu_map.py, the name from reflection): fills an
// ActionInsertRequest from the track. The target state's hash (+0x18) as the action, then as the start
// either one of two global settings (by the mode at +0x24, when +0x20 is set) or an absolute start at
// the frame count (+0x28); insert flag 2 when +0x2c is set, and the duration (+0x30) in seconds as the
// time when it is not negative.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/ActionInsertRequest.h"
#include "game/UnkTU1730.h"
#include "types.h"

struct UnkTrackStateName {
    u8 unk_0x0[0x30];
    u64 hash;
};

struct UnkToStateTrack {
    u8 unk_0x0[0x18];
    UnkTrackStateName* state;
    bool bMaintainFrame;
    u8 pad_0x21[0x3];
    s32 eMaintainFrameMode;
    s32 frames;
    bool flag;
    u8 pad_0x2d[0x3];
    f32 duration;
};

// A time of `value` seconds.
static inline AnimTime Seconds(f32 value) {
    return {value, kAnimTimeSeconds};
}

void fn_7100d2a9bc(UnkToStateTrack* self, ActionInsertRequest* out) {
    out->action = self->state->hash;
    if (self->bMaintainFrame) {
        const AnimTimeRef* start = self->eMaintainFrameMode == 1 ? &g_anim_time_ref_from_playing_frames
                                                                  : &g_anim_time_ref_from_playing_fraction;
        out->start = *start;
    } else {
        s32 frames = self->frames;
        out->start.origin = kAnimTimeAbsolute;
        out->start.unit = kAnimTimeFrames;
        out->start.value = (f32)frames;
    }
    if (self->flag)
        out->insertFlags.bits |= 2;
    f32 duration = self->duration;
    if (duration >= 0.0f) {
        out->time = {kNoBoneMask, Seconds(duration)};
    }
}
