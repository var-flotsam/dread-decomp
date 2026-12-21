// CTakumakuAIComponent's unit (tools/tu_map.py unit 1079): starts the reach at -1, then adds the sideways
// distance of two animations' motion (after the up rotation) when it is positive. Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "game/CAnimationComponent.h"
#include "game/UnkMat4f.h"
#include "game/UnkMotionRule.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkTU54.h"
#include "game/UnkTimeline.h"
#include "types.h"

struct UnkStruct_7101176ea8;
struct UnkMotionTracks;

extern __attribute__((visibility("hidden"))) const base::math::Vector3 g_unk_710164a7f0;

struct UnkTakumakuMotion_l6d4680 {
    UnkStruct_71007142e8 motion;

    base::math::Vector3 Translation() const {
        const f32* m = reinterpret_cast<const f32*>(this);
        return base::math::Vector3(m[3], m[7], m[11]);
    }
};

struct UnkTakumakuOwner_l6d4680 {
    u8 pad_0x0[0x220];
    UnkStruct_7101176ea8* animation;  // 0x220
};

struct UnkTakumakuAI_l6d4680 {
    u8 pad_0x0[0x30];
    UnkTakumakuOwner_l6d4680* owner;  // 0x30
};

// The rotation from g_unk_710164a7f0 to straight up.
static inline UnkMat4f UpRotation() {
    base::math::Vector3 up(0.0f, 1.0f, 0.0f);
    return fn_7100079c60(&g_unk_710164a7f0, &up);
}

// Adds the sideways distance of the motion over the whole timeline `key` to *reach, when it is positive.
static inline void AddReach(UnkStruct_7101176ea8* animation, u64 key, UnkMat4f* rotation, f32* reach) {
    UnkTimeline* timeline = static_cast<UnkTimeline*>(fn_7101176d34(animation, reinterpret_cast<void*>(key)));
    if (!timeline)
        return;
    UnkTakumakuMotion_l6d4680 motion;
    fn_71007142e8(&motion.motion);
    UnkMotionTracks* tracks = timeline->tracks;
    UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
    fn_7100b8b3bc(timeline, &motion.motion, tracks, &flags.bits, 0.0f, timeline->frame_count);
    base::math::Vector3 offset = motion.Translation();
    base::math::Vector3 moved = TransformPointByMatrixWithPerspectiveDivide(rotation, &offset);
    if (moved.x > 0.0f)
        *reach = *reach + moved.x;
}

void fn_71006d4680(UnkTakumakuAI_l6d4680* self, f32* reach) {
    *reach = -1.0f;
    UnkMat4f rotation = UpRotation();
    fn_7100077bbc(&rotation);
    AddReach(self->owner->animation, 0x546ac4ff46008fa7ull, &rotation, reach);
    AddReach(self->owner->animation, 0x996409c2b11b8fd0ull, &rotation, reach);
}
