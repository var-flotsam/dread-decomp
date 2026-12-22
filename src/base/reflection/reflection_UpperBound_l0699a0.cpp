// Unit 42: returns the slot of the first object whose key is above a value, using the list's sorted
// key table. Names and layouts are placeholders.
#include "types.h"
#include <algorithm>
#include <iterator>

struct UnkWalkObject_ovb0274;

// A position in the sorted key table.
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

inline u32 UpperKeyIndex(const UnkWalkKeys& keys, const f32& key) {
    return std::upper_bound(keys.begin(), keys.end(), key) - keys.begin();
}

UnkWalkObject_ovb0274** fn_71000699a0(UnkWalkList_ovb0274* list, f32 key) {
    if (list->keys.count == 0) {
        return list->data;
    }
    const u32 index = UpperKeyIndex(list->keys, key);
    return list->data + index;
}
