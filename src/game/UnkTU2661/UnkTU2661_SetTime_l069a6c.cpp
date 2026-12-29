// build-flags: debug-info
// Unit 2661 (CCutscene::CTunableCutscene): moves a cutscene to a time, snapped to a whole frame: either straight
// there, or from take to take, looping or holding the takes that ask for it; then tells the camera how far into
// the take it is.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include <algorithm>

#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1134.h"
#include "game/UnkTU2661.h"
#include "../../game_s7/UnkIter.h"
#include "types.h"

struct UnkCutscene_l0694f4;
struct UnkCutscene_l06a9cc;
struct UnkCutsceneView_b52;
struct UnkObj_7101066878;
struct UnkTake_l06a9cc;
void CCutscene_ApplyTimeToActorsAndTrack(UnkCutsceneView_b52* self, bool flag, f32 time);
void fn_7101066878(UnkObj_7101066878* self, f32 time, bool flag, bool flag2);
void fn_710106a9cc(UnkCutscene_l06a9cc* self, const UnkTake_l06a9cc* take, bool set_frame);
void fn_710070d794(UnkTrack* track, f32 frame);
void fn_710119a4fc(void* director);

// The main animation track's name, hashed.
static const u64 kActorTrack = 0xf4061ff25a2163d6;

// Whether two times are the same but for rounding.
static inline bool IsSameTime(f32 time, f32 target) {
    const f32 before = time - 1e-5f;
    const f32 after = time + 1e-5f;
    const bool not_before = after >= target;
    const bool not_after = before <= target;
    return not_before && not_after;
}

static inline bool Differs(f32 time, f32 target) {
    return !IsSameTime(time, target);
}

static inline f32 SnapTo(f32 time, f32 target) {
    return Differs(time, target) ? time : target;
}

static inline bool IsNearZero(f32 value) {
    return value - 0.001f <= 0.0f && value + 0.001f >= 0.0f;
}

static inline bool IsNearFrame(f32 value, f32 target) {
    return value - 0.01f <= target && value + 0.01f >= target;
}

static inline f32 RoundToHundredths(f32 value) {
    const f32 scaled = value * 100.0f;
    return roundf(scaled) / 100.0f;
}

// Rounds a time up to the next whole frame when it is within a hundredth of a frame of it.
static inline f32 SnapToFrame(f32 seconds) {
    const f32 frames = RoundToHundredths(seconds * 30.0f);
    const f32 whole = ceilf(frames);
    const f32 snapped = (IsNearFrame(frames, whole) ? whole : frames) * (1.0f / 30.0f);
    return snapped;
}

static inline f32 FrameTime(s32 frame) {
    return SnapToFrame(static_cast<f32>(frame) * (1.0f / 30.0f));
}

static inline f32 Min(f32 a, f32 b) {
    return a <= b ? a : b;
}

static inline f32 Clamp(f32 value, f32 low, f32 high) {
    if (value <= low)
        return low;
    return value >= high ? high : value;
}

struct UnkTakeDef_l069a6c {
    u8 pad_0x0[0x8];
    s32 length;  // in frames
};

struct UnkTake_l069a6c {
    UnkTakeDef_l069a6c* def;
    s32 kind;   // 0x8: 1 loops, 2 holds its end
    s32 frame;  // 0xc
    void* shot;

    f32 Start() const { return FrameTime(frame); }
    f32 End() const { return FrameTime(frame + def->length); }
    bool Contains(f32 time) const { return Start() <= time && End() > time; }
};
static_assert(sizeof(UnkTake_l069a6c) == 0x18, "UnkTake_l069a6c layout");

struct UnkTakeList_l069a6c {
    UnkTake_l069a6c* data;
    u32 count;

    using Iter = UnkIter<const UnkTake_l069a6c>;
    Iter begin() const { return {data}; }
    Iter end() const { return {data + count}; }
    Iter Find(f32 time) const {
        return std::find_if(begin(), end(), [time](const UnkTake_l069a6c& take) { return take.Contains(time); });
    }
    const UnkTake_l069a6c& operator[](u32 i) const { return data[i]; }
    const UnkTake_l069a6c* Last() const {
        const UnkTake_l069a6c* end = &data[count];
        return count ? &end[-1] : end;
    }
    const UnkTake_l069a6c* At(f32 time) const {
        const Iter take = Find(time);
        return take == end() ? Last() : take.p;
    }
};

struct UnkActor_l069a6c {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
};

struct UnkActorSlot_l069a6c {
    u8 pad_0x0[0x18];
    UnkActor_l069a6c* actor;  // 0x18
    u8 pad_0x20[0x10];
};
static_assert(sizeof(UnkActorSlot_l069a6c) == 0x30, "UnkActorSlot_l069a6c layout");

struct UnkTakeCamera_l069a6c {
    u8 pad_0x0[0x2c4];
    f32 take_time;  // 0x2c4
};

struct UnkCameraRef_l069a6c {
    u8 pad_0x0[0x10];
    UnkTakeCamera_l069a6c* camera;  // 0x10
};

struct UnkCutscene_l069a6c {
    u8 pad_0x0[0x118];
    f32 frame_time;  // 0x118
    u8 pad_0x11c[0xc];
    UnkTakeList_l069a6c takes;  // 0x128
    u8 pad_0x138[0x18];
    UnkActorSlot_l069a6c* actors;  // 0x150
    u32 actor_count;               // 0x158
    u8 pad_0x15c[0x1c];
    const UnkTake_l069a6c* current;  // 0x178
    u8 track[0x330];                 // 0x180, the cutscene's own track
    s32 state;                       // 0x4b0
    s32 mode;                        // 0x4b4: 1 starts over at the end, 3 holds
    s32 frame_count;                 // 0x4b8
    f32 time;                        // 0x4bc
    u8 pad_0x4c0[0x38];
    UnkCameraRef_l069a6c* camera;  // 0x4f8

    f32 Length() const {
        const f32 frames = static_cast<f32>(frame_count);
        return frame_time * frames;
    }
    // Whether the take that is playing is the last one.
    bool AtLast() const { return takes.count != 0 && current == &takes[takes.count - 1]; }
    UnkTrack* Track() { return reinterpret_cast<UnkTrack*>(track); }
};
static_assert(__builtin_offsetof(UnkCutscene_l069a6c, current) == 0x178, "UnkCutscene_l069a6c layout");
static_assert(__builtin_offsetof(UnkCutscene_l069a6c, state) == 0x4b0, "UnkCutscene_l069a6c layout");
static_assert(__builtin_offsetof(UnkCutscene_l069a6c, camera) == 0x4f8, "UnkCutscene_l069a6c layout");

static inline void SetTake(UnkCutscene_l069a6c* self, const UnkTake_l069a6c* take, bool set_frame) {
    fn_710106a9cc(reinterpret_cast<UnkCutscene_l06a9cc*>(self), reinterpret_cast<const UnkTake_l06a9cc*>(take),
                  set_frame);
}

static inline void SetFrame(UnkCutscene_l069a6c* self, f32 frame) {
    UnkActorSlot_l069a6c* end = self->actors + self->actor_count;
    for (UnkActorSlot_l069a6c* slot = self->actors; slot != end; ++slot) {
        if (void* animation = slot->actor->animation)
            fn_710070d794(CAnimationComponent_FindTrackByNameHash(animation, kActorTrack), frame);
    }
    fn_710070d794(self->Track(), frame);
}

// Moves to a time of the take, no further than the cutscene's end, and applies it.
static inline void Play(UnkCutscene_l069a6c* self, f32 time) {
    self->time = SnapTo(time, self->Length());
    CCutscene_ApplyTimeToActorsAndTrack(reinterpret_cast<UnkCutsceneView_b52*>(self), true, self->time);
}

// CCutscene_ApplyTimeToActorsAndTrack without its flag.
static inline void ApplyTime(UnkCutscene_l069a6c* self, f32 time) {
    if (self->mode == 3 || (self->current && self->current->kind == 2))
        time += -1e-5f;
    for (UnkActorSlot_l069a6c *it = self->actors, *end = it + self->actor_count; it != end; ++it)
        fn_7101066878(reinterpret_cast<UnkObj_7101066878*>(it), time, false, self->state != 3);
    if (!fn_710070d500(self->Track()))
        return;
    reinterpret_cast<void (*)(UnkTrack*, f32, bool, bool)>(&fn_710070d874)(self->Track(), time, false,
                                                                           self->state != 3);
    fn_710106b2bc(reinterpret_cast<UnkCutscene*>(self), time);
}

void fn_7101069a6c(UnkCutscene_l0694f4* cutscene, f32 time, bool seek, bool advance) {
    UnkCutscene_l069a6c* self = reinterpret_cast<UnkCutscene_l069a6c*>(cutscene);
    if (self->takes.count == 0) {
        self->time = 0.0f;
        return;
    }

    time = SnapToFrame(time);
    if (!advance) {
        const UnkTake_l069a6c* take = self->takes.At(time);
        SetFrame(self, static_cast<f32>(take->frame));
        const f32 length = self->Length();
        time = time <= 0.0f ? 0.0f : Min(length, time);
        self->time = SnapTo(time, self->Length());
        ApplyTime(self, time);
        SetTake(self, take, false);
    } else {
        f32 target;
        if (!seek && self->mode == 1)
            target = fmaxf(time, 0.0f);
        else
            target = Clamp(SnapTo(time, self->Length()), 0.0f, self->Length());
        f32 left = target - self->time;

        if (seek) {
            while (!IsNearZero(left) && left > 0.0f) {
                const f32 next = left + self->time;
                const f32 end = self->current->End();
                if (next < end && !IsSameTime(next, end)) {
                    left = 0.0f;
                    Play(self, next);
                } else {
                    left = SnapTo(left - (end - self->time), 0.0f);
                    Play(self, end);
                }
                SetTake(self, self->takes.At(self->time), false);
            }
        } else {
            while (left > 0.0f) {
                const UnkTake_l069a6c* take = self->current;
                const f32 end = take->End();
                const f32 next = left + self->time;
                if (next < end && !IsSameTime(next, end)) {
                    Play(self, next);
                    break;
                }
                const bool holds = self->mode == 3 || take->kind == 2;
                const bool loops = take->kind == 1;
                if (!holds && !loops) {
                    if (!self->AtLast() || self->mode == 1)
                        fn_710119a4fc(g_unk_7101d47330);
                }
                left = SnapTo(left - (end - self->time), 0.0f);
                Play(self, end);
                if (holds)
                    break;
                if (loops) {
                    self->time = self->current->Start();
                    SetFrame(self, self->time);
                } else if (self->current && self->AtLast()) {
                    if (self->mode != 1)
                        break;
                    self->time = 0.0f;
                    SetTake(self, self->takes.data, true);
                } else {
                    SetTake(self, self->takes.At(self->time), false);
                }
            }
        }
    }
    if (self->current)
        self->camera->camera->take_time = self->time - self->current->Start();
}
