// Unit 88: resolves an asset id to a full one. A path the file registry already knows is kept; a path
// with a directory keeps only its id; a bare name is looked up in each search directory in turn.
// Names and layouts are placeholders.
#include "base/UnkRegistry.h"
#include "base/UnkStrIdPathPair.h"
#include "base/UnkStrPair.h"
#include "base/animation/CAnimationResource.h"
#include "base/core/AssetID.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::core::AssetID;
using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;

// A place assets are searched in; +0x28 is its default file path.
struct UnkAssetDir_l0ea448 {
    u8 pad_0x0[0x28];
    CFilePathStrId default_path;  // 0x28
};

struct UnkAssetDirNode_l0ea448 {
    UnkAssetDir_l0ea448* dir;
    UnkAssetDirNode_l0ea448* next;  // 0x8
};

struct UnkResolver_l0ea448 {
    u8 pad_0x0[0x118];
    UnkAssetDir_l0ea448 base_dir;       // 0x118
    u8 pad_0x148[0x10];
    UnkAssetDirNode_l0ea448* dirs;      // 0x158
};
static_assert(__builtin_offsetof(UnkResolver_l0ea448, dirs) == 0x158, "UnkResolver_l0ea448 layout");

AssetID fn_710001b870(UnkAssetDir_l0ea448* dir, const AssetID* asset, const CFilePathStrId* default_path);

// The string of an id, counting the read.
template <class Id>
inline const CRntString& IdString(const Id& id) {
    ++id.data->reads;
    return id.data->String();
}

// Moves an asset id into another: each id releases its old string, then takes the other's.
inline void TakeAsset(AssetID& to, AssetID&& from) {
    to.id.ReleaseAndTake(from.id);
    to.path = static_cast<CFilePathStrId&&>(from.path);
}

inline bool IsComplete(const AssetID& asset) {
    return asset.id.data != &g_string_pool->empty && asset.path.data != &g_file_path_pool->empty;
}

AssetID fn_71000ea448(UnkResolver_l0ea448* self, const AssetID* asset, UnkAssetDir_l0ea448* dir) {
    AssetID result;

    UnkRegistry_0x70* registry = g_unk_7101d4b5a0;
    if (!registry) {
        registry = static_cast<UnkRegistry_0x70*>(AllocateObject(0x70, 0x3f));
        fn_7100087388(registry);
        g_unk_7101d4b5a0 = registry;
    }
    bool known;
    {
        UnkStrPair_0x10 key;
        fn_710008d2ec(&key, &asset->path);
        known = fn_7100087850(registry, &key);
        fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(&key));
    }
    if (known) {
        TakeAsset(result, AssetID(*asset));
        return result;
    }

    AssetID name(*asset);
    if (CRntString_FindLastChar(&IdString(asset->path), '/', -1) >= 0) {
        CFilePathStrId no_path;
        CStrId id(asset->id);
        result.id.ReleaseAndTake(id);
        result.path = static_cast<CFilePathStrId&&>(no_path);
    } else {
        if (dir)
            TakeAsset(result, fn_710001b870(dir, &name, &g_empty_file_path_id));
        for (UnkAssetDirNode_l0ea448* node = self->dirs; !IsComplete(result); node = node->next) {
            if (!node) {
                TakeAsset(result,
                          fn_710001b870(&self->base_dir, &name, dir ? &dir->default_path : &g_empty_file_path_id));
                break;
            }
            TakeAsset(result, fn_710001b870(node->dir, &name, &g_empty_file_path_id));
        }
    }
    return result;
}
