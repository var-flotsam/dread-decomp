// Unit 2206 (CActionInstance): applies an action instance's motion between two points of its span:
// the motion player gives the transform, its translation is scaled by the timeline's displacement and
// compute-delta events, and the result goes to fn_7100714700.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkTimeline.h"
#include "game/UnkTimelineEvent.h"
#include "game/UnkTimelineEventList.h"
#include "game/nn/time.h"
#include "types.h"

struct UnkAnimTiming;

// A displacement event (CCharClassTweakDisplacementTrack): the translation's scale.
struct UnkDisplacementEvent : UnkTimelineEvent {
    f32 scale;
};
// A compute-delta event (CCharClassTweakComputeDeltaTrack): a scale per axis.
struct UnkComputeDeltaEvent : UnkTimelineEvent {
    f32 x;
    f32 y;
    f32 z;
};

// Which motions were applied (bit 1: the first, bit 2: the second).
struct UnkMotionMode {
    u32 bits;

    explicit UnkMotionMode(u32 b) : bits(b) {}
    UnkMotionMode(const UnkMotionMode& other) : bits(other.bits) {}
};
inline u32 MotionModeBits(bool first, bool second) {
    u32 bits = first ? 2 : 0;
    if (second)
        bits |= 4;
    return bits;
}

void fn_7100714700(f32 frames, void* target, const base::math::Matrix44* motion, const UnkMotionMode* mode);
f32 fn_7100b8af0c(f32 frames, const UnkAnimTiming* timing);

struct UnkMotionPlayer {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual bool vf_0x78(base::math::Matrix44* out, bool first, bool second);
};

// The timeline's event of class `cls` at `frame`, or null.
inline UnkTimelineEvent* FindEvent(UnkTimeline* timeline, f32 frame, const base::reflection::CClass* cls) {
    return fn_710006bb80(frame, &timeline->events, cls, timeline->frame_count);
}

struct UnkFrameSpan {
    f32 start;
    f32 end;

    f32 At(f32 ratio) const { return start + (end - start) * ratio; }
};

struct UnkMotionAction {
    u8 pad_0x0[0x10];
    UnkTimeline* timeline;  // 0x10
    u8 pad_0x18[0xa0];
    UnkFrameSpan* span;  // 0xb8
    UnkMotionPlayer* player;  // 0xc0
};
static_assert(__builtin_offsetof(UnkMotionAction, player) == 0xc0, "");

inline void SetIdentity(base::math::Matrix44* out) {
    for (s32 i = 0; i < 16; i++)
        out->m[i] = 0.0f;
    out->m[15] = 1.0f;
    out->m[10] = 1.0f;
    out->m[5] = 1.0f;
    out->m[0] = 1.0f;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100c9714c(UnkMotionAction* self, void* target, const u32* flags, f32 from_ratio, f32 to_ratio) {
    u32 wanted = *flags;
    u32 has = self->timeline->flags;
    bool first = (wanted & 2) && (has & 1);
    bool second = (wanted & 4) && (has & 2);
    base::math::Matrix44 motion;
    bool ok = self->player->vf_0x78(&motion, first, second);
    const UnkFrameSpan* span = self->span;
    f32 from = span->At(from_ratio);
    f32 to = span->At(to_ratio);
    if (!ok) {
        SetIdentity(&motion);
    } else if (first) {
        bool scaled = false;
        f32 k = 1.0f;
        if (UnkDisplacementEvent* d = static_cast<UnkDisplacementEvent*>(
                FindEvent(self->timeline, from, fn_7100d2f3c8()))) {
            k = d->scale;
            scaled = true;
        }
        base::math::Vector3 delta(1.0f, 1.0f, 1.0f);
        if (UnkComputeDeltaEvent* c = static_cast<UnkComputeDeltaEvent*>(
                FindEvent(self->timeline, from, fn_7100d2d958()))) {
            delta.x = c->x;
            delta.y = c->y;
            delta.z = c->z;
            scaled = true;
        }
        if (scaled) {
            motion.m[3] = k * delta.x * motion.m[3];
            motion.m[7] = k * delta.y * motion.m[7];
            motion.m[11] = k * delta.z * motion.m[11];
        }
    }
    UnkMotionMode mode(MotionModeBits(first & ok, second & ok));
    const UnkAnimTiming* timing = reinterpret_cast<const UnkAnimTiming*>(self->timeline);
    f32 to_frame = fn_7100b8af0c(to, timing);
    f32 from_frame = fn_7100b8af0c(from, reinterpret_cast<const UnkAnimTiming*>(self->timeline));
    UnkMotionMode copy(mode);
    fn_7100714700(to_frame - from_frame, target, &motion, &copy);
}
