// Empties the six id lists of a set (two string-id lists and four file-path-id lists).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkIdLists_7100ef2390.h"

struct UnkIdSet;

void fn_7100ee7134(UnkIdSet* set) {
    auto* self = reinterpret_cast<UnkIdLists_7100ef2390*>(set);
    self->field_0x28.Clear();
    self->field_0x0.Clear();
    self->field_0x50.Clear();
    self->field_0x78.Clear();
    self->field_0xc8.Clear();
    self->field_0xa0.Clear();
}
