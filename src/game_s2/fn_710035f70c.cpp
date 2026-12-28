// Appends an element to a growable array whose elements have an out-of-line destructor
// (fn_71002874dc): the array grows to the next multiple of its step first, moving the elements over one
// by one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkEmptyDtorElem.h"
#include "base/global/CRntVector.h"
#include "game/UnkElem.h"
#include "types.h"

struct UnkElem;

void fn_710035f70c(base::global::CRntVector<UnkElem>* self, UnkElem* value) {
    self->EmplaceBack(static_cast<UnkElem&&>(*value));
}
