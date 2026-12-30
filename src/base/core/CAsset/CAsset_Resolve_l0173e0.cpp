// base::core::CAsset's unit (unit 24): the resource an asset id names. Its file path is used as it is when
// the file registry knows it; otherwise the path is looked up by string id in the resolver's own table and
// then in its fallback.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkRegistry.h"
#include "base/UnkStrIdPathPair.h"
#include "base/UnkStrPair.h"
#include "base/animation/CAnimationResource.h"
#include "base/animation/CBlendSpace1D.h"
#include "base/core/CAsset.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/MakeResourceFromRegistryFactory.h"
#include "game/UnkTU27.h"
#include "types.h"

using base::core::AssetID;
using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkRegistry_7100d92158;

// A counted reference to a resource, as the registry returns it; as base/UnkAssetResRef.h, with
// fn_710001737c inlined: this unit holds it.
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

// An asset's string id and file path, started from the id alone (laid out as base::core::AssetID).
struct UnkAssetKey_l0173e0 {
    CStrId id;
    CFilePathStrId path;

    UnkAssetKey_l0173e0(const CStrId& id_, const CFilePathStrId& path_) : id(id_), path(path_) {}
    UnkAssetKey_l0173e0& operator=(AssetID&& other) {
        id.ReleaseAndTake(other.id);
        path = static_cast<CFilePathStrId&&>(other.path);
        return *this;
    }
};

// The table of paths by string id (+0x18 in the resolver).
struct UnkPathTable_l0173e0 {
    u8 data[0x30];
};

struct UnkResKey;

// The path the table holds for the key's string id, or `fallback` when it has none.
AssetID fn_710001b870(UnkPathTable_l0173e0* table, const UnkResKey* key, const CFilePathStrId* fallback);

struct UnkAssetResolver_l0173e0 {
    u8 pad_0x0[0x18];
    UnkPathTable_l0173e0 table;             // 0x18
    UnkPathTable_l0173e0* fallback_table;   // 0x48
};
static_assert(__builtin_offsetof(UnkAssetResolver_l0173e0, fallback_table) == 0x48, "layout");

static inline UnkRegistry_0x70* FileRegistry_l0173e0() {
    if (!g_unk_7101d4b5a0) {
        UnkRegistry_0x70* p = static_cast<UnkRegistry_0x70*>(AllocateObject(0x70, 0x3f));
        fn_7100087388(p);
        g_unk_7101d4b5a0 = p;
    }
    return g_unk_7101d4b5a0;
}

// The resource a complete id names.
inline UnkAssetResRef LoadAsset_l0173e0(const AssetID* ids) {
    UnkAssetResRef res;
    res = MakeResourceFromRegistryFactory(g_unk_7101d4bbc0, ids, true, nullptr);
    return res;
}

UnkAssetResRef fn_71000173e0(UnkAssetResolver_l0173e0* self, const AssetID* key) {
    UnkAssetKey_l0173e0 ids(key->id, g_empty_file_path_id);
    UnkRegistry_0x70* registry = FileRegistry_l0173e0();
    bool known;
    {
        UnkStrPair_0x10 s;
        fn_710008d2ec(&s, &key->path);
        known = fn_7100087850(registry, &s);
        fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(&s));
    }
    if (known) {
        ids.path = key->path;
    } else {
        ids = fn_710001b870(&self->table, reinterpret_cast<const UnkResKey*>(key), &g_empty_file_path_id);
        if (!(ids.id.data != &g_string_pool->empty && ids.path.data != &g_file_path_pool->empty)) {
            if (self->fallback_table)
                ids = fn_710001b870(self->fallback_table, reinterpret_cast<const UnkResKey*>(key), &g_empty_file_path_id);
        }
    }
    if (ids.id.data != &g_string_pool->empty && ids.path.data != &g_file_path_pool->empty)
        return LoadAsset_l0173e0(reinterpret_cast<const AssetID*>(&ids));
    return UnkAssetResRef();
}
