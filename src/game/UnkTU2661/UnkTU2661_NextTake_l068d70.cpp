// build-flags: debug-info
// Unit 2661 (CCutscene::CTunableCutscene): while the cutscene plays, seeks just past the start of the take after
// the current one (the first after the last), and starts the cutscene when that is past its end.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "game/UnkTU2661.h"
#include "types.h"

using base::global::CStrId;

struct UnkCutscene_l0694f4;
struct UnkCutscene_l06a57c;

struct UnkTakeDef_l068d70 {
    CStrId id;
};

struct UnkTake_l068d70 {
    UnkTakeDef_l068d70* take;
    u8 pad_0x8[0x4];
    s32 frame;  // 0xc
    u8 pad_0x10[0x8];

    f32 Time() const { return static_cast<f32>(frame) * (1.0f / 30.0f); }
};
static_assert(sizeof(UnkTake_l068d70) == 0x18, "layout");

struct UnkTakes_l068d70 {
    UnkTake_l068d70* data;
    u32 count;

    UnkTake_l068d70* begin() const { return data; }
    UnkTake_l068d70* end() const { return data + count; }
    UnkTake_l068d70& operator[](u32 index) const { return data[index]; }
};

struct UnkCutscene_l068d70 {
    u8 pad_0x0[0x118];
    f32 frame_time;  // 0x118
    u8 pad_0x11c[0xc];
    UnkTakes_l068d70 takes;  // 0x128
    u8 pad_0x138[0x40];
    UnkTake_l068d70* current;  // 0x178
    u8 pad_0x180[0x330];
    s32 state;       // 0x4b0
    s32 mode;        // 0x4b4
    s32 end_frame;   // 0x4b8
    f32 time;        // 0x4bc

    f32 EndTime() const { return frame_time * static_cast<f32>(end_frame); }
    bool IsPlaying() const { return static_cast<u32>(state - 1) < 4 || state == 6; }
};
static_assert(__builtin_offsetof(UnkCutscene_l068d70, state) == 0x4b0, "layout");

static inline bool IsNear_l068d70(f32 value, f32 target, f32 margin) {
    return value - margin <= target && value + margin >= target;
}

// `value`, or `target` when they are within `margin` of each other.
static inline f32 SnapTo_l068d70(f32 value, f32 target, f32 margin) {
    return value - margin <= target && value + margin >= target ? target : value;
}

static inline f32 RoundToHundredths_l068d70(f32 value) {
    const f32 scaled = value * 100.0f;
    return roundf(scaled) / 100.0f;
}

static inline bool IdIs_l068d70(const CStrId& id, const UnkTake_l068d70& take) {
    return id.data == take.take->id.data;
}

// Rounds a time up to the next whole frame when it is within a hundredth of a frame of it.
static inline f32 SnapToFrame_l068d70(f32 seconds) {
    const f32 frames = RoundToHundredths_l068d70(seconds * 30.0f);
    const f32 whole = ceilf(frames);
    return (IsNear_l068d70(frames, whole, 0.01f) ? whole : frames) * (1.0f / 30.0f);
}

static inline UnkTake_l068d70* FindTake_l068d70(const UnkTakes_l068d70& takes, const CStrId& id) {
    UnkTake_l068d70* it = takes.begin();
    if (it != takes.end() && !IdIs_l068d70(id, *it)) {
        do {
            ++it;
        } while (it != takes.end() && !IdIs_l068d70(id, *it));
    }
    return it;
}

// The index of the take with the given take's id, or the count when there is none.
static inline u32 IndexOfTake_l068d70(const UnkTakes_l068d70& takes, const UnkTake_l068d70& take) {
    return FindTake_l068d70(takes, take.take->id) - takes.begin();
}

// The take after the current one; the first after the last.
static inline UnkTake_l068d70* NextTake_l068d70(const UnkCutscene_l068d70* self) {
    if (self->current && self->takes.count != 0 && self->current == &self->takes[self->takes.count - 1])
        return &self->takes[0];
    return &self->takes[IndexOfTake_l068d70(self->takes, *self->current) + 1];
}

// A hundredth of a second past `time`, in hundredths of a frame.
static inline f32 TimeInto_l068d70(f32 time) {
    return RoundToHundredths_l068d70((time + 0.01f) * 30.0f) / 30.0f;
}

static inline void Seek_l068d70(UnkCutscene_l068d70* self, f32 time) {
    if (!self->IsPlaying())
        return;
    fn_7101069a6c(reinterpret_cast<UnkCutscene_l0694f4*>(self), time, true, false);
    if (self->state == 4)
        self->state = 2;
    s32 state = self->state;
    s32 mode = self->mode;
    if (state == 6 || mode != 1) {
        if (SnapTo_l068d70(self->time, self->EndTime(), 1e-05f) >= self->EndTime())
            fn_710106a57c(reinterpret_cast<UnkCutscene_l06a57c*>(self));
    }
}

void fn_7101068d70(UnkCutscene_l068d70* self) {
    if (!self->IsPlaying())
        return;
    if (UnkTake_l068d70* take = NextTake_l068d70(self))
        Seek_l068d70(self, TimeInto_l068d70(SnapToFrame_l068d70(take->Time())));
}
