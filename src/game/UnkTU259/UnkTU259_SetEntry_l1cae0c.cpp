// Unit 259: sets the entry of a string-id keyed map (at +0x3183628 of a large engine object) to a counted
// asset and its converted form (fn_71001b363c of the asset when none is given), adding the entry when the
// id is not in the map yet.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/core/CAsset.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkTU239.h"
#include "game/UnkTU259.h"
#include "types.h"

using base::core::CAsset;
using base::global::CStrId;

struct UnkAssetEntry_l1cae0c {
    CAsset* asset;
    void* converted;
};

struct UnkAssetMap_l1cae0c {
    UnkAssetEntry_l1cae0c* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;

    UnkAssetEntry_l1cae0c* End() { return &values[count]; }
    UnkAssetEntry_l1cae0c* Find(const CStrId& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return values + i;
        return values + count;
    }
};

// The graphics system, as this function reads it.
struct UnkAssetOwner_l1cae0c {
    u8 pad_0x0[0x3183628];
    UnkAssetMap_l1cae0c assets;
};

// The map's reserve, which names the map by its own record type.
struct UnkResRecord_l1d7e18;
using UnkResRecordArrays_l1d7e18 = base::global::CRntSmallDictionary<CStrId, UnkResRecord_l1d7e18>;
void fn_71001d7e18(UnkResRecordArrays_l1d7e18* self, u32 capacity);

void fn_71001cae0c(UnkAssetOwner_l1cae0c* self, const CStrId* key, CAsset* asset, void* converted) {
    UnkAssetMap_l1cae0c* map = &self->assets;
    UnkAssetEntry_l1cae0c* entry = map->Find(*key);
    if (entry == map->End()) {
        if (map->count == map->capacity)
            fn_71001d7e18(reinterpret_cast<UnkResRecordArrays_l1d7e18*>(map), map->count + map->step);
        new (&map->keys[map->count]) CStrId(*key);
        UnkAssetEntry_l1cae0c* slot = &map->values[map->count];
        slot->asset = nullptr;
        slot->converted = nullptr;
        map->count++;
        UnkAssetEntry_l1cae0c* last = &map->values[map->count] - 1;
        entry = map->count ? last : map->values;
    }
    if (entry->asset != asset) {
        if (asset)
            ++asset->ref_count;
        CAsset* old = entry->asset;
        if (old && --old->ref_count == 0)
            fn_710001737c(old);
        entry->asset = asset;
    }
    if (!converted)
        converted = fn_71001b363c(reinterpret_cast<UnkCountedObject259*>(asset));
    entry->converted = converted;
}
