// Unit 54: `v` turned by three angles (base/math/RotateByAngles.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/RotateByAngles.h"
#include "base/math/Vector3.h"
#include "game/UnkTU54.h"

using base::math::Vector3;

Vector3 fn_710007a450(void* v, const Vector3* angles) {
    Vector3 r;
    base::math::RotateByAngles<Vector3>(*static_cast<const Vector3*>(v), *angles, &r);
    return r;
}
