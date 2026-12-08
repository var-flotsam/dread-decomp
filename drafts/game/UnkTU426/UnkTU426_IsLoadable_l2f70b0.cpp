// Unit 426 (tools/tu_map.py): asks the resource manager whether the entry `entry_id` of the asset named
// `asset_id` names a path the game manager accepts (fn_7100dff1a8 returns 0 for it).
// Names and layouts are placeholders.
#include "base/UnkNamedRegistry.h"
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU426.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

// An array of values with a parallel array of string-id keys.
template <class V>
struct UnkKeyedArray {
    V* values;
    CStrId* keys;
    u32 count;

    V* Find(const CStrId& key) {
        for (u32 i = 0; i < count; ++i) {
            if (keys[i] == key)
                return &values[i];
        }
        return &values[count];
    }
    V* End() { return &values[count]; }
};

// What an asset's entry holds: its use count first.
struct UnkAssetEntry_l2f70b0 {
    s32 count;
};

// An asset with keyed entries.
struct UnkEntryAsset_l2f70b0 : base::core::CAsset {
    u8 pad_0x58[0x20];
    UnkKeyedArray<UnkAssetEntry_l2f70b0*> entries;  // 0x78
};
static_assert(__builtin_offsetof(UnkEntryAsset_l2f70b0, entries) == 0x78, "layout");

// The manager as this function sees it: its assets by name at 0x68.
struct UnkResourceManager_l2f70b0 {
    u8 pad_0x0[0x68];
    UnkKeyedArray<UnkEntryAsset_l2f70b0*> assets;  // 0x68
};

CFilePathStrId fn_71002ec304(UnkEntryAsset_l2f70b0* asset, const CStrId& entry_id);

// Whether the game manager accepts the path (an empty path never is).
inline bool IsAccepted(const CFilePathStrId& path) {
    if (path.data == &g_file_path_pool->empty)
        return false;
    UnkGameManager* game = g_unk_7101d47310;
    ++path.data->reads;
    return fn_7100dff1a8(game, reinterpret_cast<const base::UnkNamedEntry*>(&path.data->string), true, false) == 0;
}

bool fn_71002f70b0(UnkResourceManager* manager, const CStrId& asset_id, const CStrId& entry_id) {
    auto* self = reinterpret_cast<UnkResourceManager_l2f70b0*>(manager);
    if (asset_id.data == &g_string_pool->empty)
        return false;
    UnkEntryAsset_l2f70b0** found = self->assets.Find(asset_id);
    if (found == self->assets.End())
        return false;
    UnkEntryAsset_l2f70b0* asset = *found;
    if (!asset)
        return false;
    ++asset->ref_count;
    bool result = false;
    UnkAssetEntry_l2f70b0** entry = asset->entries.Find(entry_id);
    if (entry != asset->entries.End() && (*entry)->count >= 1)
        result = IsAccepted(fn_71002ec304(asset, entry_id));
    if (--asset->ref_count == 0)
        fn_710001737c(asset);
    return result;
}
