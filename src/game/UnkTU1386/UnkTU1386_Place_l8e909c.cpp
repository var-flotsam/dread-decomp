// Unit 1386: places a light's node at the actor's position and rotation (or those of a named frame of its
// model), adjusted for the light's kind, plus the offset turned by that rotation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkMatrixNode.h"
#include "game/UnkTU1382.h"
#include "game/UnkTU290.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3_b42.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkPlaceInfo_l8e909c {
    u8 pad_0x0[0x4];
    s32 kind;  // 0x4
    u8 pad_0x8[0x8];
    StringPoolEntry* frame;  // 0x10: a string id
};

struct UnkPlaceActor_l8e909c {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x228 - 0x94];
    UnkEntity* model;  // 0x228
};
static_assert(__builtin_offsetof(UnkPlaceActor_l8e909c, model) == 0x228, "layout");

struct UnkPlaceTarget_l8e909c {
    u8 pad_0x0[0x20];
    UnkMatrixNode part;  // 0x20
};

struct UnkPlace_l8e909c {
    u8 pad_0x0[0x8];
    UnkPlaceInfo_l8e909c* info;    // 0x8
    UnkPlaceActor_l8e909c* actor;  // 0x10
    u8 pad_0x18[0x4];
    base::math::Vector3 offset;  // 0x1c
    u8 pad_0x28[0x120 - 0x28];
    UnkPlaceTarget_l8e909c* target;  // 0x120
};
static_assert(__builtin_offsetof(UnkPlace_l8e909c, target) == 0x120, "layout");

static inline f32 Inverse(f32 v) {
    return v == 0.0f ? 1.0f : 1.0f / v;
}

// The actor's rotation: its world matrix without the translation, with the scale divided out.
static inline base::math::Matrix44 Unscaled(Transform& xform) {
    const base::math::Matrix44& world = xform.GetMatrix();
    base::math::Matrix44 rotation;
    base::math::CopyMatrix(&rotation, world);
    rotation.m[3] = 0.0f;
    rotation.m[7] = 0.0f;
    rotation.m[11] = 0.0f;
    const base::math::Vector3& scale = xform.scale;
    return fn_71000127c8(fn_7100079138(Inverse(scale.x), Inverse(scale.y), Inverse(scale.z)), rotation);
}

static inline base::math::Vector3 AnglesOf(const base::math::Matrix44& m) {
    return fn_7100076acc(reinterpret_cast<const Transform*>(&m));
}

static inline UnkVec3_b42 ForKind(const base::math::Vector3& angles, s32 kind) {
    return fn_71008e62b8(reinterpret_cast<const UnkVec3_b42*>(&angles), kind);
}

// The position a light of this kind takes from a translation.
static inline base::math::Vector3 PositionFor(const base::math::Vector3& translation, s32 kind) {
    return fn_71008e6254(&translation, kind);
}

// The translation column of a transform matrix.
static inline base::math::Vector3 Translation(const base::math::Matrix44& m) {
    return base::math::Vector3(m.m[3], m.m[7], m.m[11]);
}

// The model's frame named by `key`.
static inline bool FrameOf(UnkEntity* model, u64 key, base::math::Matrix44* out) {
    return fn_71011735e8(model, &key, out, 0);
}

// A point turned by a rotation matrix.
static inline base::math::Vector3 Turn(const base::math::Matrix44& rotation, const base::math::Vector3& v) {
    return TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&rotation), &v);
}

static inline base::math::Vector3 Add(const base::math::Vector3& a, const base::math::Vector3& b) {
    base::math::Vector3 sum;
    sum.x = a.x + b.x;
    sum.y = a.y + b.y;
    sum.z = a.z + b.z;
    return sum;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71008e909c(UnkPlace_l8e909c* self) {
    if (!self->info || !self->actor)
        return;

    base::math::Vector3 offset = self->offset;
    s32 kind = self->info->kind;
    base::math::Vector3 pos = PositionFor(self->actor->xform.GetTranslation(), kind);
    UnkVec3_b42 angle = ForKind(AnglesOf(Unscaled(self->actor->xform)), kind);

    StringPoolEntry* frame = self->info->frame;
    if (frame != &g_string_pool->empty) {
        if (UnkEntity* model = self->actor->model) {
            base::math::Matrix44 m;
            if (FrameOf(model, frame->Key(), &m)) {
                Transform* xform = reinterpret_cast<Transform*>(&m);
                base::math::Vector3 s = fn_7100076cec(xform);
                if (s.x != 0.0f && s.y != 0.0f && s.z != 0.0f)
                    fn_71000774fc(xform);
                pos = PositionFor(Translation(m), kind);
                angle = ForKind(AnglesOf(fn_7100076e30(m)), kind);
            }
        }
    }

    UnkPlaceTarget_l8e909c* target = self->target;
    base::math::Vector3 placed = Add(pos, Turn(fn_7100078e54(angle.x, angle.y, angle.z), offset));
    fn_710020ca64(&target->part, &placed);
}
