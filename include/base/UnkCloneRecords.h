#pragma once

// Records of string ids and other members, matched one family at a time (tools/gen_clones.py
// scan and reference kinds): their copy constructors, assignments, destructors and clears.
// Layouts and names are placeholders inferred from the code.

#include <functional>
#include <initializer_list>
#include <new>

#include "UnkClone.h"
#include "base/UnkCloneHelpers.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "types.h"

void fn_7100067ebc(char* self, const char* other);
namespace base { struct UnkStrIdVec; }
void fn_710000542c(base::UnkStrIdVec* self, u32 capacity);
// Builds a string-id vector from an array of ids, a growth step, an allocator (the default one when null) and
// the allocation flags (defined in src/game/UnkTU1449/UnkTU1449_EventSource_ovb0197.cpp).
void ConstructStrIdVectorFromIdArray(base::UnkStrIdVec* self, const base::global::CStrId* ids, u64 size, u32 step,
                                     base::IAllocator* allocator, u32 flags);
void fn_71011cf394(void* a0, void* a1, void* holder, void* a3, u32 a4);

namespace base {

// A record of an 8-byte field, a u32 and two string ids, copy-assigned past its first field
// (fn_7100bc59fc and its identical copies).
template <class Tag>
struct UnkStrIdPairRecord {
    u64 field_0x0;
    u32 field_0x8;
    global::CStrId a;
    global::CStrId b;

    UnkStrIdPairRecord& operator=(const UnkStrIdPairRecord& other) {
        if (this != &other) {
            field_0x8 = other.field_0x8;
            a = other.a;
            b = other.b;
        }
        return *this;
    }
};

// A copy constructor of a class derived from a polymorphic base whose constructor is out of line
// (fn_7100067ebc sets the base's vtable and a zero u32 at 8, and copies nothing): the middle class's vtable,
// string ids at 0x10, 0x30 and 0x60, a file path at 0x20 and plain fields between them, then the class's own
// field at 0x68 and vtable (fn_7100ba10d4 and its copies, two per class). UnkCopyCtorTraits names
// mid_vtable() and vtable().
template <class Tag>
void refl_PathRecordCopyCtor(char* self, const char* other) {
    using Traits = UnkCopyCtorTraits<Tag>;
    fn_7100067ebc(self, other);
    *reinterpret_cast<char**>(self) = Traits::mid_vtable() + 0x10;
    new (self + 0x10) global::CStrId(*reinterpret_cast<const global::CStrId*>(other + 0x10));
    *reinterpret_cast<u32*>(self + 0x18) = *reinterpret_cast<const u32*>(other + 0x18);
    new (self + 0x20) global::CFilePathStrId(*reinterpret_cast<const global::CFilePathStrId*>(other + 0x20));
    *reinterpret_cast<u32*>(self + 0x28) = *reinterpret_cast<const u32*>(other + 0x28);
    new (self + 0x30) global::CStrId(*reinterpret_cast<const global::CStrId*>(other + 0x30));
    *reinterpret_cast<u64*>(self + 0x38) = *reinterpret_cast<const u64*>(other + 0x38);
    __builtin_memcpy(self + 0x40, other + 0x40, 0x1c);
    new (self + 0x60) global::CStrId(*reinterpret_cast<const global::CStrId*>(other + 0x60));
    *reinterpret_cast<u64*>(self + 0x68) = *reinterpret_cast<const u64*>(other + 0x68);
    *reinterpret_cast<char**>(self) = Traits::vtable() + 0x10;
}

// A vector of string ids (CRntVector's layout) whose Reserve is out of line (fn_710000542c).
// PushBack grows by the step as CRntVector::PushBack does and stores the id bitwise, so the
// count is reloaded after the retain.
struct UnkStrIdVec {
    global::CStrId* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    IAllocator* allocator;

    void Reserve(u32 n) { fn_710000542c(this, n); }
    void PushBack(const global::CStrId& v) {
        u32 n = count;
        u32 c = capacity;
        if (c <= n && step != 0)
            c = (n / step + 1) * step;
        if ((s32)n >= (s32)c)
            for (;;) {
            }
        Reserve(c);
        global::CStrId* slot = &data[count];
        global::StringPoolEntry* d = v.data;
        __builtin_memcpy(slot, &d, 8);
        if (&g_string_pool->empty != d)
            ++d->ref_count;
        ++count;
    }
    // From a list of ids, out of line (ConstructStrIdVectorFromIdArray).
    UnkStrIdVec(std::initializer_list<global::CStrId> ids, u32 step, IAllocator* allocator, u32 flags) {
        ConstructStrIdVectorFromIdArray(this, ids.begin(), ids.size(), step, allocator, flags);
    }
    UnkStrIdVec(const UnkStrIdVec& other)
        : data(nullptr), count(0), capacity(0), step(other.step), field_0x14(other.field_0x14),
          flags(other.flags), allocator(other.allocator) {
        Reserve(other.capacity);
        for (const global::CStrId *p = other.data, *e = p + other.count; p != e; ++p)
            PushBack(*p);
    }
};

// A copy constructor through three vtables: the base's with 0x20 bytes from 8, the middle
// class's with a string-id vector at 0x28 and 0x10 bytes from 0x50, then the class's with a
// word at 0x60 (fn_71005b4d50 and its copies, two per class). UnkCopyCtorTraits names
// base_vtable(), mid_vtable() and vtable().
template <class Tag>
void refl_StrIdVecRecordCopyCtor(char* self, const char* other) {
    using Traits = UnkCopyCtorTraits<Tag>;
    *reinterpret_cast<char**>(self) = Traits::base_vtable() + 0x10;
    __builtin_memcpy(self + 8, other + 8, 0x20);
    *reinterpret_cast<char**>(self) = Traits::mid_vtable() + 0x10;
    new (self + 0x28) UnkStrIdVec(*reinterpret_cast<const UnkStrIdVec*>(other + 0x28));
    __builtin_memcpy(self + 0x50, other + 0x50, 0x10);
    *reinterpret_cast<char**>(self) = Traits::vtable() + 0x10;
    *reinterpret_cast<u64*>(self + 0x60) = *reinterpret_cast<const u64*>(other + 0x60);
}

// A heap object of a vtable (UnkFunctionHolderTraits<Tag>::vtable(), stored before the
// members) and a copied std::function; refl_AddFunctionHolder creates one from a function
// passed by reference (copied once into the by-value parameter, then into the object) and
// hands it to fn_71011cf394 (fn_7100af30a0 and its copies, one per vtable). The function's
// signature is unknown; copying doesn't depend on it.
template <class Tag>
struct UnkFunctionHolderTraits;

template <class Tag>
struct UnkFunctionHolder {
    char* vtable;
    u64 field_0x8;
    std::function<void()> fn;

    UnkFunctionHolder(std::function<void()> f) : vtable(UnkFunctionHolderTraits<Tag>::vtable() + 0x10), fn(f) {}
};

template <class Tag>
void refl_AddFunctionHolder(void* a0, void* a1, const std::function<void()>& f, void* a3, u32 a4) {
    fn_71011cf394(a0, a1, new UnkFunctionHolder<Tag>(f), a3, a4);
}

// Parallel arrays of vectors and string-id keys; Clear releases the keys (leaving the empty id), frees the
// vectors and empties the array (fn_710027e494 and its identical copies). The vectors' elements need no
// destructor; their type isn't shown, u8 stands in for it. The vector loop counts in u32, as the original
// does.
template <class Tag>
struct UnkKeyedVecArray {
    global::CRntVector<u8>* values;
    UnkStrIdMember* keys;
    u32 count;

    void Clear() {
        if (keys && count)
            for (u64 i = 0; i < count; ++i)
                keys[i].~UnkStrIdMember();
        if (values && count)
            for (u32 i = 0; i < count; ++i)
                values[i].Free();
        count = 0;
    }
};

// A CRntSmallDictionary<CStrId, V> (values of `Size` bytes with an out-of-line destructor) moved into: the
// keys are released and the values destroyed (the old arrays are not freed, as in CRntVector's move
// assignment), then other's fields are taken (fn_71000d8428 and its copies). Clear alone is out of line too
// (fn_71000d78ec and its copies).
template <class Tag, u64 Size>
struct UnkKeyedMoveArray {
    UnkCloneDtorElem<Tag, Size>* values;
    UnkStrIdMember* keys;
    u32 count;
    u32 capacity;
    u32 field_0x18;  // CRntSmallDictionary's step
    u32 flags;
    IAllocator* allocator;

    // Out of line in fn_71000d78ec and its copies.
    __attribute__((always_inline)) void Clear() {
        if (keys && count)
            for (u64 i = 0; i < count; ++i)
                keys[i].~UnkStrIdMember();
        if (values && count)
            for (u64 i = 0; i < count; ++i)
                values[i].~UnkCloneDtorElem<Tag, Size>();
        count = 0;
    }
    UnkKeyedMoveArray& operator=(UnkKeyedMoveArray&& other) {
        Clear();
        allocator = other.allocator;
        keys = other.keys;
        values = other.values;
        capacity = other.capacity;
        count = other.count;
        flags = other.flags;
        field_0x18 = other.field_0x18;
        other.count = 0;
        other.values = nullptr;
        other.keys = nullptr;
        return *this;
    }
};

// The pair a reflected dictionary's TKeyElementIterator yields: a string-id key and a vector of its own
// (state 1; u8 stands in for the element type) or pointers to a key and a value (state 2, `pair`).
// UnkKeyedStrIdVecVariant is the pooled dictionary's iterator, with the pointer to its node in front (`key`,
// which is not a key). Reset destroys the id and frees the vector (fn_710075c9d4 and its copies).
template <class Tag>
struct UnkStrIdVecVariant {
    struct Pair {
        u64 a, b;
    };
    union {
        struct {
            UnkStrIdMember id;
            global::CRntVector<u8> vec;
        } named;
        Pair pair;
    };
    u32 state;

    __attribute__((always_inline)) void Reset() {
        switch (state) {
        case 1:
            named.vec.Free();
            named.id.~UnkStrIdMember();
            state = 0;
            break;
        case 2:
            state = 0;
            break;
        }
    }
};

template <class Tag>
struct UnkKeyedStrIdVecVariant {
    u64 key;
    UnkStrIdVecVariant<Tag> value;

    void Reset() { value.Reset(); }
};

// A callback list and a string id, alone or as an iterator's pair, with the entry's index in front (`key`, a
// u32); only the destructor is out of line (fn_7100894000, and fn_71008933d4 for the pair, and their
// copies). UnkCallbackTraits names the list's vtables.
template <class Tag>
struct UnkCallbackEntry {
    UnkCallbackListShort<Tag> list;
    UnkStrIdMember id;
    ~UnkCallbackEntry() {}
};

template <class Tag>
struct UnkKeyedCallbackEntry {
    u64 key;
    UnkCallbackListShort<Tag> list;
    UnkStrIdMember id;
    ~UnkKeyedCallbackEntry() {}
};

}  // namespace base
