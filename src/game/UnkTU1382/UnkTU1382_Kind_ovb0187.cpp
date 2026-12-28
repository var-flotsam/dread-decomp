// Unit 1382: a vector picked by kind.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkZeroVector3.h"
#include "game/UnkXformNode.h"
#include "types.h"

base::math::Vector3 fn_71008e6254(const base::math::Vector3* v, s32 kind) {
    if (u32(kind - 3) >= 2) {
        if (kind == 5 || kind == 2)
            return *reinterpret_cast<const base::math::Vector3*>(&g_unk_710164779c);
        return *v;
    }
    return base::math::Vector3(v->x, v->y, 0.0f);
}
