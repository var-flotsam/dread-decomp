#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

// Whether the string id at the start of an element has the same key as `id`.
struct UnkStrIdKeyEqual {
    const base::global::CStrId* id;

    template <class Element>
    bool operator()(const Element& element) const {
        u64 key = id->data->Key();
        return element.field_0x0.data->Key() == key;
    }
};
