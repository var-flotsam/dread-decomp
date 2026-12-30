// Unit 2604: CEnvironmentSoundData's move constructor, as the dictionary of environment sound data constructs
// its values with it: every member is default-constructed, the ids are moved, and each sound of the other's
// map is added to this one (its key copied, the sound moved). Names past the class's are placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkEnvironmentSoundData_7100f8e688.h"
#include "game/UnkRenderPassSlots.h"
#include "game/UnkSSound_7100f91fe4.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntDictionary;
using base::global::CRntVector;
using base::global::CStrId;
using base::global::StringPoolEntry;
using base::global::StringPool;

static inline void InitEmptyStrId(CStrId* id) {
    id->data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    id->data = &g_string_pool->empty;
}

// A move of an id into one that is released first; the moved-from id gets the empty id of the pool as it
// was read for the release (not read again).
template <class Id>
static inline void TakeId(Id* dst, Id* src, StringPool* const& pool_global) {
    StringPool* pool = pool_global;
    if (pool) {
        if (dst->data && dst->data != &pool->empty) {
            --dst->data->ref_count;
            if (dst->data->ref_count == 0) {
                StringPool_Release(pool, dst->data);
                pool = pool_global;
            }
        }
        dst->data = &pool->empty;
    }
    dst->data = src->data;
    src->data = &pool->empty;
}

// The map's constructor: allocation flags 0xe and 11 empty buckets.
static void InitSoundMap(CRntDictionary<CStrId, UnkSSound_7100f91fe4>* map) {
    map->allocator = GetDefaultAllocator();
    map->flags = 0xe;
    map->count = 0;
    new (&map->buckets) CRntVector<CRntDictionary<CStrId, UnkSSound_7100f91fe4>::TNode*>(0xe);
    map->last = nullptr;
    map->first = nullptr;
    UnkResizeSlots(reinterpret_cast<CRntVector<void*>&>(map->buckets), 11);
}

struct UnkTU2604SoundData;

void fn_7100f8e1ac(UnkTU2604SoundData* to, UnkTU2604SoundData* from) {
    auto* self = reinterpret_cast<UnkEnvironmentSoundData_7100f8e688<UnkSSound_7100f91fe4>*>(to);
    auto* other = reinterpret_cast<UnkEnvironmentSoundData_7100f8e688<UnkSSound_7100f91fe4>*>(from);
    InitEmptyStrId(&self->field_0x0);
    new (&self->field_0x8) CFilePathStrId();
    InitEmptyStrId(&self->field_0x10);
    InitSoundMap(&self->dictionary);
    self->field_0x0.ReleaseAndTake(other->field_0x0);
    TakeId(&self->field_0x8, &other->field_0x8, g_file_path_pool);
    TakeId(&self->field_0x10, &other->field_0x10, g_string_pool);
    self->field_0x18 = other->field_0x18;
    for (CRntDictionary<CStrId, UnkSSound_7100f91fe4>::TNode* node = other->dictionary.first; node; node = node->next)
        self->dictionary.Insert(node->key, static_cast<UnkSSound_7100f91fe4&&>(node->value));
}
