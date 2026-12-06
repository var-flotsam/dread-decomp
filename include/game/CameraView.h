#pragma once

// CameraView (inferred name; no reflection type, RTTI or string names it): the 0x30-byte view a camera
// controller holds twice, the view it shows (CCameraCtrl's `view`) and the one it moves towards
// (`dest_view`). CCameraCtrl_ReadWritePosDirProperty reads and writes the two vectors of each under the
// names "Pos" and "Dir", "DestPos" and "DestDir". The constructor (fn_71010ed044) sets both to zero vectors,
// an up vector of (0, 1, 0) and a field of view of 45; possessing a scene camera (fn_71010ed98c) copies the
// camera's position, its direction, up vector, field of view and the two scalars at its parameters' +0x90
// and +0x74 into `view`, and back out of it; fn_71010ee0f8 snaps `view` to `dest_view`.
#include "base/math/CVector.h"
#include "types.h"

struct CameraView {
    base::math::CVector3D position;   // 0x0: "Pos" / "DestPos"
    base::math::CVector3D direction;  // 0xc: "Dir" / "DestDir"
    base::math::CVector3D up;         // 0x18: (0, 1, 0) by default (the name is inferred)
    // 0x24: the field of view (the name is inferred): 45 by default; fn_71010ed98c gives it to the scene
    // camera through fn_71001b7d80, and fn_71010ed7e8 takes dest_view's from the followed actor's +0x3c.
    f32 fov;
    f32 field_0x28;  // from the scene camera's parameters at +0x90; fn_71010ed5d4's second scalar
    f32 field_0x2c;  // from the scene camera's parameters at +0x74; fn_71010ed5d4's third scalar
};
static_assert(sizeof(CameraView) == 0x30, "CameraView layout");
