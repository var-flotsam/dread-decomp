#pragma once

// base::global::CStrId: a pooled, reference-counted string id. The name comes from
// reflection: fn_7100009658 (refl_GetType<base::global::CStrId>) describes the values built by
// fn_71000003d4. Reflection descriptors take their type name as one.
//
// Every other name in this header is inferred from what matched code does with the thing, with no
// source for it (no RTTI, no reflection, no string, nothing in mercury-engine-data-structures):
// StringPoolStorage, EnsureStringPool, StrIdInline, StrIdBase, and the globals g_string_pool,
// g_file_path_pool, g_empty_text and g_empty_str_id. None is the engine's name. The pool an id's
// entry lives in, base::global::StringPool, and the entry, StringPoolEntry, are base/global/StringPool.h.
//
// Names, layouts and comments in this file: (checked #1409)

#include "base/global/CRntString.h"
#include "base/global/StringPool.h"
#include "types.h"

// The empty text an id with no string reads as (also what the constructor from a CRntString,
// fn_7100000850 in src/base/global/fn_71000003d4.cpp, gives the pool for a null text with a length).
// The three names below are inferred from what matched code does with the objects; data/global_names.csv
// maps each to the original's object (tools/rename_global.py).
extern const char g_empty_text[] __attribute__((visibility("hidden")));

// The global string pool (reached through the GOT): null until the first id is built. Defined here, not only
// declared: fn_7100ec32c0 keeps the loaded pool across a 12-byte copy, which takes knowing the pointer's size.
inline base::global::StringPool* g_string_pool = nullptr;
// CFilePathStrId's pool (base/global/CFilePathStrId.h).
extern base::global::StringPool* g_file_path_pool;
void StringPool_Release(base::global::StringPool* pool, base::global::StringPoolEntry* data);
u64 StringCrc64(const char* str, u64 length);  // CRC64 of a string
base::global::StringPoolEntry* StringPool_Find(base::global::StringPool* pool, u64 hash);  // lookup
base::global::StringPoolEntry* StringPool_Insert(base::global::StringPool* pool, u64 hash, const char* str,
                                           u32 length, bool flag);  // insert
// The string pool's size, buckets and nodes alike (45,000).
// The name is a guess.
u32 StringPool_Capacity();
void StringPool_InitHeap();
// A string id's destructor, out of line: what static initialisers register with the atexit stub.
void CStrId_Destroy(void* id);

namespace base::global {

// The pool's own storage (0xe8 bytes), a weak function-local static (guard and object reached
// through the GOT): what the string-id constructor builds when there's no pool yet. The
// constructor builds the pool in place, with `capacity` buckets and as many nodes, and publishes it
// in `published_in`; the destructor frees the nodes and clears that global. The name is inferred.
struct StringPoolStorage {
    // The pool. The original builds it member by member in the constructor below and tears it down
    // in the destructor, with calls StringPool's own members' constructors and destructors would not
    // make (the empty entry's string is built borrowed, the set's teardown is one out-of-line call), so
    // it is storage the size of a StringPool rather than a StringPool member constructed implicitly.
    alignas(StringPool) u8 storage[sizeof(StringPool)];

    StringPool* Pool() { return reinterpret_cast<StringPool*>(storage); }

    // Defined in src/base/global/StringPoolStorage.cpp; the comments name the originals for
    // tools/check.py (tools/dread/asm_labels.py).
    StringPoolStorage(u32 capacity, StringPool** published_in);  // fn_710007fe68
    ~StringPoolStorage();  // fn_7100080004
};

inline void EnsureStringPool() {
    static StringPoolStorage s_holder(StringPool_Capacity(), &g_string_pool);
    StringPool_InitHeap();
}

// Tag for the string-id constructors' always-inline definitions (base/global/StrIdInline.h): a device
// of this tree to choose between the two definitions, not an engine type. Game code calls the
// constructor out of line (fn_71000003d4); some code has it inlined, with the string length folded
// (StrIdInline.h lists where).
struct StrIdInline {};

}  // namespace base::global

namespace base::global {

// The base of the global pool's string ids: the pointer and the constructor (fn_71000003d4). Its destructor is
// trivial; CStrId releases the string in its own.
class StrIdBase {
public:
    StringPoolEntry* data;

    StrIdBase(const char* str, bool flag);  // fn_71000003d4
    // The same constructor, defined inline in base/global/StrIdInline.h (matches fn_71000003d4 out of line).
    StrIdBase(StrIdInline, const char* str, bool flag);
    StrIdBase(const StrIdBase& other) = default;

    // The id's text, counting the read (inlined wherever an id is shown or compared as text).
    const char* Text() const {
        ++data->reads;
        return data->string.data ? data->string.data : g_empty_text;
    }

protected:
    // Leaves `data` for the derived constructor to set: an out-of-line one (fn_7100000850), or the default one.
    struct BuiltOutOfLine {};
    explicit StrIdBase(BuiltOutOfLine) {}

    // Inlined into the move-assignments. Like the destructor, it decrements and tests in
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
    // Not inherited: an inheriting constructor wouldn't be inlined. Defined in base/global/StrIdInline.h.
    CStrId(StrIdInline tag, const char* str, bool flag);
    // From a string, out of line (fn_7100000850, below).
    CStrId(const CRntString& str, bool flag);
    // The global empty string id (g_empty_str_id, below): default ids are copied from it.
    static CStrId& Empty();
    // Built empty: the pool's empty string, made first if there is no pool yet (fn_7100e68f44).
    CStrId() : StrIdBase(BuiltOutOfLine()) {
        data = nullptr;
        if (!g_string_pool)
            EnsureStringPool();
        data = &g_string_pool->empty;
    }

    CStrId(const CStrId& other) : StrIdBase(other) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    CStrId& operator=(CStrId&& other) {
        MoveFrom(other);
        return *this;
    }
    // Matched in the tunables' registration (fn_7100072940): `data` is read before `other.data`, and the
    // released id is reloaded for the release call (the game is built without type-based alias analysis, so
    // a store to the count may change `data`).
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
    // The move assignment of the records that hold an id (fn_71002e1dc0, fn_71003eeca8) and of the
    // keyed arrays' iterator values (fn_7100e558f8, fn_7100e5ae40): the id is released as the
    // destructor releases it, in two steps (the original reloads `data` and the count after the
    // decrement), left empty, then takes the other's; the other gets the empty id. The game has
    // this second move form beside operator=: the emptying store is overwritten at once, but with
    // it a moved-from temporary's destructor folds away entirely (CFunction's name in every
    // reflected function registration, fn_7100a19530), while operator= has no emptying store
    // (fn_71001a6f54 matches only that way).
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
    // The same, from a temporary: `id.ReleaseAndTake(CStrId(text, true))`.
    void ReleaseAndTake(CStrId&& other) { ReleaseAndTake(other); }
    // The same take into a slot that holds no id yet (an array's grown or moved-into storage):
    // nothing is released first (fn_71002a6d38, fn_7100e6164c).
    static void MoveConstruct(CStrId* slot, CStrId& other) {
        slot->data = other.data;
        other.data = &g_string_pool->empty;
    }

    // Ids are equal when they share the pooled string.
    bool operator==(const CStrId& other) const { return data == other.data; }
    // The bucket hash of an id: its string's hash, folded to one word.
    u32 Hash() const { return data->Hash(); }
};

}  // namespace base::global

// The string-id constructor from a CRntString (fn_7100000850), out of line: the string's cached
// CRC-64 (`key`) is the pool hash, so nothing is rehashed. A string of length 0 gives the pool's
// empty entry without a lookup. Defined in src/base/global/fn_71000003d4.cpp.
void CStrId_ConstructFromRntString(base::global::StrIdBase* self, const base::global::CRntString& str, bool flag);
inline base::global::CStrId::CStrId(const CRntString& str, bool flag) : StrIdBase(BuiltOutOfLine()) {
    CStrId_ConstructFromRntString(this, str, flag);
}

// The global empty string id: a guarded static that unit 0's initializer (fn_7100001390) builds
// from no string, so it holds the pool's empty entry; its destructor is fn_710000051c. Default
// ids are copied from it and ids are compared with it. The name is inferred (data/global_names.csv).
extern base::global::CStrId g_empty_str_id;
inline base::global::CStrId& base::global::CStrId::Empty() { return g_empty_str_id; }
