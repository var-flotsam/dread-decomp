// Unit 2604: CEnvironmentSoundData's copy constructor, as the dictionary of environment sound data constructs
// its values with it: every member is default-constructed, then the ids and settings are assigned and each
// sound of the other's map is added to this one. Names past the class's are placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkEnvironmentSoundData_7100f8e688.h"
#include "game/UnkRenderPassSlots.h"
#include "game/UnkSSound_7100f91ec0.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntDictionary;
using base::global::CRntVector;
using base::global::CStrId;

static inline void InitEmptyStrId(CStrId* id) {
    id->data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    id->data = &g_string_pool->empty;
}

// The map's constructor: allocation flags 0xe and 11 empty buckets.
static void InitSoundMap(CRntDictionary<CStrId, UnkSSound_7100f91ec0>* map) {
    map->allocator = GetDefaultAllocator();
    map->flags = 0xe;
    map->count = 0;
    new (&map->buckets) CRntVector<CRntDictionary<CStrId, UnkSSound_7100f91ec0>::TNode*>(0xe);
    map->last = nullptr;
    map->first = nullptr;
    UnkResizeSlots(reinterpret_cast<CRntVector<void*>&>(map->buckets), 11);
}

struct UnkTU2604CopySoundData;

void fn_7100f8dca0(UnkTU2604CopySoundData* to, const UnkTU2604CopySoundData* from) {
    auto* self = reinterpret_cast<UnkEnvironmentSoundData_7100f8e688<UnkSSound_7100f91ec0>*>(to);
    auto* other = reinterpret_cast<const UnkEnvironmentSoundData_7100f8e688<UnkSSound_7100f91ec0>*>(from);
    InitEmptyStrId(&self->field_0x0);
    new (&self->field_0x8) CFilePathStrId();
    InitEmptyStrId(&self->field_0x10);
    InitSoundMap(&self->dictionary);
    self->field_0x0 = other->field_0x0;
    self->field_0x8 = other->field_0x8;
    self->field_0x10 = other->field_0x10;
    self->field_0x18 = other->field_0x18;
    for (CRntDictionary<CStrId, UnkSSound_7100f91ec0>::TNode* node = other->dictionary.first; node; node = node->next)
        self->dictionary.Insert(node->key, node->value);
}
