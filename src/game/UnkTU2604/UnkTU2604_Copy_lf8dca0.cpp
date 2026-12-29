// Unit 2604: CEnvironmentSoundData's copy constructor, as the dictionary of environment sound data constructs
// its values with it: every member is default-constructed, then the ids and settings are assigned and each
// sound of the other's map is added to this one. Names past the class's are placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkRenderPassSlots.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntDictionary;
using base::global::CRntVector;
using base::global::CStrId;

struct UnkTU2604CopySound {  // CEnvironmentSoundData::SSound
    CStrId id;
    u64 field_0x8;
    u64 field_0x10;
    u32 field_0x18;

    UnkTU2604CopySound(const UnkTU2604CopySound& other) = default;
};

// The plain values after the ids; left unset by the constructor.
struct UnkTU2604CopySettings {
    u64 field_0x0;
    u64 field_0x8;
    u32 field_0x10;

    UnkTU2604CopySettings() {}
};

struct UnkTU2604CopySoundData {  // CEnvironmentSoundData
    CStrId name;
    CFilePathStrId path;  // 0x8
    CStrId field_0x10;
    UnkTU2604CopySettings settings;  // 0x18
    CRntDictionary<CStrId, UnkTU2604CopySound> sounds;    // 0x30
};
static_assert(__builtin_offsetof(UnkTU2604CopySoundData, sounds) == 0x30, "layout");

static inline void InitEmptyStrId(CStrId* id) {
    id->data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    id->data = &g_string_pool->empty;
}

// The map's constructor: allocation flags 0xe and 11 empty buckets.
static void InitSoundMap(CRntDictionary<CStrId, UnkTU2604CopySound>* map) {
    map->allocator = GetDefaultAllocator();
    map->flags = 0xe;
    map->count = 0;
    new (&map->buckets) CRntVector<CRntDictionary<CStrId, UnkTU2604CopySound>::TNode*>(0xe);
    map->last = nullptr;
    map->first = nullptr;
    UnkResizeSlots(reinterpret_cast<CRntVector<void*>&>(map->buckets), 11);
}

void fn_7100f8dca0(UnkTU2604CopySoundData* self, const UnkTU2604CopySoundData* other) {
    InitEmptyStrId(&self->name);
    new (&self->path) CFilePathStrId();
    InitEmptyStrId(&self->field_0x10);
    InitSoundMap(&self->sounds);
    self->name = other->name;
    self->path = other->path;
    self->field_0x10 = other->field_0x10;
    self->settings = other->settings;
    for (CRntDictionary<CStrId, UnkTU2604CopySound>::TNode* node = other->sounds.first; node; node = node->next)
        self->sounds.Insert(node->key, node->value);
}
