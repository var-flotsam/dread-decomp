// CUsableComponent's unit: writes an integer for a string id into a prop bag's record file, at the id's
// recorded position or at a new one, and remembers the id (game_s7/UnkPropBagWriterS7.h). Names and
// layouts are placeholders.
#include "types.h"

#include "../../game_s7/UnkPropBagWriterS7.h"

void unk_prop_bag::fn_7100aa3b9c(UnkPropBag* bag, const CStrId& key, u32 value) {
    WriteValue(bag, key, value, 'i');
}
