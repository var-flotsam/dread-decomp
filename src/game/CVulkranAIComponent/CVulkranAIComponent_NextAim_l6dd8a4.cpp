// Unit 1084 (hint CVulkranAIComponent): projects two of the owner's transform axes to 2D (the first
// corrected by the owner's pose source, the second snapped to it when near zero), then takes the next
// entry of a cyclic aim table and turns it into an angle, a value and a scale.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkTU55.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkPoseSource_l6dd8a4 {
    void** vtable;
    u8 pad_0x8[0x68];
    u8 field_0x70[0xc];

    Vector3 vf_0x280() {
        return reinterpret_cast<Vector3 (*)(UnkPoseSource_l6dd8a4*)>(vtable[0x280 / 8])(this);
    }
};

struct UnkOwner_l6dd8a4 {
    u8 pad_0x0[0x38];
    Matrix44 transform;
    u8 pad_0x78[0x1a0];
    UnkPoseSource_l6dd8a4* field_0x218;
};
static_assert(__builtin_offsetof(UnkOwner_l6dd8a4, field_0x218) == 0x218, "UnkOwner_l6dd8a4 layout");

struct UnkScaleOwner_l6dd8a4 {
    u8 pad_0x0[0x524];
    f32 field_0x524;
};

struct UnkAimEntry_l6dd8a4 {
    f32 angle;
    f32 value;
    f32 scale;
    u8 pad_0xc[4];
};

struct UnkAimTable_l6dd8a4 {
    UnkScaleOwner_l6dd8a4* field_0x0;
    u8 pad_0x8[0x14];
    bool enabled;  // 0x1c
    UnkAimEntry_l6dd8a4* entries;  // 0x20
    u32 count;  // 0x28
    u8 pad_0x2c[0x3c];
    bool mirrored;  // 0x68
};

struct UnkVulkranAI_l6dd8a4 {
    u8 pad_0x0[0x30];
    UnkOwner_l6dd8a4* owner;
    u8 pad_0x38[0x14690];
    UnkAimTable_l6dd8a4 aim;
};
static_assert(__builtin_offsetof(UnkVulkranAI_l6dd8a4, aim) == 0x146c8, "UnkVulkranAI_l6dd8a4 layout");

static inline CVector3D Axis_l6dd8a4(const Matrix44& m, int i) {
    CVector3D v;
    v.x = m.m[i];
    v.y = m.m[4 + i];
    v.z = m.m[8 + i];
    return v;
}

static inline bool NearlyEqual_l6dd8a4(f32 a, f32 b) {
    return a - 0.001f <= b && a + 0.001f >= b;
}

bool fn_71006dd8a4(UnkVulkranAI_l6dd8a4* self, u32* index, f32* value, f32* angle, f32* scale,
                   CVector3D* forward, CVector3D* up) {
    CVector2D point;
    {
        CVector3D axis = Axis_l6dd8a4(fn_710002614c(&self->owner->transform), 1);
        fn_710007b430(&point, &axis);
    }
    if (self->owner && self->owner->field_0x218) {
        Vector3 pose = self->owner->field_0x218->vf_0x280();
        fn_710007b444(&point, reinterpret_cast<const UnkVec3*>(&pose));
    }
    forward->x = point.x;
    forward->y = point.y;
    forward->z = 0.0f;

    {
        CVector3D axis = Axis_l6dd8a4(fn_710002614c(&self->owner->transform), 2);
        fn_710007b430(&point, &axis);
    }
    if (self->owner) {
        UnkPoseSource_l6dd8a4* source = self->owner->field_0x218;
        if (source && NearlyEqual_l6dd8a4(point.x, 0.0f) && NearlyEqual_l6dd8a4(point.y, 0.0f))
            fn_710007b444(&point, reinterpret_cast<const UnkVec3*>(source->field_0x70));
    }
    up->x = point.x;
    up->y = point.y;
    up->z = 0.0f;

    UnkAimTable_l6dd8a4& aim = self->aim;
    if (!aim.enabled)
        return false;

    u32 i = *index;
    if (i >= aim.count) {
        i = 0;
        *index = 0;
    }
    *index = i + 1;
    const UnkAimEntry_l6dd8a4& entry = aim.entries[i];

    f32 offset = entry.angle * 0.017453292f;
    if (aim.mirrored)
        offset = -offset;
    *angle = offset + atan2f(forward->y, forward->x);
    *value = entry.value;

    f32 s = entry.scale;
    if (NearlyEqual_l6dd8a4(s, -1.0f))
        s = aim.field_0x0->field_0x524;
    *scale = s;
    return true;
}
