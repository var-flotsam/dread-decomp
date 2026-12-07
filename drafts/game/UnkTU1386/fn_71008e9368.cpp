// Unit 1386 (tools/tu_map.py): places the target's node, as unit 1383's fn_71008e67c8 does, at a scaled
// distance. Takes the actor's rotation (its world matrix with the translation dropped and the scale divided out),
// turns its angles through fn_71008e62b8 (or, when the actor's model has the named frame, that frame's angles),
// and moves the target node to the point g_unk_710164b1c0 rotated by them and the offset, times the scale at
// +0xb4. Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkTU251.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkMat4f;

// The rotation matrix for three angles, returned through x8.
base::math::Matrix44 fn_7100078e54(f32 x, f32 y, f32 z);
// The rotation part of a transform, returned through x8.
base::math::Matrix44 fn_7100076e30(Transform* x);
base::math::CVector3D fn_71008e62b8(const base::math::CVector3D* angles, u32 kind);
// The point the final matrix places.
__attribute__((visibility("hidden"))) extern const base::math::CVector3D g_unk_710164b1c0;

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
    base::math::CVector3D pos;  // 0x30
    u8 pad_0x3c[0x1b8 - 0x3c];
    bool dirty;  // 0x1b8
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
    const base::math::CVector3D& scale = xform.scale;
    return fn_71000127c8(fn_7100079138(Inverse(scale.x), Inverse(scale.y), Inverse(scale.z)), rotation);
}

static inline base::math::CVector3D AngleOf(const base::math::Matrix44& m, u32 kind) {
    base::math::CVector3D angles = fn_7100076acc(reinterpret_cast<const Transform*>(&m));
    return fn_71008e62b8(&angles, kind);
}

// Where the matrix places the point g_unk_710164b1c0.
static inline base::math::CVector3D Place(const base::math::Matrix44& m) {
    return TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&m), &g_unk_710164b1c0);
}

// The model's frame named by `key`.
static inline bool FrameOf(UnkEntity* model, u64 key, base::math::Matrix44* out) {
    return fn_71011735e8(model, &key, out, 0);
}

void fn_71008e9368(UnkPlace_l8e9368* self) {
    if (!self->info)
        return;
    UnkPlaceActor_l8e9368* actor = self->actor;
    if (!actor)
        return;
    UnkPlaceOffset_l8e9368 offset = self->offset;
    u32 kind = self->info->kind;
    base::math::CVector3D angle = AngleOf(Unscaled(actor->xform), kind);
    StringPoolEntry* frame = self->info->frame;
    if (frame != &g_string_pool->empty) {
        if (UnkEntity* model = self->actor->model) {
            base::math::Matrix44 m;
            if (FrameOf(model, frame->Key(), &m)) {
                Transform* xform = reinterpret_cast<Transform*>(&m);
                base::math::CVector3D s = fn_7100076cec(xform);
                if (s.x != 0.0f && s.y != 0.0f && s.z != 0.0f)
                    fn_71000774fc(xform);
                base::math::Matrix44 r = fn_7100076e30(xform);
                base::math::CVector3D angles = fn_7100076acc(reinterpret_cast<const Transform*>(&r));
                angle = fn_71008e62b8(&angles, kind);
            }
        }
    }
    UnkPlaceTarget_l8e9368* target = self->target;
    base::math::CVector3D pos = Place(fn_71000127c8(fn_7100078e54(angle.x, angle.y, angle.z),
                                       fn_7100078e54(offset.x, offset.y, offset.z)));
    f32 scale = self->scale;
    f32 x = scale * pos.x;
    f32 y = scale * pos.y;
    f32 z = scale * pos.z;
    UnkPlaceObject_l8e9368* object = target->object;
    UnkPlaceNode_l8e9368* node = object->node;
    node->dirty = true;
    node->pos.x = x;
    node->pos.y = y;
    node->pos.z = z;
    fn_71001bdc3c(object);
}
