// The property bag's destructor (game/PropertyBag.h): frees the ids written while the stream still holds
// its block, then the stream and the records (whose elements need no destruction).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/PropertyBag.h"
#include "types.h"

void fn_710050e8e4(PropertyBag* bag) {
    fn_710007c144(&bag->stream);
    bag->names.Free();
    fn_710007c0e4(&bag->stream);
    bag->records.Free();
}
