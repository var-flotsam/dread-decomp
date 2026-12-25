// Getters returning a copy of a constant three-word vector (unit 132 of tools/tu_map.py): two
// return the zero vector g_unk_710164779c, one the vector after it. The result
// is a class with a user-written copy constructor (returned through x8, copied word by word).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkOneVector3.h"
#include "base/math/UnkZeroVector3.h"
#include "types.h"

struct UnkVector3Words_b42a1 {
    u32 x, y, z;

    UnkVector3Words_b42a1(const UnkVector3Words_b42a1& other) : x(other.x), y(other.y), z(other.z) {}
};

static inline const UnkVector3Words_b42a1& Words(const base::math::CVector3D& v) {
    return reinterpret_cast<const UnkVector3Words_b42a1&>(v);
}

UnkVector3Words_b42a1 fn_7100145864() { return Words(g_unk_710164779c); }
UnkVector3Words_b42a1 fn_7100145880() { return Words(g_unk_710164779c); }
UnkVector3Words_b42a1 fn_710014589c() { return Words(g_vector3d_one); }
