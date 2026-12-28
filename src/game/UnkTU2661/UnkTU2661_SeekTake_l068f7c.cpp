// Unit 2661 (CCutscene::CTunableCutscene): while the cutscene plays, seeks to the start of the take with the
// given id (rounded up to a whole frame it is close to), and starts the cutscene when that is past its end.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "game/UnkTU2661.h"
#include "types.h"

using base::global::CStrId;

struct UnkCutscene_l0694f4;
struct UnkCutscene_l06a57c;

struct UnkTakeDef_l068f7c {
    CStrId id;
};

struct UnkTake_l068f7c {
    UnkTakeDef_l068f7c* take;
    u8 pad_0x8[0x4];
    s32 frame;  // 0xc
    u8 pad_0x10[0x8];

    f32 Time() const { return static_cast<f32>(frame) * (1.0f / 30.0f); }
};
static_assert(sizeof(UnkTake_l068f7c) == 0x18, "layout");

struct UnkTakes_l068f7c {
    UnkTake_l068f7c* data;
    u32 count;

    UnkTake_l068f7c* begin() const { return data; }
    UnkTake_l068f7c* end() const { return data + count; }
};

struct UnkCutscene_l068f7c {
    u8 pad_0x0[0x118];
    f32 frame_time;  // 0x118
    u8 pad_0x11c[0xc];
    UnkTakes_l068f7c takes;  // 0x128
    u8 pad_0x138[0x378];
    s32 state;       // 0x4b0
    s32 mode;        // 0x4b4
    s32 end_frame;   // 0x4b8
    f32 time;        // 0x4bc

    f32 EndTime() const { return frame_time * static_cast<f32>(end_frame); }
    bool IsPlaying() const { return static_cast<u32>(state - 1) < 4 || state == 6; }
};
static_assert(__builtin_offsetof(UnkCutscene_l068f7c, state) == 0x4b0, "layout");

static inline bool IsNear_l068f7c(f32 value, f32 target, f32 margin) {
    return value - margin <= target && value + margin >= target;
}

// `value`, or `target` when they are within `margin` of each other.
static inline f32 SnapTo_l068f7c(f32 value, f32 target, f32 margin) {
    return value - margin <= target && value + margin >= target ? target : value;
}

static inline f32 RoundToHundredths_l068f7c(f32 value) {
    return roundf(value * 100.0f) / 100.0f;
}

// Rounds a time up to the next whole frame when it is within a hundredth of a frame of it.
static inline f32 SnapToFrame_l068f7c(f32 seconds) {
    const f32 frames = RoundToHundredths_l068f7c(seconds * 30.0f);
    const f32 whole = ceilf(frames);
    return (IsNear_l068f7c(frames, whole, 0.01f) ? whole : frames) * (1.0f / 30.0f);
}

static inline bool HasId_l068f7c(const UnkTake_l068f7c& take, const CStrId& id) {
    return take.take->id.data == id.data;
}

static inline UnkTake_l068f7c* FindTake_l068f7c(const UnkTakes_l068f7c& takes, const CStrId& id) {
    UnkTake_l068f7c* it = takes.begin();
    if (it != takes.end() && !HasId_l068f7c(*it, id)) {
        do {
            ++it;
        } while (it != takes.end() && !HasId_l068f7c(*it, id));
    }
    return it;
}

static inline void Seek_l068f7c(UnkCutscene_l068f7c* self, f32 time) {
    if (!self->IsPlaying())
        return;
    fn_7101069a6c(reinterpret_cast<UnkCutscene_l0694f4*>(self), time, true, false);
    if (self->state == 4)
        self->state = 2;
    s32 state = self->state;
    s32 mode = self->mode;
    if (state == 6 || mode != 1) {
        if (SnapTo_l068f7c(self->time, self->EndTime(), 1e-05f) >= self->EndTime())
            fn_710106a57c(reinterpret_cast<UnkCutscene_l06a57c*>(self));
    }
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7101068f7c(void* object, void* arg) {
    UnkCutscene_l068f7c* self = static_cast<UnkCutscene_l068f7c*>(object);
    if (!self->IsPlaying())
        return;
    UnkTake_l068f7c* take = FindTake_l068f7c(self->takes, *static_cast<const CStrId*>(arg));
    if (take == self->takes.end())
        return;
    Seek_l068f7c(self, SnapToFrame_l068f7c(take->Time()));
}
