#pragma once

// The insert of a copied element before the end, shared by the arrays of callback sets
// (UnkCallbackSetVector_7101a33fa0 in game/UnkCallbackSet_7101a33fa0.h, UnkCallbackSetVector in
// game/UnkCallbackSetVector.h): fn_710090d45c, fn_7100a3bd30, fn_7100a95b08 and fn_7101114828. Their
// inserts of a moved element are the arrays' own Insert.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include <new>

#include "types.h"

// Puts a copy of `value` in at `index`, below the count, after moving the elements from there on up one
// place. Reserve is the array type's out-of-line copy of its Reserve.
template <auto Reserve, class Vector, class Element>
static inline void InsertCopyBeforeEnd(Vector* v, const Element& value, u32 index) {
    Reserve(v, v->GrownCapacity());
    // From the last element down to the index (the index runs through -1 when it is 0).
    for (u32 i = v->count - 1; i >= index; --i) {
        Element* e = &v->data[i];
        new (&e[1]) Element(static_cast<Element&&>(*e));
        v->data[i].~Element();
        if (i == 0)
            break;
    }
    new (&v->data[index]) Element(value);
    // Emits nothing, but the place it takes makes the array pointer's live range long enough that the
    // compiler spills it in the loop above, and keeps the element size in a register, as the original does.
    asm("");
    ++v->count;
}
