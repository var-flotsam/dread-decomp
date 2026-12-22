// CMovementComponent unit: for an animation track that projects the displacement on the floor, lays the
// move's x along the floor direction and its y along the floor's normal. Names and layouts are placeholders.
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkAnimationComponent.h"
#include "reflected/CCharClassProjectDisplacementOnFloorTrack.h"
#include "types.h"

using base::math::Vector3;

bool fn_7101179808(UnkAnimationComponent* self);

inline Vector3 operator+(const Vector3& a, const Vector3& b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline Vector3 operator*(f32 s, const Vector3& v) {
    return Vector3(s * v.x, s * v.y, s * v.z);
}

inline Vector3 operator*(const Vector3& v, f32 s) {
    return Vector3(v.x * s, v.y * s, v.z * s);
}

inline Vector3 UnkCross_l0d23c4(const Vector3& a, const Vector3& b) {
    return Vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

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

Vector3 fn_71010d23c4(UnkMoveComp_l0d23c4* self, const Vector3* floor, const Vector3* move) {
    Vector3 result = *move;
    if (self->flag || !self->sub || !self->sub->field_0x10 || !self->owner->animation ||
        !fn_7101179808(self->owner->animation))
        return result;

    UnkTrackQuery query = {fn_7100d24d58(), nullptr, -1.0f};
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation)
        return result;
    fn_710117b08c(animation, &query);
    auto* track = static_cast<CCharClassProjectDisplacementOnFloorTrack*>(query.result);
    if (!track)
        return result;

    const bool project_x = track->bX;
    const bool project_y = track->bY;
    result = Vector3(0.0f, 0.0f, move->z);
    if (project_x)
        result = move->x * *floor + result;
    else
        result.x = move->x + result.x;
    if (project_y)
        result = UnkCross_l0d23c4(Vector3(0.0f, 0.0f, 1.0f), *floor) * move->y + result;
    else
        result.y = move->y + result.y;
    return result;
}
