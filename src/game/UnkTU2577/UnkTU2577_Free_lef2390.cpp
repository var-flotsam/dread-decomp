// Unit 2577 (CSubAreaManager::CTunableSubAreaManager): frees the six id lists of a set (two string-id lists and
// four file-path-id lists), last to first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkIdLists_7100ef2390.h"

struct UnkIdSet_lef2390;

void fn_7100ef2390(UnkIdSet_lef2390* set) {
    auto* self = reinterpret_cast<UnkIdLists_7100ef2390*>(set);
    self->field_0xc8.Free();
    self->field_0xa0.Free();
    self->field_0x78.Free();
    self->field_0x50.Free();
    self->field_0x28.Free();
    self->field_0x0.Free();
}
