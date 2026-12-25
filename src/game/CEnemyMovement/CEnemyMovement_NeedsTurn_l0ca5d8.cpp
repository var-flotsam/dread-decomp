// CEnemyMovement's unit. fn_71010ca5d8: whether the owner has to turn round: its facing is compared with the
// movement's direction, taken from the turn track's motion when it can reverse.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CAnimationComponent.h"
#include "game/CFrozenComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkMotionRule.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkTU54.h"
#include "game/UnkTimeline.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

const base::reflection::CClass* fn_7100d2b3a8();  // CCharClassTurnTrack::refl_GetClass
const base::reflection::CClass* fn_7100bf6df8();  // CCharClassCanReverseTurnTrack::refl_GetClass
extern const base::math::Vector3 g_unk_710164cea0 __attribute__((visibility("hidden")));

struct UnkTurnWorld_l0ca5d8 {
    u8 pad_0x0[0x14628];
    base::math::Vector3 field_0x14628;
};

struct UnkTurnOwner_l0ca5d8 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* field_0x220;
    u8 pad_0x228[0x240 - 0x228];
    UnkTurnWorld_l0ca5d8* field_0x240;
    u8 pad_0x248[0x2c8 - 0x248];
    void* field_0x2c8;  // the frozen component
};

struct UnkTurnMode_l0ca5d8 {
    u8 pad_0x0[0x74];
    s32 field_0x74;
};

struct UnkTurnMovement_l0ca5d8 {
    void** vtable;
    u8 pad_0x8[0x30 - 0x8];
    UnkTurnOwner_l0ca5d8* owner;  // 0x30
    u8 pad_0x38[0x70 - 0x38];
    base::math::Vector3 facing;  // 0x70
    u8 pad_0x7c[0x1c18 - 0x7c];
    UnkTurnMode_l0ca5d8* field_0x1c18;

    bool vf_0x170() { return reinterpret_cast<bool (*)(UnkTurnMovement_l0ca5d8*)>(vtable[0x170 / 8])(this); }
    base::math::Vector3 vf_0x370() {
        return reinterpret_cast<base::math::Vector3 (*)(UnkTurnMovement_l0ca5d8*)>(vtable[0x370 / 8])(this);
    }
};

inline bool CanReverseTurn_l0ca5d8(UnkAnimationComponent* animation) {
    return animation && fn_710117b348(animation, fn_7100d2b3a8()) && fn_710117b348(animation, fn_7100bf6df8());
}

inline f32 TurnedOffsetX_l0ca5d8(const base::math::Vector3& angles, const base::math::Matrix44& translation) {
    return fn_71000127c8(fn_7100078e54(angles.x, angles.y, angles.z), translation).m[3];
}

// The motion of every part over the whole of the timeline.
inline void SampleWholeTimeline_l0ca5d8(UnkTimeline* timeline, UnkStruct_71007142e8* motion) {
    UnkMotionTracks* tracks = timeline->tracks;
    UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
    fn_7100b8b3bc(timeline, motion, tracks, &flags.bits, 0.0f, timeline->frame_count);
}

// CLEANUP(steering): alignment: alignas(8) on `direction` keeps the two loads before the shared test apart
// CLEANUP(steering): goto: the last test is one block that cases 0 and 1 share
bool fn_71010ca5d8(UnkTurnMovement_l0ca5d8* self) {
    if (self->owner->field_0x2c8 && fn_71007f9f20(self->owner->field_0x2c8))
        return false;
    UnkAnimationComponent* animation = self->owner->field_0x220;
    if ((self->vf_0x170() || fn_7101179870(reinterpret_cast<UnkStateSet_1441*>(animation))) &&
        !fn_71011782ec(animation, 0xf4061ff25a2163d6ull)) {
        if (!CanReverseTurn_l0ca5d8(animation))
            return false;
    }
    alignas(8) base::math::Vector3 direction = self->vf_0x370();
    const base::math::Vector3 facing = self->facing;
    if (CanReverseTurn_l0ca5d8(animation)) {
        UnkTimeline* timeline =
            static_cast<UnkTimeline*>(fn_7101177d2c(animation, 0xf4061ff25a2163d6ull));
        if (timeline) {
            UnkStruct_71007142e8 motion;
            fn_71007142e8(&motion);
            SampleWholeTimeline_l0ca5d8(timeline, &motion);
            if (motion.mode) {
                base::math::Matrix44 pose;
                base::math::CopyMatrix(
                    &pose, fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(&motion.xform)));
                const base::math::Vector3 angles = fn_7100079b18(reinterpret_cast<Transform*>(&pose), 0.0f);
                const base::math::Vector3 position = self->owner->field_0x240->field_0x14628;
                base::math::Matrix44 translation = {};
                translation.m[15] = 1.0f;
                translation.m[10] = 1.0f;
                translation.m[5] = 1.0f;
                translation.m[0] = 1.0f;
                translation.m[3] = position.x;
                translation.m[7] = position.y;
                translation.m[11] = position.z;
                direction.x = TurnedOffsetX_l0ca5d8(angles, translation);
            }
        }
    }
    // A turn is needed when the two point clearly opposite ways.
    f32 component;
    switch (self->field_0x1c18->field_0x74) {
    case 0:
        if (facing.y > 0.8f && direction.y < -0.8f)
            break;
        if (!(facing.y < -0.8f))
            return false;
        component = direction.y;
        goto opposite;  // shares the last test with case 1: written out twice, both copies stay
    case 1:
        if (facing.x > 0.8f && direction.x < -0.8f)
            break;
        if (!(facing.x < -0.8f))
            return false;
        component = direction.x;
    opposite:
        if (component > 0.8f)
            break;
        return false;
    case 2:
        if (!(Dot(direction, facing) < -0.9f &&
              Dot(RotateVec3ByAngles(g_unk_710164cea0, direction), RotateVec3ByAngles(g_unk_710164cea0, facing)) >
                  -0.9f))
            return false;
        break;
    default:
        return false;
    }
    return true;
}
