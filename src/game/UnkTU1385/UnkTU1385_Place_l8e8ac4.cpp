// Unit 1385: places an attached object at its owner's (or the named model frame's) position, shifted by
// an offset turned by the same rotation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkTU129.h"
#include "game/UnkTU1382.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3_b42.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkMat4f;

struct UnkAttachInfo_l8e8ac4 {
    u8 pad_0x0[0x4];
    s32 kind;  // 0x4
    u8 pad_0x8[0x8];
    StringPoolEntry* frame;  // 0x10: a string id
};

struct UnkAttachActor_l8e8ac4 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x228 - 0x94];
    UnkEntity* model;  // 0x228
};
static_assert(__builtin_offsetof(UnkAttachActor_l8e8ac4, model) == 0x228, "layout");

struct UnkAttach_l8e8ac4 {
    u8 pad_0x0[0x8];
    UnkAttachInfo_l8e8ac4* info;    // 0x8
    UnkAttachActor_l8e8ac4* actor;  // 0x10
    u8 pad_0x18[0x4];
    base::math::Vector3 offset;  // 0x1c
    u8 pad_0x28[0x120 - 0x28];
    char* target;  // 0x120
};
static_assert(__builtin_offsetof(UnkAttach_l8e8ac4, target) == 0x120, "layout");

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

static inline base::math::Vector3 PositionForKind(const base::math::Vector3& position, s32 kind) {
    return fn_71008e6254(&position, kind);
}

// The model's frame named by `key`.
static inline bool FrameOf(UnkEntity* model, u64 key, base::math::Matrix44* out) {
    return fn_71011735e8(model, &key, out, 0);
}


// Puts the target at `position` moved by `shift`.
static inline void MoveTo(char* target, const base::math::Vector3& position, const base::math::Vector3& shift) {
    base::math::Vector3 placed(position.x + shift.x, position.y + shift.y, position.z + shift.z);
    fn_7100144458(target, reinterpret_cast<char*>(&placed));
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71008e8ac4(UnkAttach_l8e8ac4* self) {
    if (!self->info)
        return;
    UnkAttachActor_l8e8ac4* actor = self->actor;
    if (!actor)
        return;
    base::math::Vector3 offset = self->offset;
    s32 kind = self->info->kind;
    base::math::Vector3 pos = PositionForKind(actor->xform.GetTranslation(), kind);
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
                pos = PositionForKind(base::math::Vector3(m.m[3], m.m[7], m.m[11]), kind);
                angle = ForKind(AnglesOf(fn_7100076e30(m)), kind);
            }
        }
    }
    char* target = self->target;
    base::math::Matrix44 turn = fn_7100078e54(angle.x, angle.y, angle.z);
    MoveTo(target, pos, TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&turn), &offset));
}
