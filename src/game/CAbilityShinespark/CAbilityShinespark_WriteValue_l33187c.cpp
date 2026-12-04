// Unit 433 (CAbilityShinespark's neighbourhood): writes a float for a string id into a record
// file, at the id's recorded position or at a new one, and remembers the id (game_s7/UnkPropBagWriterS7.h).
// Names and layouts are placeholders.
#include "types.h"

#include "../../game_s7/UnkPropBagWriterS7.h"

void unk_prop_bag::fn_710033187c(UnkPropBag* bag, const CStrId& key, f32 value) {
    WriteValue(bag, key, value, 'f');
}
