// Unit 1386 (tools/tu_map.py, no name hint): places a light's node from its owner's transform: the position
// and angles adjusted for the light's kind, optionally taken from a named shape of the owner, plus the
// light's offset turned by those angles. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkTU290.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3_b42.h"
#include "game/UnkXformNode.h"
#include "types.h"

base::math::Vector3 fn_71008e6254(const base::math::Vector3* v, s32 kind);
UnkVec3_b42 fn_71008e62b8(const UnkVec3_b42* value, s32 mode);
base::math::Matrix44 fn_7100076e30(const base::math::Matrix44& src);
base::math::Matrix44 fn_7100078e54(f32 a, f32 b, f32 c);

struct UnkLightDesc_l8e909c {
    u8 pad_0x0[0x4];
    s32 kind;                     // 0x4
    u8 pad_0x8[0x8];
    base::global::CStrId shape;   // 0x10
};

struct UnkLightOwner_l8e909c {
    u8 pad_0x0[0x38];
    Transform transform;          // 0x38
    u8 pad_0x94[0x194];
    UnkEntity* shapes;            // 0x228
};
static_assert(__builtin_offsetof(UnkLightOwner_l8e909c, shapes) == 0x228, "UnkLightOwner_l8e909c layout");

struct UnkLightNodeOwner_l8e909c {
    u8 pad_0x0[0x20];
    u8 node[0x8];                 // 0x20
};

struct UnkLight_l8e909c {
    u8 pad_0x0[0x8];
    UnkLightDesc_l8e909c* desc;    // 0x8
    UnkLightOwner_l8e909c* owner;  // 0x10
    u8 pad_0x18[0x4];
    base::math::Vector3 offset;    // 0x1c
    u8 pad_0x28[0xf8];
    UnkLightNodeOwner_l8e909c* node_owner;  // 0x120
};
static_assert(__builtin_offsetof(UnkLight_l8e909c, node_owner) == 0x120, "UnkLight_l8e909c layout");

// The position for the light's kind.
inline base::math::Vector3 KindPosition(const base::math::Vector3& at, s32 kind) {
    return fn_71008e6254(&at, kind);
}

// The angles of a matrix with no scale, for the light's kind.
inline UnkVec3_b42 KindAngles(const base::math::Matrix44& unscaled, s32 kind) {
    base::math::Vector3 angles = fn_7100076acc(reinterpret_cast<const Transform*>(&unscaled));
    return fn_71008e62b8(reinterpret_cast<const UnkVec3_b42*>(&angles), kind);
}

// The angles of a transform's rotation (its matrix without translation, the scale divided out).
inline UnkVec3_b42 TransformAngles(Transform& xf, s32 kind) {
    const base::math::Matrix44& world = xf.GetMatrix();
    base::math::Matrix44 rotation;
    rotation.m[0] = world.m[0];
    rotation.m[1] = world.m[1];
    rotation.m[2] = world.m[2];
    rotation.m[3] = 0.0f;
    rotation.m[4] = world.m[4];
    rotation.m[5] = world.m[5];
    rotation.m[6] = world.m[6];
    rotation.m[7] = 0.0f;
    rotation.m[8] = world.m[8];
    rotation.m[9] = world.m[9];
    rotation.m[10] = world.m[10];
    rotation.m[11] = 0.0f;
    rotation.m[12] = world.m[12];
    rotation.m[13] = world.m[13];
    rotation.m[14] = world.m[14];
    rotation.m[15] = world.m[15];

    const base::math::Vector3& scale = xf.scale;
    base::math::Vector3 inverse(1.0f, 1.0f, 1.0f);
    if (scale.x != 0.0f)
        inverse.x = 1.0f / scale.x;
    if (scale.y != 0.0f)
        inverse.y = 1.0f / scale.y;
    if (scale.z != 0.0f)
        inverse.z = 1.0f / scale.z;
    return KindAngles(fn_71000127c8(fn_7100079138(inverse.x, inverse.y, inverse.z), rotation), kind);
}

// Takes the scale out of a transform's matrix when it has one on every axis.
inline void RemoveScale(Transform* xf) {
    base::math::Vector3 scale = fn_7100076cec(xf);
    if (scale.x != 0.0f && scale.y != 0.0f && scale.z != 0.0f)
        fn_71000774fc(xf);
}

void fn_71008e909c(UnkLight_l8e909c* self) {
    if (self->desc == nullptr || self->owner == nullptr)
        return;

    base::math::Vector3 offset = self->offset;
    s32 kind = self->desc->kind;
    base::math::Vector3 position = KindPosition(self->owner->transform.GetTranslation(), kind);
    UnkVec3_b42 angles = TransformAngles(self->owner->transform, kind);

    base::global::StringPoolEntry* shape = self->desc->shape.data;
    if (shape != &g_string_pool->empty && self->owner->shapes != nullptr) {
        u64 key = shape->Key();
        base::math::Matrix44 shape_matrix;
        if (fn_71011735e8(self->owner->shapes, &key, &shape_matrix, 0)) {
            RemoveScale(reinterpret_cast<Transform*>(&shape_matrix));
            position = KindPosition(base::math::Vector3(shape_matrix.m[3], shape_matrix.m[7], shape_matrix.m[11]), kind);
            angles = KindAngles(fn_7100076e30(shape_matrix), kind);
        }
    }

    UnkLightNodeOwner_l8e909c* node_owner = self->node_owner;
    base::math::Matrix44 turn = fn_7100078e54(angles.x, angles.y, angles.z);
    base::math::Vector3 turned =
        TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&turn), &offset);
    base::math::Vector3 placed(position.x + turned.x, position.y + turned.y, position.z + turned.z);
    fn_710020ca64(reinterpret_cast<UnkMatrixNode*>(node_owner->node), &placed);
}
