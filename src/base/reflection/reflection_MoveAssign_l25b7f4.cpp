// base::reflection's unit: the assignment of the 0xc8-byte value of the reflected fixed arrays. Every record
// of the other's id map is moved into this one's, then every node of the other's node map is moved into this
// one's. Names and layouts are placeholders.
#include <new>

#include "base/UnkCloneHelpers.h"
#include "base/UnkCollectionIter.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CRntDictionary;
using base::global::CRntSmallDictionary;
using base::global::CRntVector;
using base::global::CStrId;

void fn_7100262dd4(char*);

// A record of the id map: polymorphic, destroyed out of line.
struct UnkRecord_l25b7f4 {
    void** vtable;
    u8 pad_0x8[0x58];
    ~UnkRecord_l25b7f4() { fn_7100262dd4(reinterpret_cast<char*>(this)); }
};

struct UnkMapRecord_ovb0036;
void fn_7100262f74(UnkMapRecord_ovb0036* self, UnkMapRecord_ovb0036* other);  // move constructor

struct UnkIdVirtualRecordMap;
void fn_710025fdf4(UnkIdVirtualRecordMap* self, u32 capacity);  // Reserve

// A dictionary of vectors by string id; the inserts move the vector into the node.
using UnkVectorMap = CRntDictionary<CStrId, CRntVector<void*>>;
UnkVectorMap::TNode* fn_71002487ac(UnkVectorMap* self, const CStrId& key, CRntVector<void*>& value);

struct UnkNodeValueTag_l25b7f4;
// The node map's values as the iterator holds them: arrays of 0x40-byte polymorphic elements.
using UnkNodeValue_l25b7f4 = UnkClonePolyVec<UnkNodeValueTag_l25b7f4>;

struct UnkActorArrayMapIter_b49a1;
void fn_710023c550(UnkActorArrayMapIter_b49a1* it);  // re-points an iterator's `current` at its node

// An iterator over the node map's list, caching the node's (key, value).
struct UnkNodeIter_l25b7f4 {
    UnkVectorMap::TNode* node;
    base::UnkIterValue<UnkNodeValue_l25b7f4, CStrId> current;

    explicit UnkNodeIter_l25b7f4(UnkVectorMap::TNode* node) : node(node) { Sync(); }
    bool operator!=(const UnkNodeIter_l25b7f4& other) const { return node != other.node; }
    void Sync() { fn_710023c550(reinterpret_cast<UnkActorArrayMapIter_b49a1*>(this)); }
    void Next() {
        node = node->next;
        Sync();
    }
};

using UnkRecordMap_l25b7f4 = CRntSmallDictionary<CStrId, UnkRecord_l25b7f4>;
// Releases an id whose storage is about to go away, leaving the empty id.
static inline void ReleaseKey(CStrId& key) {
    if (base::global::StringPool* pool = g_string_pool) {
        base::global::StringPoolEntry* data = key.data;
        if (data && data != &pool->empty) {
            if (--data->ref_count == 0) {
                StringPool_Release(pool, data);
                pool = g_string_pool;
            }
        }
        key.data = &pool->empty;
    }
}

// The record map's iterator: the (key, record) pair it refers to, or owns a copy of.
struct UnkRecordIter_l25b7f4 {
    struct Value {
        CStrId key;
        UnkRecord_l25b7f4 element;
    };
    struct Ref {
        CStrId* key;
        UnkRecord_l25b7f4* element;
    };
    union {
        Value value;
        Ref ref;
    };
    s32 state;

    UnkRecordIter_l25b7f4(CStrId* k, UnkRecord_l25b7f4* e) {
        state = 2;
        ref.key = k;
        ref.element = e;
    }
    ~UnkRecordIter_l25b7f4() {
        if (state == 1) {
            value.element.~UnkRecord_l25b7f4();
            ReleaseKey(value.key);
        } else if (state != 2) {
            return;
        }
        state = 0;
    }
};

struct UnkReflValueC8_l25b7f4 {
    void* field_0x0;
    UnkRecordMap_l25b7f4 records;  // 0x8
    UnkVectorMap nodes;            // 0x30
};
static_assert(__builtin_offsetof(UnkReflValueC8_l25b7f4, nodes) == 0x30, "layout");

// Appends a key and the record moved out of `record`.
static inline void Add(UnkRecordMap_l25b7f4* map, const CStrId& key, UnkRecord_l25b7f4* record) {
    if (map->count == map->capacity)
        fn_710025fdf4(reinterpret_cast<UnkIdVirtualRecordMap*>(map), map->step + map->count);
    new (&map->keys[map->count]) CStrId(key);
    fn_7100262f74(reinterpret_cast<UnkMapRecord_ovb0036*>(&map->values[map->count]),
                  reinterpret_cast<UnkMapRecord_ovb0036*>(record));
    ++map->count;
}

char* fn_710025b7f4(char* self, char* other) {
    UnkReflValueC8_l25b7f4* to = reinterpret_cast<UnkReflValueC8_l25b7f4*>(self);
    UnkReflValueC8_l25b7f4* from = reinterpret_cast<UnkReflValueC8_l25b7f4*>(other);

    {
        UnkRecordIter_l25b7f4 it(from->records.keys, from->records.values);
        while (it.ref.key != &from->records.keys[from->records.count]) {
            const CStrId& key = it.state == 2 ? *it.ref.key : it.value.key;
            UnkRecord_l25b7f4* record = it.state == 2 ? it.ref.element : &it.value.element;
            Add(&to->records, key, record);
            ++it.ref.key;
            ++it.ref.element;
        }
    }

    for (UnkNodeIter_l25b7f4 it(from->nodes.first); it != UnkNodeIter_l25b7f4(nullptr); it.Next())
        fn_71002487ac(&to->nodes, it.current.Index(), reinterpret_cast<CRntVector<void*>&>(it.current.Element()));
    return self;
}
