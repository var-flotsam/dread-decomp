// A second copy of fn_7100e2f4bc (CTunableDroppableBillboard_Copy_b43.cpp) in CLogicDroppedItemManager::CTunableDroppableBillboard's unit:
// the copy constructor of another billboard description of the same layout.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/UnkElement_7100e2f4bc.h"

struct UnkBillboard_b44a3;

__attribute__((flatten)) void fn_7100e2fba4(UnkBillboard_b44a3* self, const UnkBillboard_b44a3* other) {
    new (self) UnkElement_7100e2f4bc(*reinterpret_cast<const UnkElement_7100e2f4bc*>(other));
}
