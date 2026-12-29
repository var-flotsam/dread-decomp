// CChozoCommanderKiStrikeAttack unit: copy assignment of a record of plain fields (an assignment
// to itself changes nothing).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRecord_437038.h"

void fn_7100437038(UnkRecord_437038* self, const UnkRecord_437038* other) {
    *self = *other;
}
