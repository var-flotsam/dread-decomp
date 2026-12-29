// base::reflection's unit: the assignment of the 0xc8-byte value of the reflected fixed arrays. Every record
// of the other's id map is moved into this one's, then every node of the other's node map is moved into this
// one's.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/UnkNodeIter_l25b7f4.h"
#include "base/reflection/UnkRecord_l25b7f4.h"
#include "base/reflection/UnkSmallDictionaryIter_l25b7f4.h"
#include "game/UnkTU341.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CRntVector;
using base::global::CStrId;

struct UnkMapRecord_ovb0036;

struct UnkIdVirtualRecordMap;
void fn_710025fdf4(UnkIdVirtualRecordMap* self, u32 capacity);  // Reserve

using UnkRecordMap_l25b7f4 = CRntSmallDictionary<CStrId, UnkRecord_l25b7f4>;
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
        UnkSmallDictionaryIter_l25b7f4 it(from->records.keys, from->records.values);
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
