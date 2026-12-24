#pragma once

// An intrusive chained hash set (0x50 bytes) of the string pool (base/global/StringPool.h), the file
// cache (base/file/UnkFileCacheSet.h), the resource registry (src/base/UnkResRegistry.cpp) and others:
// a bucket array of node chains (a key's bucket is a 32-bit hash of it modulo the array's capacity: the key's
// low word in the string pool, the string's folded hash in the sets keyed by string ids), the first
// non-empty bucket and its first node (where a walk starts), the nodes' allocator, the node count and
// a version that every change bumps (iterators keep a copy and stop once it moves). Most users follow it
// with a block pool the nodes come from (PooledChainedHashSet).
//
// The names are inferred from that use. Reflection's base::global::CRntPooledDictionary<K, V> is not
// this type: its one collection description (fn_7100ca5c84) gives it 0x88 bytes, its count at +0xc and
// a list walked in order from +0x40, where this set is 0x90 bytes with its count at +0x44.
//
// Names, layouts and comments in this file: (checked #1409)

#include "base/BlockPool.h"
#include "base/global/CRntVector.h"
#include "types.h"

namespace base::global {

// Node: the set's node type, whose last word is the next node of its bucket.
template <class Node>
struct ChainedHashSet {
    CRntVector<Node*> buckets;     // +0: `count` buckets in use; `capacity` (+0xc) is the hash modulus
    u32 first_bucket;              // +0x28: -1 when new or cleared, the bucket count once the last node is erased
    Node* first_node;              // +0x30: the first node of first_bucket
    IAllocator* node_allocator;  // +0x38
    u32 node_flags;                // +0x40: passed to node_allocator
    u32 node_count;                // +0x44
    u32 version;                   // +0x48: bumped by each insertion and removal
};
static_assert(sizeof(ChainedHashSet<void>) == 0x50, "ChainedHashSet layout");

// The set followed by the block pool its nodes come from; once set up, node_allocator points at `nodes`.
template <class Node>
struct PooledChainedHashSet : ChainedHashSet<Node> {
    BlockPool nodes;  // +0x50
};
static_assert(sizeof(PooledChainedHashSet<void>) == 0x90, "PooledChainedHashSet layout");

}  // namespace base::global
