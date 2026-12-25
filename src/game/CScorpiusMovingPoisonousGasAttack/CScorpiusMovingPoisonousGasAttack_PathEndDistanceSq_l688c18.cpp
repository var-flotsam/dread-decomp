// CScorpiusMovingPoisonousGasAttack's unit: the squared 2D distance from the actor to the end of the
// Scorpius path it faces (its last point when the matrix entry m[2] is positive, else its first), or 0
// when the path's last index is 0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkPath_7100688c18 {
    u8 pad_0x0[0x68];
    CVector3D* points;  // 0x68
    u32 count;          // 0x70
    u8 pad_0x74[0x20];
    u8 looped;  // 0x94

    u32 GetLastIndex() const {
        u32 last = count;
        if (looped == 0 && last != 0)
            --last;
        return last;
    }
};

struct UnkOwner_7100688c18 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 field_0x38;  // 0x38
    u8 pad_0x78[0x240 - 0x38 - sizeof(base::math::Matrix44)];
    UnkPath_7100688c18* field_0x240;  // 0x240
};

struct UnkAttack_7100688c18 {
    u8 pad_0x0[0x8];
    UnkOwner_7100688c18* field_0x8;  // 0x8
};

inline f32 DistanceSq_l688c18(const CVector2D& a, const CVector2D& b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
}

f32 fn_7100688c18(UnkAttack_7100688c18* self) {
    UnkOwner_7100688c18* owner = self->field_0x8;
    UnkPath_7100688c18* path = owner->field_0x240;
    if (path->GetLastIndex() == 0)
        return 0.0f;

    CVector2D here;
    f32 x = owner->field_0x38.m[3];
    f32 y = owner->field_0x38.m[7];
    f32 z = owner->field_0x38.m[11];
    CVector3D position;
    position.x = x;
    position.y = y;
    position.z = z;
    fn_710007b430(&here, &position);

    CVector2D first = {path->points[0].x, path->points[0].y};
    u32 last = path->GetLastIndex();
    CVector2D end = {path->points[last].x, path->points[last].y};
    f32 facing = fn_710002614c(&self->field_0x8->field_0x38).m[2];
    if (facing > 0.0f)
        return DistanceSq_l688c18(end, here);
    return DistanceSq_l688c18(first, here);
}
