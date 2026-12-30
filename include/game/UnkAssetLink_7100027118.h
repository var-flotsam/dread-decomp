#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkTU32.h"
#include "types.h"

// A base::core::CAssetLink (base/core/CAssetLink.h) with its ids as plain words: a string id, a file path and a
// base::core::CAsset, each counted. It is destroyed by fn_7100026f70. UnkAssetLink_7100027464
// (game/UnkAssetLink_7100027464.h) and UnkBreakableTileSlot (game/UnkBreakableTile.h) are other views.
struct UnkAssetLink_7100027118 {
    base::global::StringPoolEntry* id;
    base::global::StringPoolEntry* path;
    base::core::CAsset* field_0x10;

    UnkAssetLink_7100027118() {
        id = base::global::CStrId::Empty().data;
        if (&g_string_pool->empty != id)
            ++id->ref_count;
        path = g_empty_file_path_id.data;
        if (&g_file_path_pool->empty != path)
            ++path->ref_count;
        field_0x10 = nullptr;
    }
    UnkAssetLink_7100027118(const UnkAssetLink_7100027118& other) {
        id = other.id;
        if (&g_string_pool->empty != id)
            ++id->ref_count;
        path = other.path;
        if (&g_file_path_pool->empty != path)
            ++path->ref_count;
        field_0x10 = nullptr;
        if (base::core::CAsset* r = other.field_0x10) {
            ++r->ref_count;
            field_0x10 = r;
        }
    }
    ~UnkAssetLink_7100027118() { fn_7100026f70(reinterpret_cast<UnkIdPair*>(this)); }

    // Assigned by fn_7100027118, which copies `other`'s ids and takes a reference on its CAsset.
    UnkAssetLink_7100027118& operator=(UnkAssetLink_7100027118&& other) {
        fn_7100027118(reinterpret_cast<base::core::CAssetLink*>(this),
                      reinterpret_cast<base::core::CAssetLink*>(&other));
        return *this;
    }

    bool IsSet() const { return id != &g_string_pool->empty && path != &g_file_path_pool->empty; }
};
static_assert(sizeof(UnkAssetLink_7100027118) == 0x18, "UnkAssetLink_7100027118 layout");
