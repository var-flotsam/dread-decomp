// CSamusMovement's unit (unit 1501): where an animation's motion takes the actor, and whether the way
// there is clear (half way up, then half way across, then the end).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkMotionRule.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTimeline.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "types.h"

struct UnkStruct_7101176ea8;
struct UnkMotionTracks;

static inline base::math::Matrix44 operator*(const base::math::Matrix44& a, const base::math::Matrix44& b) {
    return fn_71000127c8(a, b);
}

struct UnkSamusMovement_l9eaf78 {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // +0x30
};

bool fn_71009eaf78(UnkSamusMovement_l9eaf78* self, const u64* key, void* arg, u32 value, const base::math::Vector3* from,
                   base::math::Vector3* out) {
    UnkActor* actor = self->actor;
    if (!actor)
        return false;
    UnkStruct_7101176ea8* animation = static_cast<UnkStruct_7101176ea8*>(actor->field_0x220);
    if (!animation)
        return false;
    UnkTimeline* timeline = static_cast<UnkTimeline*>(fn_7101176d34(animation, reinterpret_cast<void*>(*key)));
    if (!timeline)
        return false;

    UnkStruct_71007142e8 motion;
    fn_71007142e8(&motion);
    {
        UnkMotionTracks* tracks = timeline->tracks;
        UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
        fn_7100b8b3bc(timeline, &motion, tracks, &flags.bits, 0.0f, timeline->frame_count);
    }
    if (motion.mode == 0)
        return false;

    UnkStruct_71007142e8 current;
    fn_71007142e8(&current);
    fn_7101179d08(static_cast<UnkAnimationComponent*>(self->actor->field_0x220), &current, &g_unk_717270ec68);
    const base::math::Matrix44& product =
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38)) * current.xform.GetMatrix() *
        motion.xform.GetMatrix();
    Transform end(product);
    base::math::Vector3 there = end.GetTranslation();
    f32 dx = there.x - actor->field_0x44;
    f32 dy = there.y - actor->field_0x54;
    f32 dz = there.z - actor->field_0x64;

    UnkGrappleTarget* target = reinterpret_cast<UnkGrappleTarget*>(self);
    base::math::Vector3 up(from->x + 0.0f, dy * 0.5f + from->y, from->z + 0.0f);
    base::math::Vector3 across(dx * 0.5f + from->x, dy + from->y, from->z + 0.0f);
    if (fn_7100976c94(target, &up, value, arg, true, 0.1f))
        return false;
    if (fn_7100976c94(target, &across, value, arg, true, 0.1f))
        return false;
    base::math::Vector3 last(dx + from->x, dy + from->y, dz + from->z);
    if (fn_7100976c94(target, &last, value, arg, true, 0.1f))
        return false;
    if (out)
        *out = there;
    return true;
}
