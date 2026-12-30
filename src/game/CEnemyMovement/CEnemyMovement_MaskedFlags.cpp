// CEnemyMovement unit: for kind 2, the other object's flags (vtable slot 0x58) when they share a bit
// with the movement's mask at +0x3d0; otherwise the movement's own answer (vtable slot 0x3a8).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkEnemyMovementOther.h"
#include "game/UnkEnemyMovement_71010cc9a4.h"
#include "types.h"
struct UnkEnemyMovement;
u32 fn_71010cc9a4(UnkEnemyMovement* self_, UnkEnemyMovementOther* other, u32 kind) {
    auto* self = reinterpret_cast<UnkEnemyMovement_71010cc9a4*>(self_);
    if (kind == 2) {
        u32 flags;
        if (self->field_0x3d0 & (flags = other->vf_0x58()))
            return flags;
    }
    return self->vf_0x3a8();
}
