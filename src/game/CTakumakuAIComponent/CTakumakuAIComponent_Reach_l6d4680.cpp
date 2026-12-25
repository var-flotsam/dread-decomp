// CTakumakuAIComponent's unit (tools/tu_map.py unit 1079): starts the reach at -1, then adds the sideways
// distance of two animations' motion (after the up rotation) when it is positive.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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

struct UnkTakumakuOwner_l6d4680 {
    u8 pad_0x0[0x220];
    UnkStruct_7101176ea8* animation;  // 0x220
};

struct UnkTakumakuAI_b64a4 {
    u8 pad_0x0[0x30];
    UnkTakumakuOwner_l6d4680* owner;  // 0x30
};

// The rotation from g_unk_710164a7f0 to straight up.
static inline UnkMat4f UpRotation() {
    base::math::Vector3 up(0.0f, 1.0f, 0.0f);
    return fn_7100079c60(&g_unk_710164a7f0, &up);
}

void fn_71006d4680(UnkTakumakuAI_b64a4* self, f32* reach) {
    *reach = -1.0f;
    UnkMat4f rotation = UpRotation();
    fn_7100077bbc(&rotation);

    // Each of the two animations: the motion over its whole timeline, rotated; its sideways distance counts
    // when it is positive.
    UnkTimeline* first = static_cast<UnkTimeline*>(
        fn_7101176d34(self->owner->animation, reinterpret_cast<void*>(0x546ac4ff46008fa7ull)));
    if (first) {
        UnkStruct_71007142e8 motion;
        fn_71007142e8(&motion);
        {
            UnkMotionTracks* tracks = first->tracks;
            UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
            fn_7100b8b3bc(first, &motion, tracks, &flags.bits, 0.0f, first->frame_count);
        }
        base::math::Vector3 offset(motion.xform.m[0][3], motion.xform.m[1][3], motion.xform.m[2][3]);
        offset = TransformPointByMatrixWithPerspectiveDivide(&rotation, &offset);
        if (offset.x > 0.0f)
            *reach += offset.x;
    }

    UnkTimeline* second = static_cast<UnkTimeline*>(
        fn_7101176d34(self->owner->animation, reinterpret_cast<void*>(0x996409c2b11b8fd0ull)));
    if (second) {
        UnkStruct_71007142e8 motion;
        fn_71007142e8(&motion);
        {
            UnkMotionTracks* tracks = second->tracks;
            UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
            fn_7100b8b3bc(second, &motion, tracks, &flags.bits, 0.0f, second->frame_count);
        }
        base::math::Vector3 offset(motion.xform.m[0][3], motion.xform.m[1][3], motion.xform.m[2][3]);
        offset = TransformPointByMatrixWithPerspectiveDivide(&rotation, &offset);
        if (offset.x > 0.0f)
            *reach += offset.x;
    }
}
