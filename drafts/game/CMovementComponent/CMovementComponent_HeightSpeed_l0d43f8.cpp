// CMovementComponent unit: the height speed that takes `from` (moved by the motion the timeline gives over its
// whole length, through `m`) to the height `to_y` over the motion's time (at most max_time); the result keeps its
// default (zero velocity, unit scale, zero time) when the motion has no time. Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "game/UnkMotionRule.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkXformNode.h"
#include "types.h"

// The motion fn_71007142e8 initialises: the time it takes at +0x6c.
struct UnkStruct_71007142e8 {
    u8 pad_0x0[0x6c];
    f32 time;
};

struct UnkMotionTracks;
struct UnkTimeline {
    u8 pad_0x0[0x24];
    s32 frame_count;
    u8 pad_0x28[0x58];
    UnkMotionTracks* tracks;  // 0x80
};

struct UnkStepResult_l0d43f8 {
    base::math::Vector3 velocity;
    base::math::Vector3 scale;
    f32 time;

    UnkStepResult_l0d43f8() {
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = 0.0f;
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        time = 0.0f;
    }
};

base::math::Vector3 fn_7100714d78(const Transform* self, const base::math::Matrix44* m);

// Samples the timeline over its whole length into `motion`, every track flag set.
inline void SampleWhole(UnkTimeline* timeline, UnkStruct_71007142e8* motion) {
    UnkMotionTracks* tracks = timeline->tracks;
    UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
    fn_7100b8b3bc(timeline, motion, tracks, &flags.bits, 0.0f, timeline->frame_count);
}

// The height the motion moves by, through `m`.
inline f32 MovedY(const UnkStruct_71007142e8* motion, const base::math::Matrix44* m) {
    base::math::Vector3 moved = fn_7100714d78(reinterpret_cast<const Transform*>(motion), m);
    return moved.y;
}

UnkStepResult_l0d43f8 fn_71010d43f8(void* self, UnkTimeline* timeline, const base::math::Vector3* from, const base::math::Matrix44* m,
                                    f32 to_y, f32 max_time) {
    UnkStruct_71007142e8 motion;
    fn_71007142e8(&motion);
    SampleWhole(timeline, &motion);
    UnkStepResult_l0d43f8 r;
    f32 t = motion.time;
    if (t > 1.1920929e-7f) {
        if (t > max_time)
            t = max_time;
        r.time = t;
        f32 moved_y = MovedY(&motion, m);
        r.velocity.y = (to_y - (from->y + moved_y)) / t;
    }
    return r;
}
