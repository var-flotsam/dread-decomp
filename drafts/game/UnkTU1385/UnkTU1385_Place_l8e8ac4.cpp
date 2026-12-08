// UnkTU1385: places an attached object at its owner's (or the named bone's) position and rotation,
// shifted by an offset in the rotated frame. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3_b42.h"
#include "game/UnkXformNode.h"
#include "types.h"

base::math::Vector3 fn_71008e6254(const base::math::Vector3* v, s32 kind);
UnkVec3_b42 fn_71008e62b8(const UnkVec3_b42* value, s32 mode);
base::math::Matrix44 fn_7100076e30(const base::math::Matrix44& src);
base::math::Matrix44 fn_7100078e54(f32 a, f32 b, f32 c);
char* fn_7100144458(char* p0, char* p1);

struct UnkAttachDesc_8e8ac4 {
    u8 pad_0x0[4];
    s32 kind;  // 0x4
    u8 pad_0x8[8];
    base::global::StringPoolEntry* bone;  // 0x10
};

struct UnkAttachOwner_8e8ac4 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x228 - 0x94];
    UnkEntity* entity;  // 0x228
};
static_assert(__builtin_offsetof(UnkAttachOwner_8e8ac4, entity) == 0x228, "entity");

struct UnkAttach_8e8ac4 {
    u8 pad_0x0[8];
    UnkAttachDesc_8e8ac4* desc;     // 0x8
    UnkAttachOwner_8e8ac4* owner;   // 0x10
    u8 pad_0x18[4];
    base::math::Vector3 offset;     // 0x1c
    u8 pad_0x28[0x120 - 0x28];
    char* target;  // 0x120
};
static_assert(__builtin_offsetof(UnkAttach_8e8ac4, target) == 0x120, "target");

// A position for the attachment kind.
inline base::math::Vector3 KindPosition(base::math::Vector3 position, s32 kind) {
    return fn_71008e6254(&position, kind);
}

// Rotation angles for the attachment kind.
inline UnkVec3_b42 KindAngles(base::math::Vector3 angles, s32 kind) {
    return fn_71008e62b8(reinterpret_cast<const UnkVec3_b42*>(&angles), kind);
}

// The rotation angles of a matrix.
inline base::math::Vector3 MatrixAngles(const base::math::Matrix44& m) {
    return fn_7100076acc(reinterpret_cast<const Transform*>(&m));
}

// The matrix without its translation.
inline base::math::Matrix44 WithoutTranslation(const base::math::Matrix44& world) {
    base::math::Matrix44 r;
    base::math::CopyMatrix(&r, world);
    r.m[3] = 0.0f;
    r.m[7] = 0.0f;
    r.m[11] = 0.0f;
    return r;
}

// The owner's rotation angles with its scale taken out.
inline UnkVec3_b42 OwnerAngles(UnkAttachOwner_8e8ac4* owner, s32 kind) {
    base::math::Matrix44 rotation = WithoutTranslation(owner->xform.GetMatrix());
    const base::math::Vector3& scale = owner->xform.scale;
    f32 sx = scale.x == 0.0f ? 1.0f : 1.0f / scale.x;
    f32 sy = scale.y == 0.0f ? 1.0f : 1.0f / scale.y;
    f32 sz = scale.z == 0.0f ? 1.0f : 1.0f / scale.z;
    base::math::Matrix44 unscaled = fn_71000127c8(fn_7100079138(sx, sy, sz), rotation);
    return KindAngles(MatrixAngles(unscaled), kind);
}

inline bool GetBoneMatrix(UnkEntity* entity, u64 key, base::math::Matrix44* out) {
    return fn_71011735e8(entity, &key, out, 0);
}

void fn_71008e8ac4(UnkAttach_8e8ac4* self) {
    if (!self->desc || !self->owner)
        return;

    base::math::Vector3 offset = self->offset;
    s32 kind = self->desc->kind;
    base::math::Vector3 pos = KindPosition(self->owner->xform.GetTranslation(), kind);
    UnkVec3_b42 dir = OwnerAngles(self->owner, kind);

    base::global::StringPoolEntry* bone = self->desc->bone;
    if (bone != &g_string_pool->empty && self->owner->entity) {
        base::math::Matrix44 boneMatrix;
        if (GetBoneMatrix(self->owner->entity, bone->Key(), &boneMatrix)) {
            base::math::Vector3 boneScale = fn_7100076cec(reinterpret_cast<Transform*>(&boneMatrix));
            if (boneScale.x != 0.0f && boneScale.y != 0.0f && boneScale.z != 0.0f)
                fn_71000774fc(reinterpret_cast<Transform*>(&boneMatrix));
            pos = KindPosition(base::math::Vector3(boneMatrix.m[3], boneMatrix.m[7], boneMatrix.m[11]), kind);
            dir = KindAngles(MatrixAngles(fn_7100076e30(boneMatrix)), kind);
        }
    }

    char* target = self->target;
    base::math::Matrix44 turn = fn_7100078e54(dir.x, dir.y, dir.z);
    base::math::Vector3 shift =
        TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&turn), &offset);
    base::math::Vector3 placed(pos.x + shift.x, pos.y + shift.y, pos.z + shift.z);
    fn_7100144458(target, reinterpret_cast<char*>(&placed));
}
