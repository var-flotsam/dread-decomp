// CChangeStateDoorsLogicAction unit: moves the (index, entry) pair an iterator value holds or refers to into
// another, for an array of callback sets each with a word.
// Inferred names, layouts and comments are unchecked unless marked.
#include "game/UnkMovedCallbackEntry.h"

UnkMovedCallbackValue* fn_7100a3ade0(UnkMovedCallbackValue* self, UnkMovedCallbackValue* other) {
    return MoveCallbackValue(self, other);
}
