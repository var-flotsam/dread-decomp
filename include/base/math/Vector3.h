// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

// base::math::Vector3: three f32 (x, y, z) with a user-provided copy constructor and assignment that
// copy word by word, which makes by-value returns go through x8. The name is inferred: no reflection
// type, RTTI name or string names it (so it has no C prefix, unlike the reflected
// base::math::CVector3D of base/math/CVector.h), and it is replaced when a source turns up.
//
// It is not base::math::CVector3D, which is the same three floats but trivially copied. Three
// findings keep the two apart:
//  - The compiler-generated copy, move and assignment operators of reflected structures whose fields
//    reflection types as base::math::CVector3D copy that member as one block: eight such functions
//    (in CCooldownXBossLavaDropsMovementDef, KeyElementValue<TBigkranXSpitLaunchPattern>,
//    CSamusMagnetGloveMovementState::CParams and minimap::CAnimatedValue::SAnimConfig) match with a
//    trivially copied member and fail with a user-provided word-by-word copy. Those operators are the
//    compiler's, so no rewrite of the source can change them.
//  - This type needs its word-by-word copy: giving CVector3D a trivial copy instead (with an empty
//    destructor, so returns still go through x8) breaks the functions written against this type
//    (two of the three in src/game/UnkXformAngles.cpp) and changes the result of 273 files.
//  - src/game/UnkCollisionContacts.cpp (six functions) fits neither single definition; only the two
//    types side by side reproduce it.

#include "types.h"

typedef u32 __attribute__((may_alias)) a_u32;

namespace base::math {

struct Vector3 {
    f32 x, y, z;
    Vector3() {}
    Vector3(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    Vector3(const Vector3& o) {
        ((a_u32*)this)[0] = ((const a_u32*)&o)[0];
        ((a_u32*)this)[1] = ((const a_u32*)&o)[1];
        ((a_u32*)this)[2] = ((const a_u32*)&o)[2];
    }
    Vector3& operator=(const Vector3& o) {
        ((a_u32*)this)[0] = ((const a_u32*)&o)[0];
        ((a_u32*)this)[1] = ((const a_u32*)&o)[1];
        ((a_u32*)this)[2] = ((const a_u32*)&o)[2];
        return *this;
    }
};

}  // namespace base::math
