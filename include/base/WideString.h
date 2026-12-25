#pragma once

// base::WideString (inferred name; no reflection type, RTTI or string names it): a text of 32-bit characters, 0x20 bytes.
// GUI::CLabel and GUI::CText hold theirs by value. The virtual table is the original's object at 0x7101a1a0e0. The text is
// built from a narrow one (fn_7100066b38) or from 32-bit characters (fn_7100066af0), assigned (fn_7100066d4c), compared
// (fn_7100067130), added to one character at a time (fn_7100067430) and freed (fn_7100066e44).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

namespace base {

struct IAllocator;

struct WideString {
    virtual ~WideString();
    // Slot 2: frees the text and copies `length` characters, or makes room for them when `source` is null.
    virtual void Set(const char32_t* source, u32 source_length);
    virtual WideString& Assign(const WideString& other);     // slot 3
    virtual WideString& Assign(const char32_t* characters);  // slot 4

    char32_t* characters;   // 0x8: ends in a zero; null when empty
    u32 length;             // 0x10
    IAllocator* allocator;  // 0x18: null for the default allocator
};
static_assert(sizeof(WideString) == 0x20, "base::WideString layout");

}  // namespace base
