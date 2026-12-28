#pragma once

// base::math::Vector3: three f32 (x, y, z) with a user-provided copy constructor and assignment that copy
// word by word, which makes by-value returns go through x8.
//
// It is the type reflection calls base::math::CVector3D (refl_GetType fn_71000246e4): that type's own copy
// (0x7100024cc0) and assignment (0x7100024cfc) copy word by word, so do the compiler's copies of structures
// with a field reflected as one (0x7100bd5ba0, 0x71007c8028), and a getter reflected as returning one by
// value returns it through x8 (0x7100d6e0d4). The tree has that name on the plain struct of
// base/math/CVector.h instead, which is wrong: the names are still to be put right.
//
// The plain struct is still needed where the original keeps three floats in s0-s2 or moves them as one block
// (src/game/UnkCollisionContacts.cpp uses only the plain one). Which original type that code uses is not
// known.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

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
