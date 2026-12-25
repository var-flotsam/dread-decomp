// CChangeStateDoorsLogicAction unit: moves the (index, entry) pair an iterator value holds or refers to into
// another, for an array of callback sets each with a word.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkMovedCallbackEntry.h"

UnkMovedCallbackValue* fn_7100a3ade0(UnkMovedCallbackValue* self, UnkMovedCallbackValue* other) {
    return MoveCallbackValue(self, other);
}
