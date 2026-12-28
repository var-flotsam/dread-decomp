// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CEnemyMovement.h"
#include "game/UnkEmmyAI_b0193.h"
#include "game/UnkEmmyOwner_b0193.h"
#include "game/UnkTU811.h"
#include "types.h"

// NON_MATCHING(functional): Control flow differs from the original (a branch to another place); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
u32 fn_7100550e18(UnkEmmyAI_b0193* self) {
    u32 result = 0;
    if (self->field_0x2a258) {
        u8* ai = (u8*)self->field_0x30->field_0x218;
        if (ai != nullptr && fn_71010cc3a4(ai) == 1) {
            bool r = fn_710054ead0(self);
            self->field_0x2a258 = !r;
            result = r;
        }
    }
    return result;
}
