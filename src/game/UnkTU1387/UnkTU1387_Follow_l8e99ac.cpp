// Unit 1387: places a node at an offset from the actor (or from its model's named frame), turned by the
// actor's (or frame's) rotation with the scale taken out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkTU1382.h"
#include "game/UnkTU290.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3_b42.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkFollowInfo_l8e99ac {
    u8 pad_0x0[0x4];
    s32 kind;  // 0x4
    u8 pad_0x8[0x8];
    StringPoolEntry* frame;  // 0x10: a string id
};

struct UnkFollowActor_l8e99ac {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x228 - 0x94];
    UnkEntity* model;  // 0x228
};
static_assert(__builtin_offsetof(UnkFollowActor_l8e99ac, model) == 0x228, "layout");

struct UnkFollowTarget_l8e99ac {
    u8 pad_0x0[0x20];
    u8 node_0x20[0x10];
};

struct UnkFollow_l8e99ac {
    u8 pad_0x0[0x8];
    UnkFollowInfo_l8e99ac* info;    // 0x8
    UnkFollowActor_l8e99ac* actor;  // 0x10
    u8 pad_0x18[0x4];
    base::math::Vector3 offset;  // 0x1c
    u8 pad_0x28[0x120 - 0x28];
    UnkFollowTarget_l8e99ac* target;  // 0x120
};
static_assert(__builtin_offsetof(UnkFollow_l8e99ac, target) == 0x120, "layout");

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

static inline base::math::Vector3 PositionFor(const base::math::Vector3& translation, s32 kind) {
    return fn_71008e6254(&translation, kind);
}

static inline base::math::Vector3 AnglesOf(const base::math::Matrix44& m) {
    return fn_7100076acc(reinterpret_cast<const Transform*>(&m));
}

static inline UnkVec3_b42 ForKind(const base::math::Vector3& angles, s32 kind) {
    return fn_71008e62b8(reinterpret_cast<const UnkVec3_b42*>(&angles), kind);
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
void fn_71008e99ac(UnkFollow_l8e99ac* self) {
    if (!self->info)
        return;
    UnkFollowActor_l8e99ac* actor = self->actor;
    if (!actor)
        return;
    base::math::Vector3 offset = self->offset;
    s32 kind = self->info->kind;
    base::math::Vector3 position = PositionFor(actor->xform.GetTranslation(), kind);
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
                position = PositionFor(base::math::Vector3(m.m[3], m.m[7], m.m[11]), kind);
                angle = ForKind(AnglesOf(fn_7100076e30(m)), kind);
            }
        }
    }
    UnkFollowTarget_l8e99ac* target = self->target;
    base::math::Vector3 placed = Add(position, Turn(fn_7100078e54(angle.x, angle.y, angle.z), offset));
    fn_710020ca64(reinterpret_cast<UnkMatrixNode*>(target->node_0x20), &placed);
}
