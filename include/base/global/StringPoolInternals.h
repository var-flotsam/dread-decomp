#pragma once

// What the string pool's own functions (src/base/global/) share besides the pool's layout
// (base/global/StringPool.h): an iterator over its set, the set's bucket address and erase, the
// borrowed-string functions and the heap the pool's copies of strings come from. These functions
// still reach the set and its nodes by offset: the set's bucket count is at +0x8, its hash modulus
// at +0xc, the first non-empty bucket at +0x28, the first node at +0x30, the node allocator at
// +0x38 with its flags at +0x40, the node count at +0x44 and the modification count at +0x48
// (StringPoolSet); a node is the key (+0), its StringPoolEntry (+0x8) and the next node (+0x50)
// (StringPoolNode). Layouts and names here are placeholders inferred from the code.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/CRntString.h"
#include "base/global/StringPool.h"
#include "types.h"

namespace base::global {

// The set, a bucket index (-1 when out of range) and the set's modification count.
struct UnkPoolBucketRef {
    char* set;
    u32 bucket;
    u32 version;

    UnkPoolBucketRef(char* set, u32 bucket)
        : set(set), bucket(bucket), version(*reinterpret_cast<u32*>(set + 0x48)) {}
};

// Where a lookup in the set ended: the node found (or null) and the node before it.
struct UnkPoolIter {
    char* node;
    char* prev;
    UnkPoolBucketRef ref;

    UnkPoolIter(char* node, char* prev, char* set, u32 bucket) : node(node), prev(prev), ref(set, bucket) {}
};

}  // namespace base::global

// The address of a bucket.
base::global::StringPoolNode** fn_7100080824(base::global::CRntVector<base::global::StringPoolNode*>* buckets,
                                             u32 bucket);
bool StringBuffer_Differs(char* buffer, const char* str);  // the buffer differs from str
void fn_710007ecb4(char* buffer, const char* str, u32 length, s64 key);  // buffer constructor
// The buffer's destructor is fn_710007ecd4 (base/global/CRntString.h): the buffer is a CRntString.
void StringBuffer_Assign(char* buffer, const char* str, u32 length, s64 key);   // buffer assign
void fn_7100080a00(char* set, base::global::UnkPoolIter* it);             // erase
char* StringHeap_Alloc(void* heap, u32 size);    // allocate; the block's first field is the memory
void StringHeap_Free(void* heap, char* block);  // free

extern void* g_unk_7101d58d40;  // the heap the string copies come from (reached through the GOT)
