// Unit 426: asks the resource manager whether the entry `second` of the asset named `first` names a path
// the game manager accepts (fn_7100dff1a8 returns 0 for it).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
struct UnkKeyedArray_l2f70b0 {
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
    UnkKeyedArray_l2f70b0<UnkAssetEntry_l2f70b0*> entries;  // 0x78
};
static_assert(__builtin_offsetof(UnkEntryAsset_l2f70b0, entries) == 0x78, "layout");

// The manager as this function sees it: its assets by name at 0x68.
struct UnkResourceManager_l2f70b0 {
    u8 pad_0x0[0x68];
    UnkKeyedArray_l2f70b0<UnkEntryAsset_l2f70b0*> assets;  // 0x68
};

CFilePathStrId fn_71002ec304(UnkEntryAsset_l2f70b0* asset, const CStrId& entry_id);

// Whether the game manager accepts the path (an empty path never is).
inline u32 IsAccepted(const CFilePathStrId& path) {
    if (path.data == &g_file_path_pool->empty)
        return 0;
    UnkGameManager* game = g_unk_7101d47310;
    ++path.data->reads;
    return fn_7100dff1a8(game, reinterpret_cast<const base::UnkNamedEntry*>(&path.data->string), true, false) == 0;
}

bool fn_71002f70b0(UnkResourceManager* manager, const CStrId* first, const CStrId* second) {
    auto* self = reinterpret_cast<UnkResourceManager_l2f70b0*>(manager);
    if (first->data == &g_string_pool->empty)
        return false;
    UnkEntryAsset_l2f70b0** found = self->assets.Find(*first);
    if (found == self->assets.End())
        return false;
    UnkEntryAsset_l2f70b0* asset = *found;
    if (!asset)
        return false;
    ++asset->ref_count;
    bool result = false;
    UnkAssetEntry_l2f70b0** entry = asset->entries.Find(*second);
    if (entry != asset->entries.End() && (*entry)->count >= 1) {
        u32 accepted;
        {
            const CFilePathStrId path = fn_71002ec304(asset, *second);
            accepted = IsAccepted(path);
        }
        result = accepted != 0;
    }
    if (--asset->ref_count == 0)
        fn_710001737c(asset);
    return result;
}
