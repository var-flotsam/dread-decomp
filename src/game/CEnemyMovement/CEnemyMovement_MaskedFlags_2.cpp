// Copy of fn_71010cc9a4 (CEnemyMovement_MaskedFlags.cpp) reached through the secondary base at +0x6e8:
// the this-adjusting entry with the body repeated.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkEnemyMovementOther.h"
#include "game/UnkEnemyMovement_71010cc9a4.h"
#include "types.h"
struct UnkEnemyMovementOther2;
u32 fn_71010cc9fc(char* base, UnkEnemyMovementOther2* other, u32 kind) {
    UnkEnemyMovement_71010cc9a4* self = reinterpret_cast<UnkEnemyMovement_71010cc9a4*>(base - 0x6e8);
    asm("" : "+r"(self), "+r"(kind));
    if (kind == 2) {
        u32 flags;
        if (self->field_0x3d0 & (flags = reinterpret_cast<UnkEnemyMovementOther*>(other)->vf_0x58()))
            return flags;
    }
    return self->vf_0x3a8();
}
