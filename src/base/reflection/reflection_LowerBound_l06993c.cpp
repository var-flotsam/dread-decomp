// Unit 42: returns the slot of the first object whose key is not below a value, using the list's sorted
// key table. Names and layouts are placeholders.
// Untested last edit: the index is worked out in a local before list->data is read (the graded version read
// list->data first, and its load was hoisted above the empty test). See fn_71000699a0 for the graded form.
#include "types.h"
#include <algorithm>
#include <iterator>

struct UnkWalkObject_ovb0274;

struct UnkWalkKeyIter {
    using iterator_category = std::random_access_iterator_tag;
    using value_type = f32;
    using difference_type = s64;
    using pointer = const f32*;
    using reference = const f32&;

    const f32* ptr;

    reference operator*() const { return *ptr; }
    UnkWalkKeyIter& operator++() {
        ++ptr;
        return *this;
    }
    UnkWalkKeyIter& operator+=(difference_type n) {
        ptr += n;
        return *this;
    }
    difference_type operator-(const UnkWalkKeyIter& other) const { return ptr - other.ptr; }
};

struct UnkWalkKeys {
    const f32* data;  // 0x0
    u32 count;        // 0x8

    UnkWalkKeyIter begin() const { return UnkWalkKeyIter{data}; }
    UnkWalkKeyIter end() const { return UnkWalkKeyIter{data + count}; }
};

struct UnkWalkList_ovb0274 {
    UnkWalkObject_ovb0274** data;  // 0x0
    UnkWalkKeys keys;              // 0x8
};

inline u32 LowerKeyIndex(const UnkWalkKeys& keys, const f32& key) {
    return std::lower_bound(keys.begin(), keys.end(), key) - keys.begin();
}

UnkWalkObject_ovb0274** fn_710006993c(UnkWalkList_ovb0274* list, f32 key) {
    if (list->keys.count == 0) {
        return list->data;
    }
    const u32 index = LowerKeyIndex(list->keys, key);
    return list->data + index;
}
