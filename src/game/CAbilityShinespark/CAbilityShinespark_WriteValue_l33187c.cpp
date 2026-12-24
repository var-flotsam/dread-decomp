// Unit 433 (CAbilityShinespark's neighbourhood): writes a float for a string id into a record
// file, at the id's recorded position or at a new one, and remembers the id (game_s7/PropertyBagWriterS7.h).
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

#include "../../game_s7/PropertyBagWriterS7.h"

void fn_710033187c(PropertyBag* bag, const base::global::CStrId& key, f32 value) {
    WriteValue(bag, key, value, 'f');
}
