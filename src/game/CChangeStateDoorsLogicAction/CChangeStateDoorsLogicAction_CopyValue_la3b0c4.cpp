// CChangeStateDoorsLogicAction unit: copy-constructs the (index, element) value of an iterator over the
// callback set array.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCallbackSet_7101a33fa0.h"
#include "game/UnkCallbackValueCopy.h"

using UnkCopiedValue_la3b0c4 = base::UnkIterValue<UnkCallbackSetElem_7101a33fa0>;

void fn_7100a3b0c4(UnkCopiedValue_la3b0c4* self, const UnkCopiedValue_la3b0c4* other) {
    CopyConstructValue(self, other);
}
