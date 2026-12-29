// CChozoCommanderKiStrikeAttack unit: copy assignment of a record of plain fields (an assignment
// to itself changes nothing).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRecord_437038.h"
#include "types.h"

struct UnkRecord_4370bc;

void fn_71004370bc(UnkRecord_4370bc* self, const UnkRecord_4370bc* other) {
    *reinterpret_cast<UnkRecord_437038*>(self) = *reinterpret_cast<const UnkRecord_437038*>(other);
}
