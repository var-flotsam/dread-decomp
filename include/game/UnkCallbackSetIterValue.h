#pragma once

// The cached (index, callback set) value of an iterator over an array of callback sets (the UnkCallbackSet_*
// classes on game/UnkCallbackBase.h): it owns the pair, or refers to an index and a set kept elsewhere, as
// base/UnkCollectionIter.h's UnkIterValue does.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "types.h"

template <class Set>
struct UnkCallbackSetIterValue {
    struct Value {
        u32 index;
        Set set;

        Value(u32 index, const Set& set) : index(index), set(set) {}
    };
    struct Ref {
        const u32* index;
        const Set* set;
    };
    union {
        Value value;
        Ref ref;
    };
    s32 state;  // 0 empty, 1 owns `value`, 2 refers through `ref`

    // An owned copy of the pair the other one owns or refers to.
    UnkCallbackSetIterValue(const UnkCallbackSetIterValue& other) : state(0) {
        if (other.state == 1) {
            state = 1;
            new (&value) Value(other.value.index, other.value.set);
        } else if (other.state == 2) {
            state = 1;
            Ref from = other.ref;
            new (&value) Value(*from.index, *from.set);
        }
    }
};
