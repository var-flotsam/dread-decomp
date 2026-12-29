// CShotManager::CTunableShotManager unit: clears the reset flag, marks every shot dead, zeroes the
// per-frame draw counts and runs the update with no time.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CShotManager/UnkShotManager.h"
#include "types.h"

// As src/game/CShotManager.cpp defines it.
void fn_7100ed6c08(UnkShotManager* self, f32 dt);

// Declared untyped by its caller (src/game/UnkTU2553/UnkTU2553_Exit_ldef930.cpp).
// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100ed6bc4(void* manager) {
    auto* self = static_cast<UnkShotManager*>(manager);
    self->field_0x1270 = false;
    for (UnkShot *it = self->field_0x8.data, *end = self->field_0x8.data + self->field_0x8.count; it != end; ++it)
        it->field_0x14a = false;
    for (u32 i = 0; i < 5; ++i) {
        self->field_0xd8[i][0] = 0;
        self->field_0xd8[i][1] = 0;
    }
    fn_7100ed6c08(self, 0.0f);
}
