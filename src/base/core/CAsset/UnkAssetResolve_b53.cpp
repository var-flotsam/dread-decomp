// base::core::CAsset's unit (unit 24 of tools/tu_map.py): the resource a string id and a file-path id
// name, when both are set (fn_710002038c in the resource registry); an empty reference otherwise.
// This unit holds fn_710001737c, inlined here: a resource whose last reference goes is handed back to
// the registry (fn_7100020468).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdPathPair.h"
#include "base/animation/CBlendSpace1D.h"
#include "base/core/CAsset.h"
#include "game/MakeResourceFromRegistryFactory.h"
#include "game/UnkTU27.h"
#include "types.h"

// The resource registry (src/game_s7/fn_7100d92158.cpp registers its descriptors; reached through
// the GOT).
struct UnkRegistry_7100d92158;

// A counted reference to a resource, as the registry returns it (in memory); as base/UnkAssetResRef.h,
// with fn_710001737c inlined (same behaviour): this unit holds it.
struct UnkAssetResRef {
    base::core::CAsset* ptr;

    UnkAssetResRef() : ptr(nullptr) {}
    UnkAssetResRef& operator=(const UnkAssetResRef& other) {
        if (ptr != other.ptr) {
            base::core::CAsset* p = other.ptr;
            if (p)
                ++p->ref_count;
            base::core::CAsset* old = ptr;
            if (old && --old->ref_count == 0)
                fn_7100020468(g_unk_7101d4bbc0, old);
            ptr = p;
        }
        return *this;
    }
    ~UnkAssetResRef() {
        if (ptr && --ptr->ref_count == 0)
            fn_7100020468(g_unk_7101d4bbc0, ptr);
    }
};

UnkAssetResRef fn_7100017878(void* self, const base::core::AssetID* ids) {
    UnkAssetResRef res;
    if (ids->id.data != &g_string_pool->empty && ids->path.data != &g_file_path_pool->empty)
        res = MakeResourceFromRegistryFactory(g_unk_7101d4bbc0, ids, true, nullptr);
    return res;
}
