// UnkTU341 (tools/tu_map.py unit 341, CActor's): when asked, sorts the actor's keyed array of parts
// at +0xa0 (values, their string-id keys, a count) with std::sort (fn_7100248e50, src/game/CActor.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <iterator>

#include "base/UnkCollectionIter.h"
#include "base/UnkDestructors.h"
#include "types.h"

struct UnkSortedObj_7100248e50;

using UnkSortValue_7100248e50 = base::UnkIterValue<UnkSortedObj_7100248e50*, base::UnkStrIdMember>;

// As src/game/CActor.cpp defines it.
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

extern "C" void fn_7100248e50(UnkSortIter_7100248e50 first, UnkSortIter_7100248e50 last);

// The actor's keyed array of parts.
struct UnkSortedParts_l2323e0 {
    u8 pad_0x0[0xa0];
    UnkSortedObj_7100248e50** values;  // 0xa0
    base::UnkStrIdMember* keys;        // 0xa8
    u32 count;                         // 0xb0
};

struct UnkActor_710023259c;

static inline void SortParts(UnkSortedParts_l2323e0* parts) {
    UnkSortIter_7100248e50 first(parts->keys, parts->values);
    UnkSortIter_7100248e50 last(parts->keys + parts->count, parts->values + parts->count);
    fn_7100248e50(first, last);
}

// Signature as src/game/CEntity_2.cpp declares it.
void fn_71002323e0(UnkActor_710023259c* self, bool sort) {
    if (sort)
        SortParts(reinterpret_cast<UnkSortedParts_l2323e0*>(self));
}
