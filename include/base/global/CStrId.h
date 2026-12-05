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

#include "base/global/CRntString.h"
#include "base/global/StringPool.h"
#include "types.h"

// The empty text an id with no string reads as (also what the CRntString constructors pass to the
// pool for a string with no text; fn_7100000850, src/base/global/fn_71000003d4.cpp).
// The three names below are inferred from what matched code does with the objects; data/global_names.csv
// maps each to the original's object (tools/rename_global.py).
extern const char g_empty_text[] __attribute__((visibility("hidden")));

// The global string pool (reached through the GOT): null until the first id is built.
extern base::global::StringPool* g_string_pool;
// CFilePathStrId's pool (base/global/CFilePathStrId.h).
extern base::global::StringPool* g_file_path_pool;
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
// constructor out of line (fn_71000003d4); a few base library getters (base::file, base::animation)
// have it inlined, with the string length folded.
struct StrIdInline {};

}  // namespace base::global

namespace base::global {

// What CStrId and UnkStrId share: the pointer and the constructor (fn_71000003d4). Its
// destructor is trivial; each id type releases the string in its own destructor.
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
    // Matched in refl_RegisterNamed (fn_7100072940): `data` is read before `other.data`, and the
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
    // keyed arrays' iterator values (fn_7100e558f8, fn_7100e5ae40): the id is released like a
    // destructor would, but in two steps (the original reloads `data` and the count after the
    // decrement), then takes the other's; the other gets the empty id.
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
// ids are copied from it and ids are compared with it. The name is inferred (data/global_names.csv).
extern base::global::CStrId g_empty_str_id;
inline base::global::CStrId& base::global::CStrId::Empty() { return g_empty_str_id; }
