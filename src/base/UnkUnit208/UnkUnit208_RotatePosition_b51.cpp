// Unit 208: turns particle `index`'s position (or those of a list of indices) by a matrix's rotation (fn_7100077c04), storing
// the change in a second target's array (velocities, by the look of it) and the new position.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/math/Matrix44.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkVec3Target_710016c83c {
    u8 pad_0x0[0x20];
    base::math::Vector3* values;
};

struct UnkRotator_710016c83c {
    u64 field_0x0;
    UnkVec3Target_710016c83c* positions;
    base::math::Matrix44 rotation;
    UnkVec3Target_710016c83c* deltas;
};

static inline void Rotate(UnkRotator_710016c83c* self, u32 index) {
    const base::math::Vector3& old = self->positions->values[index];
    base::math::Vector3 p =TransformDirectionByMatrix3x3(self->rotation, old);
    self->deltas->values[index] = p - old;
    self->positions->values[index] = p;
}

void fn_710016c83c(UnkRotator_710016c83c* self, u32 index) {
    Rotate(self, index);
}

void fn_710016c8e0(UnkRotator_710016c83c* self, const u32* indices, u32 count) {
    if (!count)
        return;
    do {
        Rotate(self, *indices++);
    } while (--count);
}
