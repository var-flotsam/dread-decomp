#pragma once

// base::global::CStrId: a pooled, reference-counted string id. The name comes from
// reflection: fn_7100009658 (refl_GetType<base::global::CStrId>) describes the values built by
// fn_71000003d4. Reflection descriptors take their type name as one. Members keep
// offset-based names.
//
// Every other name in this header is inferred from what matched code does with the thing, with no
// source for it (no RTTI, no reflection, no string, nothing in mercury-engine-data-structures):
// StringPoolEntry, StringPool, StringPoolStorage, EnsureStringPool, StrIdInline, StrIdBase, and the
// globals g_string_pool, g_file_path_pool and g_empty_text. None is the engine's name.

#include "types.h"

namespace base {
struct IAllocator;  // base/global/CRntVector.h
}  // namespace base

namespace base::global {

class CRntString;

// A pooled string (0x48 bytes), what an id points at. The pool builds it (StringPool_Insert; its own empty
// one in its constructor, src/base/global/StringPoolStorage.cpp) as base/global/UnkStringPoolBody.h lays it
// out: the pool's copy of the text, the count, the string, whether the copy is the pool's, the read count.
struct StringPoolEntry {
    // The pool's own copy of the text, when it keeps one (null in the empty entry).
    char* heap_copy;
    // A union member: Clang gives union accesses no type-based alias info, so the decrement in
    // CStrId's move-assignment and destructors forces the reloads the original has
    // (CStrId::data and ref_count after `--ref_count`).
    union {
        s32 ref_count;  // 0x8
    };
    // The string itself, 0x10 to 0x40: a CRntString in the original (base/global/CRntString.h, whose members
    // these are), of which only the text and the key are read through an id. Its key, the 64-bit hash, is
    // read as two words (an s64, so 8-byte aligned).
    const char* text;             // 0x10 (CRntString::data)
    u32 length;                   // 0x18 (CRntString::length)
    IAllocator* allocator;        // 0x20 (CRntString::allocator)
    bool owns_allocator;          // 0x28 (CRntString::owns_allocator)
    alignas(8) u32 hash[2];       // 0x30 (CRntString::key)
    bool borrowed;                // 0x38 (CRntString::borrowed)
    // The flag the entry was created with (StringPool_Insert's last argument, the string-id constructors'
    // `flag`): when set and there is text, the pool copies the text into heap_copy and the string refers to
    // the copy. The pool's empty entry has it set.
    alignas(8) bool copy_text;    // 0x40
    // How often the text was read (StrIdBase::Text). A union member for the same reason as
    // ref_count: after the increment the original reloads the id and whatever else it read.
    union {
        s32 reads;  // 0x44
    };

    // The key read whole, as one 64-bit word (the timeline and parasite lookups).
    u64 Key() const { return *reinterpret_cast<const u64*>(hash); }
    // The whole string, for the calls that take the CRntString by reference.
    const CRntString& String() const { return *reinterpret_cast<const CRntString*>(&text); }
};
static_assert(__builtin_offsetof(StringPoolEntry, text) == 0x10, "StringPoolEntry layout");
static_assert(__builtin_offsetof(StringPoolEntry, hash) == 0x30, "StringPoolEntry layout");
static_assert(__builtin_offsetof(StringPoolEntry, reads) == 0x44, "StringPoolEntry layout");
static_assert(__builtin_offsetof(StringPoolEntry, copy_text) == 0x40, "StringPoolEntry layout");
static_assert(sizeof(StringPoolEntry) == 0x48, "StringPoolEntry layout");

// The pool as an id sees it (its whole layout, 0xe8 bytes, is base/global/UnkStringPoolBody.h): the global it
// is published in, a byte, then (from 0x10) the empty string every default id points at.
struct StringPool {
    StringPool** published_in;
    // Cleared by the constructor (src/base/global/StringPoolStorage.cpp); read by none of the pool's functions
    // (insert, find, release, the destructor) or any other seen, so what it is for is not shown.
    bool unk_0x8;
    StringPoolEntry empty;  // 0x10
};
static_assert(__builtin_offsetof(StringPool, empty) == 0x10, "StringPool layout");

}  // namespace base::global

// The empty text an id with no string reads as (also what the CRntString constructors pass to the
// pool for a string with no text; fn_7100000850, src/base/global/fn_71000003d4.cpp).
// The three names below are inferred from what matched code does with the objects; each label is the
// original's object, by address, which is how tools/check.py knows it.
extern const char g_empty_text[] asm("g_unk_710162e2ed") __attribute__((visibility("hidden")));

// The global string pool (reached through the GOT): null until the first id is built.
extern base::global::StringPool* g_string_pool asm("g_unk_7101d47108");
// CFilePathStrId's pool (base/global/CFilePathStrId.h).
extern base::global::StringPool* g_file_path_pool asm("g_unk_7101d47200");
void StringPool_Release(base::global::StringPool* pool, base::global::StringPoolEntry* data);
u64 StringCrc64(const char* str, u64 length);  // CRC64 of a string
base::global::StringPoolEntry* StringPool_Find(base::global::StringPool* pool, u64 hash);  // lookup
base::global::StringPoolEntry* StringPool_Insert(base::global::StringPool* pool, u64 hash, const char* str,
                                           u32 length, bool flag);  // insert
// The string pool's size, buckets and nodes alike (45,000).
u32 StringPool_Capacity();
void StringPool_InitHeap();
// A string id's destructor, out of line: what static initialisers register with the atexit stub.
void CStrId_Destroy(void* id);

namespace base::global {

// The pool's own storage (0xe8 bytes), a weak function-local static (guard and object reached
// through the GOT): what the string-id constructor builds when there's no pool yet. The
// constructor builds the pool in place (base/global/UnkStringPoolBody.h lays it out), with
// `capacity` buckets and as many nodes, and publishes `this` as the StringPool* in `published_in`;
// the destructor frees the nodes and clears that global. The name is inferred.
struct StringPoolStorage {
    // The pool, as base/global/UnkStringPoolBody.h lays it out; nothing reads it through this type.
    u8 bytes[0xe8];
    // Defined in src/base/global/StringPoolStorage.cpp; the comments name the originals for
    // tools/check.py (tools/dread/asm_labels.py).
    StringPoolStorage(u32 capacity, StringPool** published_in);  // fn_710007fe68
    ~StringPoolStorage();  // fn_7100080004
};

inline void EnsureStringPool() {
    static StringPoolStorage s_holder(StringPool_Capacity(), &g_string_pool);
    StringPool_InitHeap();
}

// Tag for the string-id constructor's always-inline definition: a device of this tree to choose
// between the two definitions, not an engine type. Game code calls the constructor out of line
// (fn_71000003d4); a few base library getters (base::file, base::animation) have it inlined,
// with the string length folded.
struct StrIdInline {};

}  // namespace base::global

namespace base::global {

// What CStrId and UnkStrId share: the pointer and the constructor (fn_71000003d4). Its
// destructor is trivial; each id type releases the string in its own destructor.
class StrIdBase {
public:
    StringPoolEntry* data;

    StrIdBase(const char* str, bool flag);  // fn_71000003d4
    // The same constructor, defined inline (matches fn_71000003d4 out of line).
    __attribute__((always_inline)) StrIdBase(StrIdInline, const char* str, bool flag) {
        data = nullptr;
        if (!g_string_pool)
            EnsureStringPool();
        if (str) {
            u64 length = __builtin_strlen(str);
            if (length) {
                u64 hash = StringCrc64(str, length);
                data = StringPool_Find(g_string_pool, hash);
                if (data)
                    ++data->ref_count;
                else
                    data = StringPool_Insert(g_string_pool, hash, str, length, flag);
            }
        }
        if (!data)
            data = &g_string_pool->empty;
    }
    StrIdBase(const StrIdBase& other) = default;

    // The id's text, counting the read (inlined wherever an id is shown or compared as text).
    const char* Text() const {
        ++data->reads;
        return data->text ? data->text : g_empty_text;
    }

protected:
    // Leaves `data` for an out-of-line constructor to set (fn_7100000850).
    struct BuiltOutOfLine {};
    explicit StrIdBase(BuiltOutOfLine) {}

    // Inlined into the move-assignments. Unlike the destructors, it decrements and tests in
    // two steps (the original reloads `data` and the count after the decrement). The
    // moved-from id gets the empty string of a freshly loaded pool.
    void MoveFrom(StrIdBase& other) {
        StringPool* pool = g_string_pool;
        if (pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
        }
        data = other.data;
        other.data = &g_string_pool->empty;
    }
};

class CStrId : public StrIdBase {
public:
    using StrIdBase::StrIdBase;
    // Not inherited: an inheriting constructor wouldn't be inlined.
    __attribute__((always_inline)) CStrId(StrIdInline tag, const char* str, bool flag)
        : StrIdBase(tag, str, flag) {}
    // From a string, out of line (fn_7100000850, below).
    CStrId(const CRntString& str, bool flag);
    // The global empty string id (g_empty_str_id, below): default ids are copied from it.
    static CStrId& Empty();

    CStrId(const CStrId& other) : StrIdBase(other) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    CStrId& operator=(CStrId&& other) {
        MoveFrom(other);
        return *this;
    }
    // Matched in refl_RegisterNamed (fn_7100072940): `data` is read before `other.data`, and the
    // released id is reloaded for the release call (ref_count is a union member).
    CStrId& operator=(const CStrId& other) {
        if (data != other.data) {
            StringPoolEntry* d = other.data;
            StringPool* pool = g_string_pool;
            if (d != &pool->empty)
                ++d->ref_count;
            if (data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0)
                    StringPool_Release(pool, data);
            }
            data = d;
        }
        return *this;
    }
    // The count is decremented, then tested (the dictionaries' clears and move-assignments reload it after
    // the store); where nothing is stored in between, both forms compile the same.
    ~CStrId() {
        if (StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
    // The release part of ReleaseAndTake on its own (fn_71002ee65c): the same two-step release,
    // leaving the empty id.
    void Reset() {
        if (StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
    // The move assignment of the records that hold an id (fn_71002e1dc0, fn_71003eeca8): the id is
    // released like a destructor would, but in two steps (the original reloads `data` and the
    // count after the decrement), then takes the other's; the other gets the empty id.
    void ReleaseAndTake(CStrId& other) {
        if (StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
        data = other.data;
        other.data = &g_string_pool->empty;
    }
    // ReleaseAndTake as the move of the keyed arrays' iterator values and of their records
    // (fn_7100e558f8, fn_7100e5ae40): the moved-from id gets the empty id through a store with no
    // type-based alias info, so what follows (the pool, counts, array pointers, the holder's kind)
    // is loaded again, as the original does. Elsewhere (fn_71000d8b90, fn_71002d9994) the original
    // keeps those values across the store, so it is a member of its own.
    void ReleaseAndTakeReloading(CStrId& other) {
        Reset();
        data = other.data;
        union Slot {
            StringPoolEntry* p;
        };
        reinterpret_cast<Slot*>(&other.data)->p = &g_string_pool->empty;
    }
    // The same take into a slot that holds no id yet (an array's grown or moved-into storage):
    // nothing is released first (fn_71002a6d38, fn_7100e6164c).
    static void MoveConstructReloading(CStrId* slot, CStrId& other) {
        slot->data = other.data;
        union Slot {
            StringPoolEntry* p;
        };
        reinterpret_cast<Slot*>(&other.data)->p = &g_string_pool->empty;
    }

    // Ids are equal when they share the pooled string.
    bool operator==(const CStrId& other) const { return data == other.data; }
    // The bucket hash of an id: its string's hash, folded to one word.
    u32 Hash() const {
        return data->hash[0] ^ data->hash[1];
    }
};

// The id type of a reflected function's name (CFunction+0x30). It is built by the same
// constructor as CStrId but destroyed differently: in fn_71004f01a8 the CStrId passed to
// fn_7100097550 is released by CStrId's destructor (empty id from the pool reloaded after a
// release), while the moved-from temporary assigned to the name folds away only if its
// destructor ends with `data = &pool->empty` on the pool it loaded first. The getter and
// setter initialisers (fn_71004f01a8, fn_7100a19530) match that way. Their release branch
// is dead, so the release part of this destructor is unverified.
class UnkStrId : public StrIdBase {
public:
    using StrIdBase::StrIdBase;
    UnkStrId& operator=(UnkStrId&& other) {
        MoveFrom(other);
        return *this;
    }
    ~UnkStrId() {
        if (StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                if (--data->ref_count == 0)
                    StringPool_Release(pool, data);
            }
            data = &pool->empty;
        }
    }
};

class CRntString;

}  // namespace base::global

// The string-id constructor from a CRntString (fn_7100000850), out of line: the string's cached
// CRC-64 (`key`) is the pool hash, so nothing is rehashed, and a string with no text is passed as
// "". Defined in src/base/global/fn_71000003d4.cpp.
void CStrId_ConstructFromRntString(base::global::StrIdBase* self, const base::global::CRntString& str, bool flag);
inline base::global::CStrId::CStrId(const CRntString& str, bool flag) : StrIdBase(BuiltOutOfLine()) {
    CStrId_ConstructFromRntString(this, str, flag);
}

// The global empty string id: a guarded static that unit 0's initializer (fn_7100001390) builds
// from no string, so it holds the pool's empty entry; its destructor is fn_710000051c. Default
// ids are copied from it and ids are compared with it. Declared by its address name, which many
// sources (and the generated clones) still use; g_empty_str_id is the inferred name, a reference
// to the same object (a use of the reference is a use of the object, so code is unchanged).
extern base::global::CStrId g_unk_7101d470e0;
inline constexpr base::global::CStrId& g_empty_str_id = g_unk_7101d470e0;
inline base::global::CStrId& base::global::CStrId::Empty() { return g_empty_str_id; }
