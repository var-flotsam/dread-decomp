// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

// The last step of base::global::CRntVector's GrowAt as a function of its own, for the copies of GrowAt that
// are written out in their units.

#include <new>

#include "base/global/CRntVector.h"
#include "types.h"

// Appends default elements until the array holds `n`; the capacity is there already.
template <class T>
static inline void FillTo(base::global::CRntVector<T>* self, u32 n) {
    for (u32 i = self->count; i < n; ++i)
        new (&self->data[i]) T;
    self->count = n;
}
