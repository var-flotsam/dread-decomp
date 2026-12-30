// Unit 2604: CEnvironmentSoundData's move constructor, as the dictionary of environment sound data constructs
// its values with it: every member is default-constructed, the ids are moved, and each sound of the other's
// map is added to this one (its key copied, the sound moved). Names past the class's are placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkBlock_7100f8dca0.h"
#include "game/UnkRenderPassSlots.h"
#include "game/UnkSSound_7100f91fe4.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntDictionary;
using base::global::CRntVector;
using base::global::CStrId;
using base::global::StringPoolEntry;
using base::global::StringPool;

struct UnkTU2604SoundData {  // CEnvironmentSoundData
    CStrId name;
    CFilePathStrId path;  // 0x8
    CStrId field_0x10;
    UnkBlock_7100f8dca0 settings;  // 0x18: the plain values after the ids
    CRntDictionary<CStrId, UnkSSound_7100f91fe4> sounds;    // 0x30
};
static_assert(__builtin_offsetof(UnkTU2604SoundData, sounds) == 0x30, "layout");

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

void fn_7100f8e1ac(UnkTU2604SoundData* self, UnkTU2604SoundData* other) {
    InitEmptyStrId(&self->name);
    new (&self->path) CFilePathStrId();
    InitEmptyStrId(&self->field_0x10);
    InitSoundMap(&self->sounds);
    self->name.ReleaseAndTake(other->name);
    TakeId(&self->path, &other->path, g_file_path_pool);
    TakeId(&self->field_0x10, &other->field_0x10, g_string_pool);
    self->settings = other->settings;
    for (CRntDictionary<CStrId, UnkSSound_7100f91fe4>::TNode* node = other->sounds.first; node; node = node->next)
        self->sounds.Insert(node->key, static_cast<UnkSSound_7100f91fe4&&>(node->value));
}
