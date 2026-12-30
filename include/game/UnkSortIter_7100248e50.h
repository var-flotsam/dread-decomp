#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <iterator>

#include "base/UnkCollectionIter.h"
#include "base/UnkDestructors.h"
#include "types.h"

struct UnkSortedObj_7100248e50;

// The value an iterator refers to (state 2), or a moved-out key and value (state 1).
using UnkSortValue_7100248e50 = base::UnkIterValue<UnkSortedObj_7100248e50*, base::UnkStrIdMember>;

// The iterator std::sort is instantiated for in fn_7100248e50: a value that refers to the key and the value at its
// position. Copies refer to the same position; dereferencing gives the value itself.
struct UnkSortIter_7100248e50 {
    typedef std::random_access_iterator_tag iterator_category;
    typedef UnkSortValue_7100248e50 value_type;
    typedef s64 difference_type;
    typedef UnkSortValue_7100248e50* pointer;
    typedef UnkSortValue_7100248e50& reference;

    UnkSortValue_7100248e50 current;

    UnkSortIter_7100248e50(const base::UnkStrIdMember* index, UnkSortedObj_7100248e50** element) {
        current.SetRef(index, element);
    }
    UnkSortIter_7100248e50(const UnkSortIter_7100248e50& other) {
        current.SetRef(other.current.ref.index, other.current.ref.element);
    }
    UnkSortIter_7100248e50& operator=(const UnkSortIter_7100248e50& other) {
        if (this != &other)
            current.SetRef(other.current.ref.index, other.current.ref.element);
        return *this;
    }

    reference operator*() { return current; }
    UnkSortIter_7100248e50& operator++() {
        ++current.ref.index;
        ++current.ref.element;
        return *this;
    }
    UnkSortIter_7100248e50& operator--() {
        --current.ref.index;
        --current.ref.element;
        return *this;
    }
    UnkSortIter_7100248e50& operator+=(s64 n) {
        current.ref.index += n;
        current.ref.element += n;
        return *this;
    }
    // A new iterator at the position, not a copy that is moved.
    UnkSortIter_7100248e50 operator+(s64 n) const {
        return UnkSortIter_7100248e50(current.ref.index + n, current.ref.element + n);
    }
    s64 operator-(const UnkSortIter_7100248e50& o) const { return current.ref.index - o.current.ref.index; }
    bool operator==(const UnkSortIter_7100248e50& o) const { return current.ref.index == o.current.ref.index; }
    bool operator!=(const UnkSortIter_7100248e50& o) const { return current.ref.index != o.current.ref.index; }
    bool operator<(const UnkSortIter_7100248e50& o) const { return current.ref.index < o.current.ref.index; }
    bool operator>(const UnkSortIter_7100248e50& o) const { return current.ref.index > o.current.ref.index; }
    bool operator>=(const UnkSortIter_7100248e50& o) const { return current.ref.index >= o.current.ref.index; }
};
