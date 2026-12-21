// UnkTU1383: places a node at a light's position and rotation, taken from its target's transform (or
// from the target's named attachment when it has one), plus an offset turned by that rotation.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkMatrixNode.h"
#include "game/UnkTU290.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3_b42.h"
#include "game/UnkXformNode.h"
#include "types.h"
#include "game/UnkTU1382.h"

base::math::Vector3 fn_71008e6254(const base::math::Vector3* v, s32 kind);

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

struct UnkLightNode_8e64fc {
    u8 pad_0x0[0x20];
    UnkMatrixNode part;
};

struct UnkLightPlacer_8e64fc {
    u8 pad_0x0[0x8];
    UnkLightSource_8e64fc* source;
    UnkLightTarget_8e64fc* target;
    u8 pad_0x18[0x4];
    base::math::Vector3 offset;
    u8 pad_0x28[0xf8];
    UnkLightNode_8e64fc* node;
};
static_assert(__builtin_offsetof(UnkLightPlacer_8e64fc, offset) == 0x1c, "");
static_assert(__builtin_offsetof(UnkLightPlacer_8e64fc, node) == 0x120, "");

// The translation column of a transform matrix.
static inline base::math::Vector3 Translation(const base::math::Matrix44& m) {
    return base::math::Vector3(m.m[3], m.m[7], m.m[11]);
}

// The position a light of this kind takes from a translation.
static inline base::math::Vector3 PositionFor(const base::math::Vector3& translation, s32 kind) {
    return fn_71008e6254(&translation, kind);
}

static inline base::math::Vector3 AnglesOf(const base::math::Matrix44& m) {
    return fn_7100076acc(reinterpret_cast<const Transform*>(&m));
}

// The rotation a light of this kind takes from rotation angles.
static inline UnkVec3_b42 ForKind(const base::math::Vector3& angles, s32 kind) {
    return fn_71008e62b8(reinterpret_cast<const UnkVec3_b42*>(&angles), kind);
}

// A point turned by a rotation matrix.
static inline base::math::Vector3 Turn(const base::math::Matrix44& rotation, const base::math::Vector3& v) {
    return TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&rotation), &v);
}

static inline base::math::Vector3 Add(const base::math::Vector3& a, const base::math::Vector3& b) {
    return base::math::Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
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

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71008e64fc(UnkLightPlacer_8e64fc* self) {
    if (!self->source || !self->target)
        return;

    base::math::Vector3 offset = self->offset;
    s32 kind = self->source->kind;
    base::math::Vector3 pos = PositionFor(Translation(self->target->matrix), kind);
    UnkVec3_b42 rot = ForKind(AnglesOf(Unscaled(self->target)), kind);

    const base::global::CStrId& name = self->source->name;
    UnkEntity* entity;
    if (name.data != &g_string_pool->empty && (entity = self->target->entity) != nullptr) {
        base::math::Matrix44 world;
        if (FindAttachment(entity, name, &world)) {
            base::math::Vector3 scale = fn_7100076cec(reinterpret_cast<Transform*>(&world));
            if (scale.x != 0.0f && scale.y != 0.0f && scale.z != 0.0f)
                fn_71000774fc(reinterpret_cast<Transform*>(&world));
            pos = PositionFor(Translation(world), kind);
            rot = ForKind(AnglesOf(fn_7100076e30(world)), kind);
        }
    }

    UnkLightNode_8e64fc* node = self->node;
    base::math::Vector3 placed = Add(pos, Turn(fn_7100078e54(rot.x, rot.y, rot.z), offset));
    fn_710020ca64(&node->part, &placed);
}
