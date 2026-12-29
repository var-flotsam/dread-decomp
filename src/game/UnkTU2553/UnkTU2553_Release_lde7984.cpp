// Unit 2553 (CGameManager::CTunableGameManager): releases three sets of lists, last first; each set clears
// the slots its first list points at, empties its lists and frees their arrays.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkListSet.h"
#include "types.h"

struct UnkListSets_lde7984 {
    UnkListSet field_0x0;
    UnkListSet field_0x80;
    UnkListSet field_0x100;
};

void fn_7100de7984(UnkListSets_lde7984* self) {
    self->field_0x100.Release();
    self->field_0x80.Release();
    self->field_0x0.Release();
}
