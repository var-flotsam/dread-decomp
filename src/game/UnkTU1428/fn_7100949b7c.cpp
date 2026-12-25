// Unit 1428 (CMorphBallMovement neighbourhood): fn_7100949b7c picks the direction the morph ball is pushed
// along: a segment's stored direction when the owner touches it, else away from a segment end or a point, else
// the reversed stored normal (up when nothing applies).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/math/CVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkActor.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkMorphBallSegment_l949b7c {
    CVector2D start;
    CVector2D end;
    f32 field_0x10;

    bool Touches(const CVector2D* point, f32 tolerance) const {
        return fn_7100126018(reinterpret_cast<const UnkSegment2D*>(this), point, nullptr, tolerance);
    }
};

struct UnkMorphBallSurface_l949b7c {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkMorphBallMovement_l949b7c {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0xc1];
    bool field_0xf9;
    u8 pad_0xfa[0x2e];
    UnkMorphBallSurface_l949b7c* field_0x128;
    u8 pad_0x130[0xc];
    f32 field_0x13c;
    f32 field_0x140;
    u8 pad_0x144[0x4];
    CVector3D field_0x148;
    u8 pad_0x154[0x22dc];
    void* field_0x2430;
    u8 pad_0x2438[0x8];
    UnkMorphBallSegment_l949b7c field_0x2440;
    UnkMorphBallSegment_l949b7c field_0x2454;
    base::math::Vector3 field_0x2468;
    base::math::Vector3 field_0x2474;
};
static_assert(__builtin_offsetof(UnkMorphBallMovement_l949b7c, field_0x148) == 0x148, "layout");
static_assert(__builtin_offsetof(UnkMorphBallMovement_l949b7c, field_0x2430) == 0x2430, "layout");
static_assert(__builtin_offsetof(UnkMorphBallMovement_l949b7c, field_0x2474) == 0x2474, "layout");

inline bool IsNear_l949b7c(const f32& a, const f32& b) {
    f32 low = a - g_unk_7101647774;
    f32 high = a + g_unk_7101647774;
    return high >= b && low <= b;
}

// (x, y, z) scaled to about unit length (kept finite at zero).
static inline base::math::Vector3 Direction(f32 x, f32 y, f32 z) {
    base::math::Vector3 v(x, y, z);
    f32 inv = InvLengthEps(v);
    return base::math::Vector3(v.x * inv, inv * v.y, inv * v.z);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; passes tools/equiv_test.py.
base::math::Vector3 fn_7100949b7c(UnkMorphBallMovement_l949b7c* self) {
    base::math::Vector3 dir(0.0f, 1.0f, 0.0f);
    CVector2D pos = {self->owner->field_0x44, self->owner->field_0x54};
    if (self->field_0x2430) {
        if (self->field_0x2440.Touches(&pos, 0.0f)) {
            dir = self->field_0x2474;
            return dir;
        }
        if (self->field_0x2454.Touches(&pos, 0.0f)) {
            dir = self->field_0x2468;
            return dir;
        }
        const CVector2D* from = &self->field_0x2440.start;
        if (!IsNear_l949b7c(self->field_0x2440.start.x, self->field_0x2454.end.x) ||
            !IsNear_l949b7c(self->field_0x2440.start.y, self->field_0x2454.end.y))
            from = &self->field_0x2440.end;
        CVector2D origin = *from;
        f32 x = self->owner->field_0x44;
        f32 y = self->owner->field_0x54;
        dir = Direction(x - origin.x, y - origin.y, 0.0f);
    } else if (self->field_0x128 && self->field_0x128->field_0x10) {
        if (self->field_0xf9)
            dir = Direction(pos.x - self->field_0x13c, pos.y - self->field_0x140, 0.0f);
        else
            dir = base::math::Vector3(-self->field_0x148.x, -self->field_0x148.y, -self->field_0x148.z);
    }
    return dir;
}
