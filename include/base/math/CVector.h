#pragma once

// base::math vector types. The names come from reflection (refl_GetType<base::math::CVector2D>
// fn_7100024504, refl_GetType<base::math::CVector3D> fn_71000246e4). The layouts are inferred
// from reflected default values, which store the components as consecutive floats.

#include "types.h"

namespace base::math {

struct CVector2D {
    f32 x;
    f32 y;
};
static_assert(sizeof(CVector2D) == 0x8, "CVector2D layout");

// Copied word by word: the user-provided copy constructor makes a CVector3D returned by value go
// through x8, as every out-of-line function returning one does in the original. The default
// constructor is defaulted so that value-initialisation (`CVector3D()`, `= {}`) still zero-fills.
struct CVector3D {
    typedef u32 __attribute__((may_alias)) Word;

    f32 x;
    f32 y;
    f32 z;

    CVector3D() = default;
    constexpr CVector3D(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    CVector3D(const CVector3D& o) {
        ((Word*)this)[0] = ((const Word*)&o)[0];
        ((Word*)this)[1] = ((const Word*)&o)[1];
        ((Word*)this)[2] = ((const Word*)&o)[2];
    }
    CVector3D& operator=(const CVector3D& o) {
        ((Word*)this)[0] = ((const Word*)&o)[0];
        ((Word*)this)[1] = ((const Word*)&o)[1];
        ((Word*)this)[2] = ((const Word*)&o)[2];
        return *this;
    }
};
static_assert(sizeof(CVector3D) == 0xc, "CVector3D layout");

}  // namespace base::math

// Copies the x and y of a 3D vector into a 2D one (the projection).
void fn_710007b430(base::math::CVector2D* out, const base::math::CVector3D* v);
