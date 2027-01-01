// From unit 1728 of tools/tu_map.py (0x7100b892d4-0x7100b8bb94, no reflected class): an action's
// timeline (the layout src/game/CCutscene.cpp reads: its frame count at +0x24 and its tracks at
// +0x170) and the motion it applies between two times. The motion tracks each map a span of time
// onto a span of their own and give a transform for it; the transforms are chained, their
// translations scaled by the displacement and compute-delta tracks playing at the time, and the
// result goes to fn_7100714700 with the seconds between the two times. Before it, the two conversions
// between an animation's frames and seconds through its table of time keys, found by binary search:
// fn_7100b8af0c, and fn_7100b8aff0 back, rounded to hundredths. Holds fn_7100b8af0c, fn_7100b8aff0 and
// fn_7100b8b3bc.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <cmath>
#include <iterator>

#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkComputeDeltaEvent.h"
#include "game/UnkDisplacementEvent.h"
#include "game/UnkFrameSpan.h"
#include "game/UnkMotionMode.h"
#include "game/UnkTU1728.h"
#include "game/UnkTimeline.h"
#include "game/UnkTimelineEvent.h"
#include "game/UnkTimelineEventList.h"
#include "game/nn/time.h"
#include "types.h"

// A motion source: the transform for a span of its own time.
struct UnkMotionSource {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual bool vf_0x38(f32 from, f32 to, base::math::Matrix44* out, bool first, bool second);
};

static inline f32 Clamp(f32 x, f32 lo, f32 hi) {
    return x <= lo ? lo : (x >= hi ? hi : x);
}

// A motion track: the span of the timeline it covers, the span of its source's time it maps it
// onto (from `base`, `length` long) and the source.
struct UnkMotionTrack {
    UnkFrameSpan span;
    f32 base;
    f32 length;
    u8 pad_0x10[0x8];
    UnkMotionSource* source;
    u8 pad_0x20[0x8];
};
static_assert(sizeof(UnkMotionTrack) == 0x28, "UnkMotionTrack placeholder layout");

struct UnkMotionTracks {
    u8 pad_0x0[0x8];
    UnkMotionTrack* data;
    u32 count;
};

void fn_7100714700(f32 frames, void* target, const base::math::Matrix44* motion, UnkMotionMode mode);

// Walks the elements of an untyped array.
template <class T>
struct UnkArrayIter_lb8af0c {
    typedef std::random_access_iterator_tag iterator_category;
    typedef T value_type;
    typedef s64 difference_type;
    typedef T* pointer;
    typedef T& reference;
    void* address;

    T* get() const { return static_cast<T*>(address); }
    T& operator*() const { return *get(); }
    T& operator[](s64 n) const { return get()[n]; }
    UnkArrayIter_lb8af0c& operator++() {
        address = get() + 1;
        return *this;
    }
    UnkArrayIter_lb8af0c& operator+=(s64 n) {
        address = get() + n;
        return *this;
    }
    s64 operator-(const UnkArrayIter_lb8af0c& other) const { return get() - other.get(); }
};

// The table as it is stored: the address of its keys and how many there are.
struct UnkTimeKeyTable_lb8af0c {
    typedef UnkArrayIter_lb8af0c<UnkTimeKey> Iter;
    void* data;
    u32 count;

    Iter begin() { return {data}; }
    Iter end() { return {static_cast<UnkTimeKey*>(data) + count}; }
};

// The part of an animation's timing these conversions read.
struct UnkAnimClock_lb8af0c {
    u8 pad_0x0[0x24];
    s32 frame_count;
    f32 length;
    u8 pad_0x2c[0x2c];
    UnkTimeKeyTable_lb8af0c keys;  // 0x58
};

f32 fn_7100b8af0c(const UnkAnimTiming* timing, f32 frames) {
    if (frames == 0.0f)
        return 0.0f;
    auto* clock = reinterpret_cast<UnkAnimClock_lb8af0c*>(const_cast<UnkAnimTiming*>(timing));
    if ((f32)clock->frame_count == frames)
        return clock->length;
    UnkTimeKeyTable_lb8af0c& keys = clock->keys;
    if (keys.count == 1)
        return frames / GetTimeKeyAtGrowingWithDefaults(reinterpret_cast<UnkTimeKeys*>(&keys), 0)->frame_time;
    // The first key past `frames`; the one before it holds it.
    UnkTimeKeyTable_lb8af0c::Iter after =
        std::lower_bound(keys.begin(), keys.end(), frames,
                         [](const UnkTimeKey& key, f32 value) { return key.time <= value; });
    const UnkTimeKey& key = after[-1];
    return key.frame + (frames - key.time) / key.frame_time;
}

f32 fn_7100b8aff0(f32 seconds, const UnkAnimTiming* timing) {
    if (seconds == 0.0f)
        return 0.0f;
    auto* clock = reinterpret_cast<UnkAnimClock_lb8af0c*>(const_cast<UnkAnimTiming*>(timing));
    if (clock->length == seconds)
        return (f32)clock->frame_count;
    UnkTimeKeyTable_lb8af0c& keys = clock->keys;
    f32 frames;
    if (keys.count == 1) {
        frames = GetTimeKeyAtGrowingWithDefaults(reinterpret_cast<UnkTimeKeys*>(&keys), 0)->frame_time * seconds;
    } else {
        // The first key past `seconds`; the one before it holds it.
        UnkTimeKeyTable_lb8af0c::Iter after =
            std::lower_bound(keys.begin(), keys.end(), seconds,
                             [](const UnkTimeKey& key, f32 value) { return key.frame <= value; });
        const UnkTimeKey& key = after[-1];
        frames = key.time + (seconds - key.frame) * key.frame_time;
    }
    return roundf(frames * 100.0f) / 100.0f;
}

// Applies the motion of the tracks between times `from` and `to` (the motions `*flags` asks for
// and the timeline has) to `target`.
void fn_7100b8b3bc(UnkTimeline* self, void* target, UnkMotionTracks* tracks, const u32* flags, f32 from,
                   f32 to) {
    u32 f = *flags;
    u32 m = self->flags;
    bool first = (f & 2) && (m & 1);
    bool second = (f & 4) && (m & 2);
    if (!first && !second)
        return;
    base::math::Matrix44 motion = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
                          0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
    base::math::Matrix44 step;
    bool any = false;
    f32 t = from;
    UnkMotionTrack* end = tracks->data + tracks->count;
    for (UnkMotionTrack* track = tracks->data; track != end; ++track) {
        if (!(t >= track->span.start && t < track->span.end))
            continue;
        if (UnkMotionSource* source = track->source) {
            const f32 source_end = track->base + track->length;
            const f32 mapped_from = track->base + track->length * track->span.RatioAt(t);
            const f32 mapped_to = track->base + track->length * track->span.RatioAt(to);
            const f32 source_to = Clamp(mapped_to, track->base, source_end);
            const f32 source_from = Clamp(mapped_from, track->base, source_end);
            if (source->vf_0x38(source_from, source_to, &step, first, second)) {
                if (*flags & 2) {
                    bool scaled = false;
                    f32 k = 1.0f;
                    if (UnkDisplacementEvent* d = static_cast<UnkDisplacementEvent*>(
                            fn_710006bb80(t, &self->events, fn_7100d2f3c8(), self->frame_count))) {
                        k = d->scale;
                        scaled = true;
                    }
                    f32 x = 1.0f, y = 1.0f, z = 1.0f;
                    if (UnkComputeDeltaEvent* c = static_cast<UnkComputeDeltaEvent*>(
                            fn_710006bb80(t, &self->events, fn_7100d2d958(), self->frame_count))) {
                        x = c->x;
                        y = c->y;
                        z = c->z;
                        scaled = true;
                    }
                    if (scaled) {
                        step.m[3] = k * x * step.m[3];
                        step.m[7] = step.m[7] * (k * y);
                        step.m[11] = step.m[11] * (k * z);
                    }
                }
                base::math::CopyMatrix(&motion, fn_71000127c8(motion, step));
                any = true;
            }
        }
        t = track->span.end;
        if (!(t < to))
            break;
    }
    UnkMotionMode mode(first && any ? 2 : 0);
    if (second && any)
        mode.bits |= 4;
    const UnkAnimTiming* timing = reinterpret_cast<const UnkAnimTiming*>(self);
    f32 to_time = fn_7100b8af0c(timing, to);
    f32 from_time = fn_7100b8af0c(timing, from);
    fn_7100714700(to_time - from_time, target, &motion, mode);
}
