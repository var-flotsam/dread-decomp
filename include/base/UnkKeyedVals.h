#pragma once

// A keyed array as the reflected collection slots see it: values at +0, u64 keys at +8, the count at
// +0x10. Its equality is compiled into several units (base::reflection's unit 83, CPlaythrough's,
// CBlackboard's), each with its own copy.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

template <class V>
struct UnkKeyedVals {
    V* values;
    u64* keys;
    u32 count;

    V* Find(const u64& key) const {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return values + count;
    }
};

// Equal when the counts match and every key of the first is in the second with an equal value (the
// second is read through a copy: the original loads its fields before the first's keys).
template <class V>
static inline bool KeyedValsEqual(const UnkKeyedVals<V>* a, const UnkKeyedVals<V>* b) {
    if (a->count != b->count)
        return false;
    UnkKeyedVals<V> bb = *b;
    for (u32 i = 0; i < a->count; ++i) {
        V* v = bb.Find(a->keys[i]);
        if (v == bb.values + bb.count)
            return false;
        if (*v != a->values[i])
            return false;
    }
    return true;
}
