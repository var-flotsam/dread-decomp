// Unit 54: stores `v` turned by three angles (base/math/RotateByAngles.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/RotateByAngles.h"

using base::math::CVector3D;

void fn_710007a620(const CVector3D* v, const CVector3D* angles, CVector3D* out) {
    base::math::RotateByAngles<CVector3D>(*v, *angles, out);
}
