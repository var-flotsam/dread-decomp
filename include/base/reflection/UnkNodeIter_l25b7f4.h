#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/UnkCollectionIter.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "game/UnkTU341.h"
#include "types.h"

// A dictionary of vectors by string id; fn_71002487ac moves the vector into the node.
using UnkVectorMap = base::global::CRntDictionary<base::global::CStrId, base::global::CRntVector<void*>>;
UnkVectorMap::TNode* fn_71002487ac(UnkVectorMap* self, const base::global::CStrId& key,
                                   base::global::CRntVector<void*>& value);

struct UnkNodeValueTag_l25b7f4;
// The dictionary's values as the iterator holds them: arrays of 0x40-byte polymorphic elements.
using UnkNodeValue_l25b7f4 = UnkClonePolyVec<UnkNodeValueTag_l25b7f4>;

struct UnkActorArrayMapIter_b49a1;

// An iterator over the dictionary's nodes, caching the node's (key, value).
struct UnkNodeIter_l25b7f4 {
    UnkVectorMap::TNode* node;
    base::UnkIterValue<UnkNodeValue_l25b7f4, base::global::CStrId> current;

    explicit UnkNodeIter_l25b7f4(UnkVectorMap::TNode* node) : node(node) { Sync(); }
    bool operator!=(const UnkNodeIter_l25b7f4& other) const { return node != other.node; }
    void Sync() { fn_710023c550(reinterpret_cast<UnkActorArrayMapIter_b49a1*>(this)); }
    void Next() {
        node = node->next;
        Sync();
    }
};
