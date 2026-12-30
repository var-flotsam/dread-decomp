// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CEnemyMovement.h"
#include "game/UnkEmmyAI_b0193.h"
#include "game/UnkEmmyOwner_b0193.h"
#include "game/UnkTU811.h"
#include "types.h"

// CLEANUP(steering): barrier: keeps the false result a block of its own, one for all three tests
u32 fn_7100550e18(UnkEmmyAI_b0193* self) {
    if (self->field_0x2a258) {
        if (self->field_0x30->field_0x218 && fn_71010cc3a4(self->field_0x30->field_0x218) == 1) {
            const bool on = fn_710054ead0(self);
            self->field_0x2a258 = !on;
            return on;
        }
    }
    // Keeps the false result a block of its own.
    asm volatile("" ::: "memory");
    return false;
}
