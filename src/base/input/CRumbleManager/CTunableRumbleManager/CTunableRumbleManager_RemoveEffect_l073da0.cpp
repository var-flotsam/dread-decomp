// The rumble manager's unit (tools/tu_map.py unit 51, base::input::CRumbleManager::CTunableRumbleManager):
// removes one effect from the manager, stopping it and dropping its rumble file if it plays, and returns it
// to the effect pool.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/core/CAsset.h"
#include "base/global/CRntVector.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/input/CRumbleManager/UnkRumbleEffect_l073f48.h"
#include "base/input/CRumbleManager/UnkRumbleManager_l073f48.h"
#include "game/UnkTU50.h"
#include "game/operator_new.h"
#include "types.h"
#include "game/UnkHandleTarget.h"
#include "base/UnkFileHashMap.h"
#include "game/UnkTU47.h"

using FileKey = base::UnkStrIdMemberOf<g_file_path_pool>;

// A loaded rumble file: its resource and its path (the cache's key).
struct UnkRumbleFile_l073f48 {
    base::core::CAsset* resource;
    u8 pad_0x8[0x10];
    FileKey path;  // +0x18
};

// Whether the cache holds a file under `key`.
static inline bool Contains(const UnkFileHashMap* m, const FileKey* key) {
    if (!m->field_0x18)
        return false;
    base::global::StringPoolEntry* k = key->data;
    u32 h = k->Hash();
    u32 i = h % m->bucket_count;
    UnkFileHashNode** slot = m->buckets + i;
    if (!slot)
        return false;
    for (UnkFileHashNode* n = *slot; n; n = n->chain) {
        if (n->key.data == k)
            return true;
    }
    return false;
}

// Whether the vector holds `value`.
template <class T>
static inline bool Has(const base::global::CRntVector<T>& v, T value) {
    for (u32 i = 0; i < v.count; ++i) {
        if (v.data[i] == value)
            return true;
    }
    return false;
}

bool fn_7100073da0(UnkRumbleManager* manager, UnkRumbleEffect_l073f48* effect) {
    UnkRumbleManager_l073f48* self = reinterpret_cast<UnkRumbleManager_l073f48*>(manager);
    if (!effect || !Has(self->effects, effect))
        return false;
    if (effect->playing) {
        UnkRumbleFile_l073f48* file = effect->file;
        if (Contains(&self->files, &file->path)) {
            base::core::CAsset* resource = file->resource;
            if (--resource->ref_count == 0) {
                fn_710001737c(resource);
                fn_71000741d4(&self->files, &file->path);
                GetDefaultAllocator()->Free(file);
            }
        }
        fn_7100070548(manager, effect);
        fn_7100071e9c(effect);
    }
    self->effects.Remove(effect);
    u32 index = BlockFreeList_IndexOf(reinterpret_cast<UnkVoicePool_b56*>(self->effect_blocks),
                                      reinterpret_cast<UnkSoundVoice2_b56*>(effect));
    ++fn_7100075b9c(self->slots, index)->field_0x8;
    BlockFreeList_Push(reinterpret_cast<UnkVoicePool_b56*>(self->effect_blocks),
                       reinterpret_cast<UnkSoundVoice2_b56*>(effect));
    ++self->field_0x21e0;
    return true;
}
