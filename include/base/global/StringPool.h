#pragma once

// base::global::StringPool, the engine's string pool (0xe8 bytes): what g_string_pool and
// g_file_path_pool point at, and what every string id's entry (StringPoolEntry) lives in. A
// pooled string is kept once, under its CRC-64, with a count of the ids that hold it; the pool
// keeps its own empty entry, which every empty id points at.
//
// No source names the pool or any part of it (no RTTI, reflection, string or
// mercury-engine-data-structures entry): every name in this header is inferred from what the
// pool's own functions do with the thing. The constructor and destructor are
// base::global::StringPoolStorage's (base/global/CStrId.h, src/base/global/StringPoolStorage.cpp);
// the insert, find and release are StringPool_Insert, StringPool_Find and StringPool_Release; what
// they share besides the layout is in base/global/StringPoolInternals.h.
//
// Names, layouts and comments in this file: (checked #1409)

#include "base/global/CRntString.h"
#include "base/global/ChainedHashSet.h"
#include "types.h"

namespace base::global {

struct StringPool;
struct UnkStringBlock;

// A pooled string (0x48 bytes), what an id points at. The pool builds it (StringPool_Insert; its own
// empty one in its constructor): the pool's copy of the text, the count, the string, whether the copy
// is the pool's, the read count. The names are inferred.
struct StringPoolEntry {
    // The string heap's block (base/global/UnkStringHeap.h) holding the pool's own copy of the text; null when it
    // keeps none, as in the empty entry.
    UnkStringBlock* heap_block;
    // How many ids hold the entry.
    s32 ref_count;  // 0x8
    // The string itself (0x10 to 0x40), of which only the text and the key are read through an id.
    CRntString string;
    // The flag the entry was created with (StringPool_Insert's last argument, the string-id constructors'
    // `flag`): when set and there is text, the pool copies the text into heap_block's memory and the string refers to
    // the copy. The pool's empty entry has it set.
    bool copy_text;  // 0x40
    // How often the text was read (StrIdBase::Text).
    s32 reads;  // 0x44

    // The key, the string's 64-bit hash (the timeline and parasite lookups).
    u64 Key() const { return string.key; }
    // The bucket hash of the sets keyed by string ids: the key folded to one word (the pool's own set takes the
    // key's low word).
    u32 Hash() const { return static_cast<u32>(Key() ^ (Key() >> 32)); }
    // The whole string, for the calls that take the CRntString by reference.
    const CRntString& String() const { return string; }
};
static_assert(__builtin_offsetof(StringPoolEntry, string) == 0x10, "StringPoolEntry layout");
static_assert(__builtin_offsetof(StringPoolEntry, reads) == 0x44, "StringPoolEntry layout");
static_assert(__builtin_offsetof(StringPoolEntry, copy_text) == 0x40, "StringPoolEntry layout");
static_assert(sizeof(StringPoolEntry) == 0x48, "StringPoolEntry layout");

// A node of the pool's set (0x58 bytes): the entry's key, the entry, and the next node of its bucket.
// The name is inferred.
struct StringPoolNode {
    u64 key;
    StringPoolEntry entry;  // 0x8: what the ids of this string point at
    StringPoolNode* next;   // 0x50
};
static_assert(sizeof(StringPoolNode) == 0x58, "StringPoolNode layout");

// The pool's entries by key: a chained hash set (base/global/ChainedHashSet.h) followed by the block pool
// its nodes come from. Built with as many buckets as nodes (StringPool_Capacity, FilePathPool_Capacity).
// The name is inferred; the two functions' names are guesses.
using StringPoolSet = PooledChainedHashSet<StringPoolNode>;

// The pool. The names of the type and its members are inferred.
struct StringPool {
    // The global the pool is published in once it is built, and cleared when it is torn down.
    StringPool** published_in;
    // A byte the constructor clears and nothing reads; the name says just that (inferred). Its one access in
    // the binary is the constructor's store (fn_710007fe68, at 0x710007fe94): the pool's own functions (insert,
    // find, release, the destructor) do not touch it, and no load through either pool pointer's GOT slot
    // is followed by a byte read at +8.
    bool unused_flag;
    // The empty string, which every default id points at. The set holds a copy of it, under the key -1.
    StringPoolEntry empty;  // 0x10
    // Every entry, the copy of the empty one included, by key.
    StringPoolSet set;  // 0x58
};
static_assert(__builtin_offsetof(StringPool, empty) == 0x10, "StringPool layout");
static_assert(__builtin_offsetof(StringPool, set) == 0x58, "StringPool layout");
static_assert(sizeof(StringPool) == 0xe8, "StringPool layout");

}  // namespace base::global

// Sets the set up: gives its node pool room for `nodes` nodes (freeing the memory it had) and makes
// the pool the set's node allocator, then makes the bucket array `buckets` long (growing it, the new
// buckets empty, or just cutting the count).
// The name is a guess.
void StringPoolSet_Reserve(base::global::StringPoolSet* set, u32 buckets, u32 nodes);
// Tears the set down: frees every node, empties the buckets, releases the node pool's memory and
// frees the bucket array.
// The name is a guess.
void StringPoolSet_Destroy(base::global::StringPoolSet* set);
