#pragma once

// A string (base::global::CRntString, 0x30 bytes) followed by its own inline storage: an
// allocator with a vtable, N bytes, a word and a count. It is built empty on that storage
// (fn_710007e6e4), then assigned a C string (fn_710007e77c) or another string (fn_710007eaa0),
// and destroyed in two steps (fn_710007ed40, fn_710007ecd4); base/global/CRntString.h declares
// those.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/CRntString.h"
#include "types.h"

template <u32 N, void** Vtable>
struct UnkBufferString {
    u64 field_0x0[6];
    struct {
        void** vtable;
        u8 data[N];
    } storage;
    u64 field_tail;
    u32 field_tail_count;

    // The string part (not a member: the string's constructor and destructor run by hand).
    base::global::CRntString* Str() {
        return reinterpret_cast<base::global::CRntString*>(this);
    }
    const base::global::CRntString* Str() const {
        return reinterpret_cast<const base::global::CRntString*>(this);
    }

    void Init() {
        CRntString_InitWithAllocator(Str(), reinterpret_cast<base::IAllocator*>(&storage));
        storage.vtable = Vtable + 2;
        field_tail = 0;
        field_tail_count = 0;
    }

    UnkBufferString() { Init(); }
    explicit UnkBufferString(const char* str) {
        Init();
        CRntString_AssignCString(Str(), str);
    }
    UnkBufferString(const UnkBufferString& other) {
        Init();
        CRntString_Assign(Str(), other.Str());
    }
    ~UnkBufferString() {
        CRntString_Clear(Str());
        CRntString_Destroy(Str());
    }
};
