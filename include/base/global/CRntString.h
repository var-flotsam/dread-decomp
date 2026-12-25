#pragma once

// base::global::CRntString: a string value type (0x30 bytes). The name comes from reflection
// (fn_7100007f84 describes it). Reflected default values and descriptions build one from a
// literal (fn_710007e704) or copy a global one (fn_710007ea60), and destroy it with
// fn_710007ecd4. The same three functions build the keys of the named registry
// (UnkNamedEntry in base/UnkNamedRegistry.h, the same layout). Member names are inferred from
// the code.
//
// The string is a heap copy from `allocator` (the default allocator when null), unless
// `borrowed` is set: then it points at memory the string doesn't own (fn_710007ecb4) and
// assignments leave it alone. An empty string's text is null, a one-byte block of its own,
// or a borrowed "".
//
// Names, layouts and comments in this file: (checked #1409)

#include "base/global/CRntVector.h"
#include "types.h"

// The three names below are inferred from what matched code does with the objects (the game has no
// RTTI); data/global_names.csv maps each to the original's object (tools/rename_global.py).
// The empty string the copies use; never freed.
// The name is a guess.
extern const char g_rnt_string_empty_text[] __attribute__((visibility("hidden")));
// The vtable of the allocator object that follows a string with 0x100 bytes of inline storage: callers
// store `g_inline_string_256_allocator_vtable + 2` (the address point) after CRntString_InitWithAllocator.
// Reached through the GOT slot at 0x7101cbb250, which is not itself the vtable.
extern void* g_inline_string_256_allocator_vtable[];
// The same for a string with 0x40 bytes of inline storage.
extern void* g_inline_string_64_allocator_vtable[];

namespace base::global {

class CRntString {
public:
    // The global empty string (g_empty_rnt_string, below): default strings are copied from it.
    static CRntString& Empty();

    // Leaves share_allocator unset (inlined in fn_710007eee0).
    CRntString() {
        borrowed = false;
        data = nullptr;
        length = 0;
        key = -1;
        allocator = nullptr;
    }
    CRntString(const char* str);           // fn_710007e704
    CRntString(const CRntString& other);   // fn_710007ea60
    CRntString(CRntString&& other);        // fn_710007eab4
    ~CRntString();                         // fn_710007ecd4

    IAllocator* GetAllocator() const {
        IAllocator* a = allocator;
        if (!a)
            a = GetDefaultAllocator();
        return a;
    }

    char* data;
    u32 length;
    IAllocator* allocator;  // +0x10
    bool share_allocator;     // +0x18: whether a string copied or moved from this one takes its allocator
    s64 key;                  // +0x20: the string's CRC-64, -1 when empty
    bool borrowed;            // +0x28
};
static_assert(sizeof(CRntString) == 0x30, "CRntString layout");

}  // namespace base::global

// The destructor, as a function (fn_710007ecd4): frees the heap copy. It is also what
// __cxa_atexit registers for global strings, and the second step of destroying a string with
// inline storage (after fn_710007ed40).
void CRntString_Destroy(base::global::CRntString* self);
// Replaces the text with a copy of `str` up to its terminator, in a block sized by `length` (fn_710007ebc8).
// The name is a guess.
void CRntString_SetText(base::global::CRntString* self, const char* str, u32 length, s64 key);
// Appends all of str, unless length is 0 or the string is borrowed; length otherwise only sizes the new block.
void CRntString_AppendText(base::global::CRntString* self, const char* str, u32 length);
// Appends another string's text (fn_710007f3b4, through fn_710007f3e4 with its data and length);
// returns the string.
base::global::CRntString* CRntString_Append(base::global::CRntString* self, const base::global::CRntString* other);
// Whether two strings differ, by their keys (fn_710007f220).
bool CRntString_KeysDiffer(const base::global::CRntString* a, const base::global::CRntString* b);
// Whether the string's text equals a C string (fn_710007f140, src/base/global/CRntString.cpp).
bool CRntString_EqualsCString(const base::global::CRntString* self, const char* str);
// Appends one character (through fn_710007f3e4); returns the string.
base::global::CRntString* CRntString_AppendChar(base::global::CRntString* self, char c);
// Whether the string contains `str` (fn_710007fb9c).
bool CRntString_Contains(const base::global::CRntString* self, const char* str);
// Concatenation: a new string (returned in memory) with a's text followed by b's
// (fn_710007eee0, src/base/global/CRntString.cpp).
base::global::CRntString CRntString_Concat(const base::global::CRntString* a, const base::global::CRntString* b);

// Builds an empty string that allocates from `allocator` (fn_710007e6e4): the first step of
// constructing a string with inline storage, whose allocator object follows the string (the
// callers set that object's vtable afterwards). Leaves share_allocator and borrowed clear.
void CRntString_InitWithAllocator(base::global::CRntString* self, base::IAllocator* allocator);
// Assigns a C string (fn_710007e77c) or another string's text and key (fn_710007eaa0), both
// through fn_710007ebc8.
void CRntString_AssignCString(base::global::CRntString* self, const char* str);
void CRntString_Assign(base::global::CRntString* self, const base::global::CRntString* other);
// Move-constructs from `other`: the heap copy and allocator are taken over, leaving `other` no text,
// unless `other` has an allocator it doesn't share (inline storage; +0x18 clear), when the text is
// copied instead.
void CRntString_MoveConstruct(base::global::CRntString* self, base::global::CRntString* other);
// Clears the string: frees the heap copy (unless borrowed) and resets data, length and key; the
// allocator is kept. The first step of destroying a string with inline storage, before
// fn_710007ecd4.
void CRntString_Clear(base::global::CRntString* self);

// The global empty string: default strings are copied from it, CPickableItemComponent_GetSetProperty
// (0x71009cf8f8, a guessed name) reads the pool's empty id as it, and callers of fn_7100075f78 pass it as
// a curve's modifiers when there are none.
extern base::global::CRntString g_empty_rnt_string;
inline base::global::CRntString& base::global::CRntString::Empty() { return g_empty_rnt_string; }
