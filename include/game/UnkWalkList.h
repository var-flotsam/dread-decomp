#pragma once

// Unit 42: a sorted array of object pointers with its key table.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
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

UnkWalkObject_ovb0274** fn_710006993c(UnkWalkList_ovb0274* list, f32 key);
UnkWalkObject_ovb0274** fn_71000699a0(UnkWalkList_ovb0274* list, f32 key);
