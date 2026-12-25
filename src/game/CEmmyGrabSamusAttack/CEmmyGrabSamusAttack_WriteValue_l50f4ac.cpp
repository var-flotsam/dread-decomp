// CEmmyGrabSamusAttack's unit: writes a bool for a string id into a prop bag's record file, at the id's
// recorded position or at a new one, and remembers the id (game_s7/PropertyBagWriterS7.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

#include "../../game_s7/PropertyBagWriterS7.h"

void fn_710050f4ac(PropertyBag* bag, const base::global::CStrId& key, bool value) {
    WriteValue(bag, key, value, 'b');
}
