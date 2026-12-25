// UnkTU2702 (tools/tu_map.py unit 2702): copy-constructs the (index, element) value of an iterator over the
// callback set array.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCallbackSetVector.h"
#include "game/UnkCallbackValueCopy.h"

using UnkCopiedValue_l113b40 = base::UnkIterValue<UnkCallbackSetElem>;

void fn_7101113b40(UnkCopiedValue_l113b40* self, const UnkCopiedValue_l113b40* other) {
    CopyConstructValue(self, other);
}
