// CAbilityGhostAura unit: how far into an animation (by its key) the motion stays at or above a sideways
// threshold, capped for two animations.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/CAnimationComponent.h"
#include "game/UnkMotionRule.h"
#include "game/UnkTU1141.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1728.h"
#include "game/UnkTimeline.h"
#include "types.h"

struct UnkGhostAuraOwner_l312ed4 {
    u8 pad_0x0[0x220];
    UnkStruct_7101176ea8* animation;  // 0x220
};

struct UnkGhostAuraEntity_l312ed4 {
    u8 pad_0x0[0x30];
    UnkGhostAuraOwner_l312ed4* owner;  // 0x30
};

struct UnkGhostAura_l312ed4 {
    u8 pad_0x0[0xc0];
    UnkGhostAuraEntity_l312ed4* entity;  // 0xc0
    u8 pad_0xc8[0x3d0];
    bool field_0x498;
};

// The two animations whose reach is capped.
constexpr u64 kCappedA = 0x9072e6e052108693;
constexpr u64 kCappedB = 0xa6530f738afab46c;

static inline bool IsKey(u64 key, u64 animation) { return key == animation; }

// Steps through the animation half a frame at a time until the motion's sideways offset falls under the
// threshold; the two capped animations report at most 5. While field_0x498 is set, or for a threshold of zero
// or less, it steps through nothing: those two report 2.5 or 5, every other animation 0.
f32 fn_7100312ed4(UnkGhostAura_l312ed4* self, const u64* key, f32 threshold) {
    f32 reach = 0.0f;
    if (self->field_0x498) {
        switch (*key) {
        case kCappedA:
            reach = 2.5f;
            break;
        case kCappedB:
            reach = 2.5f;
            break;
        }
        return reach;
    }
    if (threshold <= 0.0f) {
        if (IsKey(*key, kCappedA))
            reach = 5.0f;
        else if (IsKey(*key, kCappedB))
            reach = 5.0f;
        return reach;
    }
    UnkGhostAuraEntity_l312ed4* entity = self->entity;
    if (!entity)
        return 0.0f;
    UnkStruct_7101176ea8* animation = entity->owner->animation;
    if (!animation)
        return 0.0f;
    UnkTimeline* timeline = static_cast<UnkTimeline*>(fn_7101176d34(animation, reinterpret_cast<void*>(*key)));
    if (!timeline)
        return 0.0f;
    const f32 end = timeline->frame_count;
    UnkMotionTracks* tracks = timeline->tracks;
    UnkStruct_71007142e8 motion;
    fn_71007142e8(&motion);
    f32 t = 0.0f;
    bool found = false;
    while (t < end && !found) {
        UnkFlags_71007142e8 flags(2);
        fn_7100b8b3bc(timeline, &motion, tracks, &flags.bits, t, end);
        if (fabsf(motion.xform.m[2][3]) < threshold)
            found = true;
        else
            t += 0.5f;
    }
    if (t >= end)
        t = 0.0f;
    reach = t;
    if (IsKey(*key, kCappedA))
        reach = t < 5.0f ? t : 5.0f;
    else if (IsKey(*key, kCappedB))
        reach = t < 5.0f ? t : 5.0f;
    return reach;
}
