// Unit 1118: whether the owner has reached the current point: it is within the arrival distance, or it has
// already passed the point (it is then put on it). Otherwise keeps the nearest distance seen.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/UnkActor.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkTU1119_l6ff9c4;

struct UnkParams_l6fda48 {
    u8 pad_0x0[0x64];
    f32 arrival_distance;  // 0x64
};

struct UnkFollow_l6fda48 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x50 - 0x38];
    f32 field_0x50;
    u8 pad_0x54[0x68 - 0x54];
    UnkParams_l6fda48* params;  // 0x68
    u8 pad_0x70[0xd4 - 0x70];
    CVector2D target;  // 0xd4
    u8 pad_0xdc[8];
    CVector2D direction;  // 0xe4: from the owner to the target when it was picked
    u8 pad_0xec[0x14c - 0xec];
    f32 arrival_distance;       // 0x14c
    bool has_arrival_distance;  // 0x150
    u8 pad_0x151[0x203 - 0x151];
    bool field_0x203;
    bool field_0x204;
    u8 pad_0x205[0x12ca0 - 0x205];
    f32 nearest;  // 0x12ca0

    const f32& ArrivalDistance() const {
        const f32& shared = params->arrival_distance;
        return has_arrival_distance ? arrival_distance : shared;
    }
};
static_assert(__builtin_offsetof(UnkFollow_l6fda48, nearest) == 0x12ca0, "layout");

bool fn_71006fda48(UnkTU1119_l6ff9c4* object) {
    UnkFollow_l6fda48* self = reinterpret_cast<UnkFollow_l6fda48*>(object);
    f32 arrival = self->ArrivalDistance();
    CVector2D position;
    {
        UnkActor* owner = self->owner;
        f32 px = owner->field_0x44;
        f32 py = owner->field_0x54;
        f32 pz = owner->field_0x64;
        CVector3D owner_position = {px, py, pz};
        fn_710007b430(&position, &owner_position);
    }
    f32 dx = self->target.x - position.x;
    f32 dy = self->target.y - position.y;
    f32 distance = sqrtf(dx * dx + dy * dy);
    f32 ahead = dx * self->direction.x + dy * self->direction.y;
    bool reached = distance <= arrival;
    bool passed = ahead < -0.001f;
    if (self->field_0x204 && self->field_0x203)
        return reached || passed;
    if (passed) {
        self->field_0x50 = 0.0f;
        UnkActor* owner = self->owner;
        f32 z = owner->field_0x64;
        CVector3D point = {self->target.x, self->target.y, z};
        owner->vf_0xd0(reinterpret_cast<const base::math::Vector3*>(&point), true);
        return true;
    }
    if (distance < self->nearest)
        self->nearest = distance;
    return reached;
}
