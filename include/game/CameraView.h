#pragma once

// CameraView (inferred name; no reflection type, RTTI or string names it): the 0x30-byte view a camera
// controller holds twice, the view it shows (CCameraCtrl's `view`) and the one it moves towards
// (`dest_view`). CCameraCtrl_ReadWritePosDirProperty reads and writes the first two vectors of each under the
// names "Pos" and "Dir", "DestPos" and "DestDir". The constructor (fn_71010ed044) zeroes both vectors, sets
// the third to (0, 1, 0) and the field of view to 45. Possessing (fn_71010ed98c) fills `view` from the object
// it is given (the position through fn_7100206154; the rest from the parameters at its +0x130: +0xb4 to
// +0xbc, +0x11c to +0x124, +0x80, +0x90 and +0x74, in member order) and writes it back the same way;
// fn_71010ee0f8 copies `dest_view` into `view`; fn_71010ed5d4 sets the position, direction, field of view
// and both scalars of the two.
#include "base/math/CVector.h"
#include "types.h"

struct CameraView {
    base::math::CVector3D position;    // 0x0: "Pos" / "DestPos"
    base::math::CVector3D direction;   // 0xc: "Dir" / "DestDir"
    base::math::CVector3D field_0x18;  // (0, 1, 0) by default; from the parameters' +0x11c to +0x124
    // 0x24: the field of view, in degrees (the name is inferred): 45 by default; possessing hands it to
    // fn_71001b7d80, which stores it at the parameters' +0x80 and takes the tangent of half of it in radians.
    f32 fov;
    f32 field_0x28;  // from the parameters' +0x90; fn_71010ed5d4's second scalar
    f32 field_0x2c;  // from the parameters' +0x74 (written back through fn_71001bab1c); fn_71010ed5d4's third scalar
};
static_assert(sizeof(CameraView) == 0x30, "CameraView layout");
