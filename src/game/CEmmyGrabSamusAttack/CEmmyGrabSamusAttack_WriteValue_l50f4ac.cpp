// CEmmyGrabSamusAttack's unit: writes a bool for a string id into a prop bag's record file, at the id's
// recorded position or at a new one, and remembers the id (game_s7/UnkPropBagWriterS7.h). Names and
// layouts are placeholders.
#include "types.h"

#include "../../game_s7/UnkPropBagWriterS7.h"

void unk_prop_bag::fn_710050f4ac(UnkPropBag* bag, const CStrId& key, bool value) {
    WriteValue(bag, key, value, 'b');
}
