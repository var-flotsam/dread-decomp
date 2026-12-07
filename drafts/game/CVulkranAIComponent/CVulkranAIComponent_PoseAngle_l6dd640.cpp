// Unit 1084 (hint CVulkranAIComponent): the angle in degrees between the owner's up axis (in 2D) and
// the direction of its pose source, and on which side the pose lies. Names and layouts are placeholders.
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

extern const CVector2D g_unk_71016478d0 __attribute__((visibility("hidden")));
extern const CVector2D g_unk_7101647920 __attribute__((visibility("hidden")));

struct UnkPoseSource_l6dd640 {
    void** vtable;
    u8 pad_0x8[0x68];
    u8 field_0x70[0xc];

    Vector3 vf_0x280() {
        return reinterpret_cast<Vector3 (*)(UnkPoseSource_l6dd640*)>(vtable[0x280 / 8])(this);
    }
};

struct UnkOwner_l6dd640 {
    u8 pad_0x0[0x38];
    Matrix44 transform;
    u8 pad_0x78[0x1a0];
    UnkPoseSource_l6dd640* field_0x218;
};
static_assert(__builtin_offsetof(UnkOwner_l6dd640, field_0x218) == 0x218, "UnkOwner_l6dd640 layout");

struct UnkVulkranAI_l6dd640 {
    u8 pad_0x0[0x30];
    UnkOwner_l6dd640* owner;
};

static inline CVector3D Axis_l6dd640(const Matrix44& m, int i) {
    CVector3D v;
    v.x = m.m[i];
    v.y = m.m[4 + i];
    v.z = m.m[8 + i];
    return v;
}

static inline bool NearlyEqual_l6dd640(f32 a, f32 b) {
    return a - 0.001f <= b && a + 0.001f >= b;
}

static inline f32 Dot_l6dd640(const CVector2D& a, const CVector2D& b) {
    return a.x * b.x + a.y * b.y;
}

bool fn_71006dd640(UnkVulkranAI_l6dd640* self, f32* angle, bool* side) {
    if (!self->owner)
        return false;
    UnkPoseSource_l6dd640* poseSource = self->owner->field_0x218;
    if (!poseSource)
        return false;

    CVector2D up;
    {
        CVector3D axis = Axis_l6dd640(fn_710002614c(&self->owner->transform), 2);
        fn_710007b430(&up, &axis);
    }
    if (self->owner) {
        UnkPoseSource_l6dd640* source = self->owner->field_0x218;
        if (source && NearlyEqual_l6dd640(up.x, 0.0f) && NearlyEqual_l6dd640(up.y, 0.0f))
            fn_710007b444(&up, reinterpret_cast<const UnkVec3*>(source->field_0x70));
    }

    CVector2D pose;
    {
        Vector3 position = poseSource->vf_0x280();
        fn_710007b430(&pose, reinterpret_cast<const CVector3D*>(&position));
    }

    const CVector2D right = {1.0f, 0.0f};
    const CVector2D left = {-1.0f, 0.0f};
    const CVector2D upward = {0.0f, 1.0f};

    f32 poseY = Dot_l6dd640(pose, upward);
    f32 poseX = Dot_l6dd640(pose, right);
    f32 upX = Dot_l6dd640(up, right);
    f32 upY = Dot_l6dd640(up, upward);

    // The pose's direction picks the component of up that decides; its vertical part outranks the
    // horizontal one.
    bool positive;
    if (poseX > 0.001f)
        positive = upY < -0.001f;
    else
        positive = upY > 0.001f;
    if (poseY < -0.001f)
        positive = upX < -0.001f;
    if (poseY > 0.001f)
        positive = upX > 0.001f;

    f32 along = positive ? upX : Dot_l6dd640(up, left);
    *side = positive;
    f32 result = acosf(along / sqrtf(up.x * up.x + up.y * up.y));

    const CVector2D& facing = *side ? g_unk_71016478d0 : g_unk_7101647920;
    if (Dot_l6dd640(pose, facing) > 0.001f)
        result = -result;
    *angle = result * 57.29578f;
    return true;
}
