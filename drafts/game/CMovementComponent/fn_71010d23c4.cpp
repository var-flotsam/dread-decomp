// CMovementComponent unit: turns a displacement into a move, for an animation track that projects the
// displacement on the floor (per axis flags).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassProjectDisplacementOnFloorTrack.h"
#include "types.h"

bool fn_7101179808(UnkAnimationComponent* self);

struct UnkMoveSub_l0d23c4 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkMoveOwner_l0d23c4 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkMoveComp_l0d23c4 {
    u8 pad_0x0[0x30];
    UnkMoveOwner_l0d23c4* owner;  // 0x30
    u8 pad_0x38[0xc1];
    u8 flag;  // 0xf9
    u8 pad_0xfa[0x2e];
    UnkMoveSub_l0d23c4* sub;  // 0x128
};

base::math::Vector3 fn_71010d23c4(UnkMoveComp_l0d23c4* self, const base::math::Vector3* axes, const base::math::Vector3* move) {
    base::math::Vector3 result = *move;
    if (self->flag || !self->sub || !self->sub->field_0x10 || !self->owner->animation)
        return result;
    if (!fn_7101179808(self->owner->animation))
        return result;

    UnkTrackQuery query = {fn_7100d24d58(), nullptr, -1.0f};
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation)
        return result;
    fn_710117b08c(animation, &query);
    auto* track = static_cast<CCharClassProjectDisplacementOnFloorTrack*>(query.result);
    if (!track)
        return result;

    base::math::Vector3 base(0.0f, 0.0f, move->z);
    f32 mx = move->x;
    bool projX = track->bX;
    bool projY = track->bY;
    result = base;
    f32 mz = base.z;
    f32 x, y, z;
    if (projX) {
        x = mx * axes->x + 0.0f;
        y = mx * axes->y + 0.0f;
        z = mx * axes->z + mz;
        result.x = x;
        result.y = y;
        result.z = z;
    } else {
        y = 0.0f;
        x = mx + 0.0f;
        result.x = x;
        z = mz;
    }
    if (projY) {
        f32 ax = axes->x;
        f32 ay = axes->y;
        f32 az = axes->z;
        f32 my = move->y;
        result.x = (az * 0.0f - ay) * my + x;
        result.y = (ax - az * 0.0f) * my + y;
        result.z = my * (ay * 0.0f - ax * 0.0f) + z;
    } else {
        result.y = move->y + y;
    }
    return result;
}
