// CLogicDroppedItemManager::CTunableDroppableBillboard's unit (tools/tu_map.py): the copy constructor
// of a billboard description: three words and a block of plain values, then three entries of a name, a
// file path and a counted resource reference (taken from the other's when it has one).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/UnkElement_7100e2f4bc.h"

struct UnkBillboard_b43a3;

__attribute__((flatten)) void fn_7100e2f4bc(UnkBillboard_b43a3* self, const UnkBillboard_b43a3* other) {
    new (self) UnkElement_7100e2f4bc(*reinterpret_cast<const UnkElement_7100e2f4bc*>(other));
}
