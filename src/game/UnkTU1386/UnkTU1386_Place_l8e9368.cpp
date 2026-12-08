// Unit 1386: places the target's node at a scaled distance, rotated by the actor's angles (or those of a
// named frame of its model) and an offset. Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkTU251.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3_b42.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkMat4f;

// The rotation matrix for three angles, returned through x8.
base::math::Matrix44 fn_7100078e54(f32 x, f32 y, f32 z);
// The rotation part of a transform, returned through x8.
base::math::Matrix44 fn_7100076e30(const base::math::Matrix44& src);
UnkVec3_b42 fn_71008e62b8(const UnkVec3_b42* value, s32 mode);
// The point the final matrix places.
__attribute__((visibility("hidden"))) extern const base::math::Vector3 g_unk_710164b1c0;

struct UnkPlaceInfo_l8e9368 {
    u8 pad_0x0[0x4];
    u32 kind;  // 0x4
    u8 pad_0x8[0x8];
    StringPoolEntry* frame;  // 0x10: a string id
};

struct UnkPlaceActor_l8e9368 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x228 - 0x94];
    UnkEntity* model;  // 0x228
};
static_assert(__builtin_offsetof(UnkPlaceActor_l8e9368, model) == 0x228, "layout");

struct UnkPlaceNode_l8e9368 {
    u8 pad_0x0[0x30];
    base::math::Vector3 pos;  // 0x30
    u8 pad_0x3c[0x1b8 - 0x3c];
    bool dirty;  // 0x1b8

    void SetPos(f32 x, f32 y, f32 z) {
        dirty = true;
        pos.x = x;
        pos.y = y;
        pos.z = z;
    }
};

struct UnkPlaceObject_l8e9368 {
    u8 pad_0x0[0x78];
    UnkPlaceNode_l8e9368* node;  // 0x78
};

struct UnkPlaceTarget_l8e9368 {
    u8 pad_0x0[0x138];
    UnkPlaceObject_l8e9368* object;  // 0x138
};

struct UnkPlaceOffset_l8e9368 {
    f32 x, y, z;
};

struct UnkPlace_l8e9368 {
    u8 pad_0x0[0x8];
    UnkPlaceInfo_l8e9368* info;    // 0x8
    UnkPlaceActor_l8e9368* actor;  // 0x10
    u8 pad_0x18[0x48 - 0x18];
    UnkPlaceOffset_l8e9368 offset;  // 0x48
    u8 pad_0x54[0xb4 - 0x54];
    f32 scale;  // 0xb4
    u8 pad_0xb8[0x120 - 0xb8];
    UnkPlaceTarget_l8e9368* target;  // 0x120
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

// The angles fn_71008e62b8 makes of `angles` for `kind`.
static inline UnkVec3_b42 Turn(const base::math::Vector3& angles, s32 kind) {
    return fn_71008e62b8(reinterpret_cast<const UnkVec3_b42*>(&angles), kind);
}

static inline UnkVec3_b42 AngleOf(const base::math::Matrix44& m, s32 kind) {
    base::math::Vector3 angles = fn_7100076acc(reinterpret_cast<const Transform*>(&m));
    return fn_71008e62b8(reinterpret_cast<const UnkVec3_b42*>(&angles), kind);
}

// Where the matrix places the point g_unk_710164b1c0.
static inline base::math::Vector3 Place(const base::math::Matrix44& m) {
    return TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&m), &g_unk_710164b1c0);
}

// The model's frame named by `key`.
static inline bool FrameOf(UnkEntity* model, u64 key, base::math::Matrix44* out) {
    return fn_71011735e8(model, &key, out, 0);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71008e9368(UnkPlace_l8e9368* self) {
    if (!self->info)
        return;
    UnkPlaceActor_l8e9368* actor = self->actor;
    if (!actor)
        return;
    UnkPlaceOffset_l8e9368 offset = self->offset;
    s32 kind = self->info->kind;
    UnkVec3_b42 angle =AngleOf(Unscaled(actor->xform), kind);
    StringPoolEntry* frame = self->info->frame;
    if (frame != &g_string_pool->empty) {
        if (UnkEntity* model = self->actor->model) {
            base::math::Matrix44 m;
            if (FrameOf(model, frame->Key(), &m)) {
                Transform* xform = reinterpret_cast<Transform*>(&m);
                base::math::Vector3 s = fn_7100076cec(xform);
                if (s.x != 0.0f && s.y != 0.0f && s.z != 0.0f)
                    fn_71000774fc(xform);
                base::math::Matrix44 r = fn_7100076e30(m);
                UnkVec3_b42 frameAngle = Turn(fn_7100076acc(reinterpret_cast<const Transform*>(&r)), kind);
                angle = frameAngle;
            }
        }
    }
    UnkPlaceTarget_l8e9368* target = self->target;
    base::math::Vector3 pos = Place(fn_71000127c8(fn_7100078e54(angle.x, angle.y, angle.z),
                                       fn_7100078e54(offset.x, offset.y, offset.z)));
    f32 scale = self->scale;
    UnkPlaceObject_l8e9368* object = target->object;
    object->node->SetPos(scale * pos.x, scale * pos.y, scale * pos.z);
    fn_71001bdc3c(object);
}
