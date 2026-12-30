#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "types.h"

// An element of the array ResizeStrIdEntryArray resizes, built by fn_710014d930.
struct __attribute__((packed)) UnkElement_710014d930 {
    base::UnkStrIdMember id;
    f32* field_0x8;
    u32 count;  // of the floats at +0x8
    s32 field_0x14;
    u64 field_0x18;
};
static_assert(sizeof(UnkElement_710014d930) == 0x20, "UnkElement_710014d930 layout");

// The array: a count, then the elements in place.
struct __attribute__((packed)) UnkElementArray_710014d930 {
    u32 count;
    UnkElement_710014d930 elements[1];
};
