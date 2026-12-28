// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/UnkCloneHelpers.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"

struct UnkPath_7100688c18 {
    u8 pad_0x0[0x68];
    base::math::CVector3D* field_0x68;  // 0x68
    u32 field_0x70;                     // 0x70
    u8 pad_0x74[0x20];
    u8 field_0x94;                      // 0x94
};

struct UnkOwner_7100688c18 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 field_0x38;             // 0x38
    u8 pad_0x78[0x1c8];
    UnkPath_7100688c18* field_0x240;    // 0x240
};

struct UnkAttack_7100688c18 {
    u8 pad_0x0[0x8];
    UnkOwner_7100688c18* field_0x8;     // 0x8
};

// The index of the path's last point: the count, less one when the flag at 0x94 is clear.
static inline u32 GetLastPointIndex(const UnkPath_7100688c18* path) {
    return path->field_0x70 - ((path->field_0x94 == 0 && path->field_0x70 != 0) ? 1 : 0);
}

// The squared 2D distance from the owner to the path's end it is heading for.
f32 fn_7100688c18(UnkAttack_7100688c18* self) {
    UnkOwner_7100688c18* owner = self->field_0x8;
    UnkPath_7100688c18* path = owner->field_0x240;
    if (GetLastPointIndex(path) == 0)
        return 0.0f;

    base::math::CVector3D pos;
    pos.x = owner->field_0x38.m[3];
    pos.y = owner->field_0x38.m[7];
    pos.z = owner->field_0x38.m[11];
    base::math::CVector2D pos2d;
    fn_710007b430(&pos2d, &pos);

    f32 firstX = path->field_0x68[0].x;
    f32 firstY = path->field_0x68[0].y;
    u32 lastIndex = GetLastPointIndex(path);
    f32 lastX = path->field_0x68[lastIndex].x;
    f32 lastY = path->field_0x68[lastIndex].y;

    if (fn_710002614c(&self->field_0x8->field_0x38).m[2] > 0.0f) {
        f32 dx = lastX - pos2d.x;
        f32 dy = lastY - pos2d.y;
        return dx * dx + dy * dy;
    }
    f32 dx = firstX - pos2d.x;
    f32 dy = firstY - pos2d.y;
    return dx * dx + dy * dy;
}
