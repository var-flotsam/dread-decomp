// Unit 433 (CAbilityShinespark's neighbourhood): writes a float for a string id into a record
// file, at the id's recorded position or at a new one, and remembers the id (game_s7/PropertyBagWriterS7.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

#include "../../game_s7/PropertyBagWriterS7.h"

void fn_710033187c(PropertyBag* bag, const base::global::CStrId& key, f32 value) {
    WriteValue(bag, key, value, 'f');
}
