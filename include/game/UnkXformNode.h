// Transform node with a 3x4 matrix and lazily cached angles and scale (shared by the setters
// in src/game_s1/). Flag bits in flags_0x70: 2 angles valid, 4 scale valid, 8 matrix valid.
#pragma once
#include "base/math/Matrix44.h"
#include "base/math/CVector.h"
#include "types.h"

typedef u32 __attribute__((may_alias)) a_u32;

// Transform (inferred name; no reflection type, RTTI or string names it): a row-major 4x4 matrix
// (rotation and scale in the upper-left 3x3, translation in column 3) with its rotation angles and
// scale cached lazily. Flag bits: 2 angles valid, 4 scale valid, 8 matrix valid. The name rests on
// its code: fn_7100025624 constructs one as the identity (unit matrix, zero angles, unit scale, every
// flag valid); fn_710002614c, when the matrix is not valid, rebuilds it from the translation, the
// angles and the scale (fn_71000791a8), deriving those first (fn_7100079b18, fn_7100076cec) when
// they are not valid either. UnkXformNode embeds one at +0x18; an actor holds its own at +0x38.
struct Transform {
    f32 m[4][4];
    base::math::CVector3D angle;  // 0x40
    base::math::CVector3D scale;  // 0x4c
    u32 flags;       // 0x58

    inline const base::math::Matrix44& GetMatrix();
    inline base::math::CVector3D GetTranslation() const;
    inline void SetTranslation(const base::math::CVector3D& v);
    inline base::math::CVector3D GetAngle();
    inline base::math::CVector3D GetScale();
    inline void SetAngle(const base::math::CVector3D& v);
    inline void SetScale(const base::math::CVector3D& v);

    Transform() {}
    // Word by word, matrix included.
    Transform(const Transform& o) {
        base::math::CopyMatrix(reinterpret_cast<base::math::Matrix44*>(m), *reinterpret_cast<const base::math::Matrix44*>(o.m));
        angle = o.angle;
        scale = o.scale;
        flags = o.flags;
    }
    // From a matrix alone: angles and scale are derived on first use.
    Transform(const base::math::Matrix44& matrix) {
        *reinterpret_cast<base::math::Matrix44*>(m) = matrix;
        angle.x = 0.0f;
        angle.y = 0.0f;
        angle.z = 0.0f;
        scale.x = 0.0f;
        scale.y = 0.0f;
        scale.z = 0.0f;
        flags = 8;
    }
};
base::math::CVector3D fn_7100076cec(Transform* x);
base::math::CVector3D fn_7100079b18(Transform* x, f32 hint);
// The two angle triples of a transform's rotation (src/game/UnkXformAngles.cpp); `z` is the z
// angle used when the matrix is in gimbal lock.
void fn_7100077038(const Transform* x, base::math::CVector3D* a, base::math::CVector3D* b, f32 z);

// Out of line: fn_710002614c (base/math/Matrix44.h) takes the transform through its matrix.
const base::math::Matrix44& Transform::GetMatrix() {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(this));
}

base::math::CVector3D Transform::GetTranslation() const {
    return base::math::CVector3D(m[0][3], m[1][3], m[2][3]);
}

// The value is copied first: the original loads all three components before storing any.
void Transform::SetTranslation(const base::math::CVector3D& v) {
    base::math::CVector3D t = v;
    m[0][3] = t.x;
    m[1][3] = t.y;
    m[2][3] = t.z;
}

base::math::CVector3D Transform::GetAngle() {
    if (!(flags & 2)) {
        angle = fn_7100079b18(this, angle.z);
        flags |= 2;
    }
    return angle;
}

// Keeps the scale (derived from the matrix first if only the matrix is valid), stores the
// angles and invalidates the matrix.
void Transform::SetAngle(const base::math::CVector3D& v) {
    if ((flags & 0xc) == 8) {
        scale = fn_7100076cec(this);
        flags |= 4;
    }
    angle = v;
    flags = (flags & ~8u) | 2;
}

// Keeps the angles (derived from the matrix first if only the matrix is valid), stores the
// scale and invalidates the matrix.
void Transform::SetScale(const base::math::CVector3D& v) {
    if ((flags & 0xa) == 8) {
        angle = fn_7100079b18(this, angle.z);
        flags |= 2;
    }
    scale = v;
    flags = (flags & ~0xcu) | 4;
}

base::math::CVector3D Transform::GetScale() {
    if (!(flags & 4)) {
        scale = fn_7100076cec(this);
        flags |= 4;
    }
    return scale;
}

#define UNK_CHANGED(a, b) ((a) - 0.001f > (b) || (a) + 0.001f < (b))

// What a transform node drives (+0x108).
struct UnkXformTarget {
    u8 pad_0x0[0x78];
    void* field_0x78;
};

// Passes the node's changed transform on to its target, the skinned-model owner whose layout is
// in src/game_s1/fn_71001c1b70.cpp (where this is defined).
void fn_71001c2480(UnkXformTarget* target, Transform* xform);

struct UnkXformNode {
    u8 pad_0x0[0x18];
    u8 xform_0x18[0x40];
    base::math::CVector3D angle_0x58;
    base::math::CVector3D scale_0x64;
    u32 flags_0x70;
    u8 pad_0x74[0x81];
    bool field_0xf5;
    u8 pad_0xf6;
    u8 field_0xf7;
    u8 pad_0xf8;
    bool active_0xf9;
    u8 dirty_0xfa;
    u8 flag_0xfb;
    u8 pad_0xfc[0xc];
    UnkXformTarget* target_0x108;

    Transform* Xform() { return reinterpret_cast<Transform*>(xform_0x18); }

    base::math::CVector3D GetScale(Transform* xf) {
        if (!(flags_0x70 & 4)) {
            scale_0x64 = fn_7100076cec(xf);
            flags_0x70 |= 4;
        }
        return scale_0x64;
    }

    base::math::CVector3D GetAngle(Transform* xf) {
        if (!(flags_0x70 & 2)) {
            angle_0x58 = fn_7100079b18(xf, angle_0x58.z);
            flags_0x70 |= 2;
        }
        return angle_0x58;
    }

    base::math::CVector3D GetScale() {
        if (!(flags_0x70 & 4)) {
            scale_0x64 = fn_7100076cec((Transform*)xform_0x18);
            flags_0x70 |= 4;
        }
        return scale_0x64;
    }

    base::math::CVector3D GetAngle() {
        if (!(flags_0x70 & 2)) {
            angle_0x58 = fn_7100079b18((Transform*)xform_0x18, angle_0x58.z);
            flags_0x70 |= 2;
        }
        return angle_0x58;
    }
};
static_assert(sizeof(UnkXformNode) == 0x110, "UnkXformNode layout");

// The node's position: its target's while the target has both flags set, else the translation of
// its own matrix (src/game_s1/fn_7100206294.cpp).
base::math::CVector3D fn_7100206154(UnkXformNode* self);
