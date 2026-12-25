// From unit 54 of tools/tu_map.py (the transform math of src/game/UnkXformAngles.cpp): the rotation
// angles of the matrix fn_71000769f0 builds from three vectors and the constant g_unk_7101647790,
// through fn_7100076acc, which reads only the matrix part of a transform. Names and parameter roles are placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkZeroVector3.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"

base::math::Vector3 fn_710007a8d0(const void* a, const void* b, const void* c) {
    base::math::Matrix44 m;
    fn_71000769f0(&m, a, b, c, &g_unk_7101647790);
    return fn_7100076acc(reinterpret_cast<const Transform*>(&m));
}
