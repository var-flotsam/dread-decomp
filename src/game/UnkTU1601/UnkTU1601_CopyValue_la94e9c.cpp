// UnkTU1601 (tools/tu_map.py unit 1601): copy-constructs the (index, element) value of an iterator over the
// callback set array.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCallbackSet_7101a33fa0.h"
#include "game/UnkCallbackValueCopy.h"

using UnkCopiedValue_la94e9c = base::UnkIterValue<UnkCallbackSetElem_7101a33fa0>;

void fn_7100a94e9c(UnkCopiedValue_la94e9c* self, const UnkCopiedValue_la94e9c* other) {
    CopyConstructValue(self, other);
}
