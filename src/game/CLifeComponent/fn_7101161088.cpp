// In CLifeComponent's unit (unit 2715 of tools/tu_map.py, the name from reflection): whether the
// component is alive, that is, it is flagged so (+0x64) or its life (+0x68) is above zero.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkLifeComponent {
    u8 pad_0x0[0x64];
    bool field_0x64;
    u8 pad_0x65[0x3];
    f32 life;  // 0x68
};

// NON_MATCHING(functional): Control flow differ from the original (the original branches to two returns where Clang selects, cset); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
bool fn_7101161088(void* component) {
    UnkLifeComponent* self = static_cast<UnkLifeComponent*>(component);
    if (self->field_0x64)
        return true;
    if (self->life > 0.0f)
        return true;
    return false;
}
