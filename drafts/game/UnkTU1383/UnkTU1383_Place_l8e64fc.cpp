// UnkTU1383: places a node at a light's position and rotation, taken from its target's transform (or
// from the target's named attachment when it has one), plus an offset turned by that rotation.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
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

struct UnkLightSource_8e64fc {
    u8 pad_0x0[0x4];
    s32 kind;
    u8 pad_0x8[0x8];
    base::global::CStrId name;
};

struct UnkLightTarget_8e64fc {
    u8 pad_0x0[0x38];
    base::math::Matrix44 matrix;  // the transform: its matrix first
    u8 pad_0x78[0xc];
    f32 scale[3];
    u8 pad_0x90[0x198];
    UnkEntity* entity;
};
static_assert(__builtin_offsetof(UnkLightTarget_8e64fc, scale) == 0x84, "");
static_assert(__builtin_offsetof(UnkLightTarget_8e64fc, entity) == 0x228, "");

struct UnkLightPlacer_8e64fc {
    u8 pad_0x0[0x8];
    UnkLightSource_8e64fc* source;
    UnkLightTarget_8e64fc* target;
    u8 pad_0x18[0x4];
    base::math::Vector3 offset;
    u8 pad_0x28[0xf8];
    UnkMatrixNode* node;
};
static_assert(__builtin_offsetof(UnkLightPlacer_8e64fc, offset) == 0x1c, "");
static_assert(__builtin_offsetof(UnkLightPlacer_8e64fc, node) == 0x120, "");

// The position a light of this kind takes from a transform matrix.
static inline base::math::Vector3 LightPosition(const base::math::Matrix44& m, s32 kind) {
    base::math::Vector3 translation(m.m[3], m.m[7], m.m[11]);
    return fn_71008e6254(&translation, kind);
}

// The rotation a light of this kind takes from a matrix with no scale.
static inline UnkVec3_b42 LightRotation(const base::math::Matrix44& unscaled, s32 kind) {
    base::math::Vector3 angles = fn_7100076acc(reinterpret_cast<const Transform*>(&unscaled));
    return fn_71008e62b8(reinterpret_cast<const UnkVec3_b42*>(&angles), kind);
}

// The target's rotation matrix: its matrix without translation, the scale divided out.
static inline base::math::Matrix44 Unscaled(UnkLightTarget_8e64fc* target) {
    const base::math::Matrix44& src = fn_710002614c(&target->matrix);
    base::math::Matrix44 m;
    base::math::CopyMatrix(&m, src);
    m.m[3] = 0.0f;
    m.m[7] = 0.0f;
    m.m[11] = 0.0f;
    f32 sx = target->scale[0] == 0.0f ? 1.0f : 1.0f / target->scale[0];
    f32 sy = target->scale[1] == 0.0f ? 1.0f : 1.0f / target->scale[1];
    f32 sz = target->scale[2] == 0.0f ? 1.0f : 1.0f / target->scale[2];
    return fn_71000127c8(fn_7100079138(sx, sy, sz), m);
}

// The world matrix of the entity's attachment by this name, if it has one.
static inline bool FindAttachment(UnkEntity* entity, const base::global::CStrId& name, base::math::Matrix44* out) {
    u64 key = name.data->Key();
    return fn_71011735e8(entity, &key, out, 0);
}

void fn_71008e64fc(UnkLightPlacer_8e64fc* self) {
    if (!self->source || !self->target)
        return;

    base::math::Vector3 offset = self->offset;
    s32 kind = self->source->kind;
    base::math::Vector3 pos = LightPosition(self->target->matrix, kind);
    UnkVec3_b42 rot = LightRotation(Unscaled(self->target), kind);

    const base::global::CStrId& name = self->source->name;
    UnkEntity* entity;
    if (name.data != &g_string_pool->empty && (entity = self->target->entity) != nullptr) {
        base::math::Matrix44 world;
        if (FindAttachment(entity, name, &world)) {
            base::math::Vector3 scale = fn_7100076cec(reinterpret_cast<Transform*>(&world));
            if (scale.x != 0.0f && scale.y != 0.0f && scale.z != 0.0f)
                fn_71000774fc(reinterpret_cast<Transform*>(&world));
            pos = LightPosition(world, kind);
            rot = LightRotation(fn_7100076e30(world), kind);
        }
    }

    UnkMatrixNode* node = self->node;
    base::math::Matrix44 rotation = fn_7100078e54(rot.x, rot.y, rot.z);
    base::math::Vector3 turned =
        TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&rotation), &offset);
    base::math::Vector3 placed(pos.x + turned.x, pos.y + turned.y, pos.z + turned.z);
    fn_710020ca64(node, &placed);
}
