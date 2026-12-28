// Unit 1387: aims the light's direction. Takes the object's rotation (its world matrix with the translation
// dropped and the scale divided out), or the named model frame's, turns its angles through fn_71008e62b8 and
// points the light at a position rotated by them and the offset.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkTU1382.h"
#include "game/UnkTU251.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3_b42.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkMat4f;

// The point the final matrix places.
__attribute__((visibility("hidden"))) extern const base::math::Vector3 g_unk_710164b1cc;

struct UnkAimInfo_l8e9c78 {
    u8 pad_0x0[0x4];
    s32 kind;  // 0x4
    u8 pad_0x8[0x8];
    StringPoolEntry* frame;  // 0x10: a string id
};

struct UnkAimActor_l8e9c78 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x228 - 0x94];
    UnkEntity* model;  // 0x228
};
static_assert(__builtin_offsetof(UnkAimActor_l8e9c78, model) == 0x228, "layout");

struct UnkAimNode_l8e9c78 {
    u8 pad_0x0[0x30];
    base::math::Vector3 pos;  // 0x30
    u8 pad_0x3c[0x1b8 - 0x3c];
    bool dirty;  // 0x1b8
};

struct UnkAimObject_l8e9c78 {
    u8 pad_0x0[0x78];
    UnkAimNode_l8e9c78* node;  // 0x78
};

struct UnkAimTarget_l8e9c78 {
    u8 pad_0x0[0x138];
    UnkAimObject_l8e9c78* object;  // 0x138
};

struct UnkAimOffset_l8e9c78 {
    f32 x, y, z;
};

struct UnkAim_l8e9c78 {
    u8 pad_0x0[0x8];
    UnkAimInfo_l8e9c78* info;    // 0x8
    UnkAimActor_l8e9c78* actor;  // 0x10
    u8 pad_0x18[0x48 - 0x18];
    UnkAimOffset_l8e9c78 offset;  // 0x48
    u8 pad_0x54[0x120 - 0x54];
    UnkAimTarget_l8e9c78* target;  // 0x120
};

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

static inline base::math::Vector3 Place(const base::math::Matrix44& m) {
    return TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&m), &g_unk_710164b1cc);
}

// The model's frame named by `key`.
static inline bool FrameOf(UnkEntity* model, u64 key, base::math::Matrix44* out) {
    return fn_71011735e8(model, &key, out, 0);
}

void fn_71008e9c78(UnkAim_l8e9c78* self) {
    if (!self->info)
        return;
    UnkAimActor_l8e9c78* actor = self->actor;
    if (!actor)
        return;
    UnkAimOffset_l8e9c78 offset = self->offset;
    s32 kind = self->info->kind;
    UnkVec3_b42 angle = ForKind(AnglesOf(Unscaled(actor->xform)), kind);
    StringPoolEntry* frame = self->info->frame;
    if (frame != &g_string_pool->empty) {
        if (UnkEntity* model = self->actor->model) {
            base::math::Matrix44 m;
            if (FrameOf(model, frame->Key(), &m)) {
                Transform* xform = reinterpret_cast<Transform*>(&m);
                base::math::Vector3 s = fn_7100076cec(xform);
                if (s.x != 0.0f && s.y != 0.0f && s.z != 0.0f)
                    fn_71000774fc(xform);
                angle = ForKind(AnglesOf(fn_7100076e30(m)), kind);
            }
        }
    }
    UnkAimTarget_l8e9c78* target = self->target;
    base::math::Vector3 pos = Place(fn_71000127c8(fn_7100078e54(angle.x, angle.y, angle.z),
                                                  fn_7100078e54(offset.x, offset.y, offset.z)));
    UnkAimObject_l8e9c78* object = target->object;
    UnkAimNode_l8e9c78* node = object->node;
    node->pos = pos;
    node->dirty = true;
    fn_71001bdc3c(object);
}
