// CCharClassWaterPoolComponent unit: copy-constructs the (index, element) value of an iterator over the
// callback set array.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCallbackSet_7101a33fa0.h"
#include "game/UnkCallbackValueCopy.h"

using UnkCopiedValue_l90c7dc = base::UnkIterValue<UnkCallbackSetElem_7101a33fa0>;

void fn_710090c7dc(UnkCopiedValue_l90c7dc* self, const UnkCopiedValue_l90c7dc* other) {
    CopyConstructValue(self, other);
}
