// A function in the CProjectileMovement unit: fn_7100ac437c turns the direction at +0x4b8 (x, y; z 0,
// x nudged to 1e-5 when zero) into rotation angles (fn_710007a7f0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkProjectileMovement_ac437c {
    u8 pad_0x0[0x4b8];
    u32 dir_0x4b8[2];
};

void fn_7100ac437c(UnkProjectileMovement_ac437c* self, base::math::Vector3* out) {
    base::math::Vector3 dir;
    struct Words { u32 x, y, z; };
    Words w = {self->dir_0x4b8[0], self->dir_0x4b8[1], 0};
    __builtin_memcpy(&dir, &w, sizeof(w));
    if (dir.x == 0.0f)
        dir.x = 1e-5f;
    *out = ((base::math::Vector3(*)(const base::math::Vector3&))fn_710007a7f0)(dir);
}
