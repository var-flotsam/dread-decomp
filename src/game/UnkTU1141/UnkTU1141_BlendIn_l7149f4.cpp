// Unit 1141 (animation channels): blends another weighted transform into this one by `t`, with the sum of the
// weights (mode 1) or the larger one; an empty channel takes the other's transform scaled by `t`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkOneVector3.h"
#include "base/math/UnkZeroVector3.h"
#include "game/UnkQuatRet_b0172.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU54.h"
#include "game/UnkTUInit.h"
#include "types.h"

using base::math::CVector3D;
using base::math::CVector4D;
using base::math::Matrix44;
using base::math::UnkVector4D;

struct UnkQuat_b0172 {
    f32 x, y, z, w;
};
struct UnkTrsVec3;
struct UnkTrsQuat;
UnkQuatRet_b0172 MatrixToQuaternion(const base::math::Matrix44* mat);
UnkQuat_b0172 fn_7100079fb0(const UnkQuat_b0172* q);
Matrix44 fn_7100078b24(const UnkTrsVec3* pos, const UnkTrsQuat* q, const UnkTrsVec3* scale);

// Component by component, as the original copies a position.
inline void CopyVector(CVector3D* dst, const CVector3D& src) {
    dst->x = src.x;
    dst->y = src.y;
    dst->z = src.z;
}

static inline CVector3D Scaled(const CVector3D& v, f32 s) {
    return CVector3D{v.x * s, v.y * s, v.z * s};
}

static inline CVector3D Scaled(f32 s, const CVector3D& v) {
    return CVector3D{s * v.x, s * v.y, s * v.z};
}

static inline CVector3D Sum(const CVector3D& a, const CVector3D& b) {
    return CVector3D{a.x + b.x, a.y + b.y, a.z + b.z};
}

static inline CVector3D TranslationOf(const f32* m) {
    return CVector3D{m[3], m[7], m[11]};
}

// A transform with a channel mask, a translation and a weight.
struct UnkWeighted_l7149f4 {
    f32 matrix[16];
    f32 field_0x40[6];
    u32 flags;  // 0x58
    u32 mask;
    CVector3D position;  // 0x60
    f32 weight;

    bool IsActive() const { return weight > 0.0f && mask != 0; }
    const Matrix44& GetMatrix() const { return fn_710002614c(reinterpret_cast<const Matrix44*>(this)); }
    // Takes the matrix; the parts the unit's header names stay out of date.
    void SetMatrix(const Matrix44& value) {
        base::math::CopyMatrix(reinterpret_cast<Matrix44*>(matrix), value);
        flags = (flags | 8) & ~g_unk_717270ec80.field_0x0;
    }
    // Takes a matrix that counts with `new_weight` for the channels of `new_mask`.
    void Set(const Matrix44& value, u32 new_mask, f32 new_weight) {
        weight = new_weight;
        CVector3D new_position;
        if (new_mask & 2)
            new_position = Scaled(1.0f / new_weight, TranslationOf(value.m));
        else
            new_position = g_unk_710164779c;
        CopyVector(&position, new_position);
        SetMatrix(value);
        mask = new_mask;
    }
};
static_assert(sizeof(UnkWeighted_l7149f4) == 0x70, "UnkWeighted_l7149f4 layout");

static inline const CVector4D& AsVector(const UnkQuatRet_b0172& q) {
    return reinterpret_cast<const CVector4D&>(q);
}

// The transform's translation and rotation, `t` of each.
static inline Matrix44 PartOf(const UnkWeighted_l7149f4* transform, f32 t) {
    CVector3D translation = Scaled(TranslationOf(transform->matrix), t);
    UnkVector4D scaled(
        static_cast<const CVector4D&>(AsVector(MatrixToQuaternion(&transform->GetMatrix())) * t));
    UnkQuat_b0172 rotation = fn_7100079fb0(reinterpret_cast<const UnkQuat_b0172*>(&scaled));
    return fn_7100078b24(reinterpret_cast<const UnkTrsVec3*>(&translation),
                         reinterpret_cast<const UnkTrsQuat*>(&rotation),
                         reinterpret_cast<const UnkTrsVec3*>(&g_vector3d_one));
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71007149f4(UnkWeighted_7100714808* target, const UnkWeighted_7100714808* source, f32 t, s32 mode) {
    auto* self = reinterpret_cast<UnkWeighted_l7149f4*>(target);
    auto* other = reinterpret_cast<const UnkWeighted_l7149f4*>(source);
    if (!other->IsActive() || !(t > 0.0f))
        return;
    if (t == 1.0f) {
        fn_7100714604(target, source);
        return;
    }
    if (self->IsActive()) {
        const Matrix44& from = self->GetMatrix();
        const Matrix44& to = other->GetMatrix();
        Matrix44 blended = fn_7100078834(reinterpret_cast<const UnkKeyedEntry*>(&from), &to, t);
        self->SetMatrix(blended);
        self->mask = self->mask | other->mask;
        f32 weight = self->weight;
        f32 other_weight = other->weight;
        if (mode == 1) {
            f32 total = weight + other_weight;
            f32 kept = 1.0f - t;
            f32 inverse = 1.0f / total;
            CVector3D old = self->position;
            CVector3D added = other->position;
            f32 x = inverse * (weight * (kept * old.x)) + inverse * (other_weight * (added.x * t));
            f32 y = inverse * (weight * (kept * old.y)) + inverse * (other_weight * (added.y * t));
            f32 z = inverse * (weight * (kept * old.z)) + inverse * (other_weight * (added.z * t));
            self->position.x = x;
            self->position.y = y;
            self->position.z = z;
            self->weight = total;
        } else {
            f32 x = self->matrix[3];
            f32 y = self->matrix[7];
            f32 z = self->matrix[11];
            f32 larger = weight > other_weight ? weight : other_weight;
            self->weight = larger;
            f32 inverse = 1.0f / larger;
            self->position.x = inverse * x;
            self->position.y = inverse * y;
            self->position.z = inverse * z;
        }
    } else {
        Matrix44 part = PartOf(other, t);
        if (other->weight > 0.0f) {
            if (u32 mask = other->mask)
                self->Set(part, mask, other->weight);
        }
    }
}
