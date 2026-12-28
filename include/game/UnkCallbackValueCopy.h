#pragma once

// Copy-constructs the (index, element) value of an iterator over an array of callback sets
// (fn_710090c7dc, fn_7100a3b0c4, fn_7100a94e9c and fn_7101113b40, one per array type). The copy owns
// its pair whether the other value owns one or refers to the array's.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include <new>

#include "base/UnkCollectionIter.h"
#include "types.h"

// Constructs an owned pair from copies of an index and an element.
template <class Value, class Element>
static inline void ConstructPair(Value* pair, const u32& index, const Element& element) {
    new (pair) Value{index, element};
}

template <class Element>
static inline void CopyConstructValue(base::UnkIterValue<Element>* self, const base::UnkIterValue<Element>* other) {
    using Value = typename base::UnkIterValue<Element>::Value;
    using Ref = typename base::UnkIterValue<Element>::Ref;
    self->state = 0;
    if (other->state == 1) {
        self->state = 1;
        new (&self->value) Value(other->value);
    } else if (other->state == 2) {
        self->state = 1;
        Ref from = other->ref;
        ConstructPair<Value, Element>(&self->value, *from.index, *from.element);
    }
}
