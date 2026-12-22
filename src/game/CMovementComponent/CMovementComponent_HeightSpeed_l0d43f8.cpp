// CMovementComponent unit: the move whose height speed takes `position` (moved by the track's motion over its whole
// length, turned by `angle`) to the height `to_y` over the motion's time, at most max_time. Names and layouts are
// placeholders.
#include "base/math/Matrix44.h"
#include "game/UnkMotionRule.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkTimeline.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkPlanner_l108004;

// The motion fn_71007142e8 initialises: the time it takes at +0x6c.
struct UnkStruct_71007142e8 {
    u8 pad_0x0[0x6c];
    f32 time;
};

// The move: unit scale, no velocity and no time (its weight) unless the motion has a time.
struct UnkPlannerMove_l108004 {
    base::math::Vector3 velocity;
    base::math::Vector3 scale;
    f32 weight;  // 0x18

    UnkPlannerMove_l108004() {
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = 0.0f;
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        weight = 0.0f;
    }
};

// The height `position` ends at once moved by the motion, turned by `angle`.
inline f32 EndY(const base::math::Vector3& position, const UnkStruct_71007142e8* motion, const base::math::Vector3& angle) {
    base::math::Vector3 moved = fn_7100714d78(reinterpret_cast<const Transform*>(motion),
                                              reinterpret_cast<const base::math::Matrix44*>(&angle));
    f32 end_y = position.y;
    end_y += moved.y;
    return end_y;
}

// Samples the timeline over its whole length into `motion`, every track flag set.
inline void SampleWhole(UnkTimeline* timeline, UnkStruct_71007142e8* motion) {
    UnkMotionTracks* tracks = timeline->tracks;
    UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
    fn_7100b8b3bc(timeline, motion, tracks, &flags.bits, 0.0f, timeline->frame_count);
}

UnkPlannerMove_l108004 fn_71010d43f8(UnkPlanner_l108004* planner, void* track, base::math::Vector3 position,
                                     base::math::Vector3 angle, f32 to_y, f32 max_time) {
    UnkStruct_71007142e8 motion;
    fn_71007142e8(&motion);
    SampleWhole(static_cast<UnkTimeline*>(track), &motion);
    UnkPlannerMove_l108004 move;
    f32 time = motion.time;
    if (time > 1.1920929e-7f) {
        if (time > max_time)
            time = max_time;
        move.weight = time;
        move.velocity.y = (to_y - EndY(position, &motion, angle)) / time;
    }
    return move;
}
