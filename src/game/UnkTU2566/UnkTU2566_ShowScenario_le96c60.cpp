// UnkTU2566 (the minimap's unit): shows a scenario's map: empties the records, takes the scenario's map asset
// (from the maps loaded before, else loaded now, else, for the current scenario, a new empty one) and rebuilds
// everything drawn from it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../../game_aca57c/UnkBufferString.h"
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/ChainedHashSet.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2563.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU39.h"
#include "game/UnkTU426.h"
#include "types.h"

using base::core::CAsset;
using base::global::CFilePathStrId;
using base::global::CRntSmallDictionary;
using base::global::CRntVector;
using base::global::CStrId;

extern "C" void* memset(void*, int, unsigned long);

// A counted reference to an asset.
struct UnkAssetRef_le96c60 {
    CAsset* ptr;

    explicit UnkAssetRef_le96c60(CAsset* p = nullptr) : ptr(p) {
        if (p)
            ++p->ref_count;
    }
    UnkAssetRef_le96c60(const UnkAssetRef_le96c60& other) : ptr(nullptr) { *this = other; }
    UnkAssetRef_le96c60& operator=(const UnkAssetRef_le96c60& other) {
        CAsset* p = other.ptr;
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            CAsset* old = ptr;
            if (old && --old->ref_count == 0)
                fn_710001737c(old);
            ptr = p;
        }
        return *this;
    }
    ~UnkAssetRef_le96c60() {
        CAsset* p = ptr;
        if (p && --p->ref_count == 0)
            fn_710001737c(p);
    }
};

// A file-path id built from a string.
struct UnkMapPath_le96c60 : base::global::FilePathStrIdBase {
    explicit UnkMapPath_le96c60(const base::global::CRntString& text) { fn_710001a270(this, text, true); }
    ~UnkMapPath_le96c60() { Id().~CFilePathStrId(); }
    CFilePathStrId& Id() { return reinterpret_cast<CFilePathStrId&>(*this); }
};

// base::core::AssetID, built from its two ids.
struct UnkMapAssetID_le96c60 {
    CStrId id;
    CFilePathStrId path;

    UnkMapAssetID_le96c60(const CStrId& id_, const CFilePathStrId& path_) : id(id_), path(path_) {}
};

UnkBufferString<0x100, g_inline_string_256_allocator_vtable> fn_7100e8b980(const CStrId& scenario);  // the map's path
CAsset* fn_7100e3eb10(UnkMapAssetID_le96c60 id);  // a new CMinimapData
struct UnkCountedRef_b53;
using UnkNamedRefArrays_eb3e90 = CRntSmallDictionary<CStrId, UnkCountedRef_b53>;
void fn_7100eb3e90(UnkNamedRefArrays_eb3e90* self, u32 capacity);
void fn_7100eb3d9c(char* value);                  // a record's destructor
struct UnkMapGrid;
struct UnkMapSource_le789ec;
void fn_7100e789ec(UnkMapGrid* grid, const UnkMapSource_le789ec* source);  // sets the grid's cells up from the map's
struct UnkMinimapOwner_e;
void fn_7100e95480(UnkMinimapOwner_e* self);
struct UnkMinimap_le993a0;
void fn_7100e993a0(UnkMinimap_le993a0* self);
struct UnkMarkersOwner_996b4;
void fn_7100e996b4(UnkMarkersOwner_996b4* self);
struct UnkMinimapOwner_u;
void fn_7100e931b0(UnkMinimapOwner_u* self);
struct UnkMinimapManager_e9336c;
void fn_7100e9336c(UnkMinimapManager_e9336c* self);
struct UnkMinimapOwner_le98a38;
void fn_7100e98a38(UnkMinimapOwner_le98a38* self);
void fn_7100e91d68(UnkMinimapOwner* self);
void fn_7100e91f18(UnkMinimapManager_e9336c* self);
struct UnkMinimapManager_le93848;
void fn_7100e93848(UnkMinimapManager_le93848* self);
void fn_7100e93e04(UnkMinimapOwner* self);
struct UnkMapMenuController_ovb0203;
void fn_7100b3c9f4(UnkMapMenuController_ovb0203* self);

// A record of the pooled set: its value, then the next record of its bucket.
struct UnkMinimapRecord_le96c60 {
    char value[0x15f8];
    UnkMinimapRecord_le96c60* next;
};

struct UnkMinimapRecordSet_le96c60 : base::global::PooledChainedHashSet<UnkMinimapRecord_le96c60> {
    void Clear() {
        if (node_count) {
            const u32 n = buckets.count;
            for (u32 i = 0; i < n; ++i) {
                UnkMinimapRecord_le96c60* record = *reinterpret_cast<UnkMinimapRecord_le96c60**>(
                    fn_7100eb3814(reinterpret_cast<UnkRecordBuckets*>(this), i));
                while (record) {
                    UnkMinimapRecord_le96c60* next = record->next;
                    fn_7100eb3d9c(record->value);
                    node_allocator->Free(record);
                    ++version;
                    record = next;
                }
            }
            memset(buckets.data, 0, (u64)buckets.capacity * sizeof(void*));
            node_count = 0;
            first_node = nullptr;
            first_bucket = -1;
        }
    }
};

// The manager's cache of assets by their path.
struct UnkAssetNode_le96c60 {
    CFilePathStrId path;
    CAsset* asset;
    UnkAssetNode_le96c60* next;

    UnkAssetNode_le96c60(const CFilePathStrId& path_, CAsset* asset_) : path(path_), asset(asset_), next(nullptr) {}
};

// The maps shown so far, by scenario.
struct UnkMaps_le96c60 {
    UnkAssetRef_le96c60* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    UnkAssetRef_le96c60* Find(const CStrId& key) {
        for (u64 i = 0; i < count; ++i) {
            if (keys[i].data == key.data)
                return &values[i];
        }
        return &values[count];
    }
    UnkAssetRef_le96c60* Add(const CStrId& key, const UnkAssetRef_le96c60& map) {
        if (count == capacity)
            fn_7100eb3e90(reinterpret_cast<UnkNamedRefArrays_eb3e90*>(this), step + count);
        new (&keys[count]) CStrId(key);
        new (&values[count]) UnkAssetRef_le96c60(map);
        const u32 n = count + 1;
        count = n;
        return n == 0 ? values : &values[n] - 1;
    }
};

// A map's data: what the grid is built from.
struct UnkMapData_le96c60 {
    u8 pad_0x0[0x60];
    u8 cells[1];  // 0x60
};

// The map menu's entry: the GUI object it shows.
struct UnkMinimapEntry_le96c60 {
    u8 pad_0x0[0x10];
    UnkMapMenuController_ovb0203* object;  // 0x10
};

struct UnkMinimapTunable_le96c60 : UnkTunable {
    u8 pad_0x8[0x2b0 - 8];
    u32 field_0x2b0;
};

// This function's own view of the owner.
struct UnkMinimapOwner_le96c60 {
    virtual void vf_0x0();
    // The asset under the id, loaded if need be.
    virtual UnkAssetRef_le96c60 vf_0x8(const UnkMapAssetID_le96c60& id, u32 flags, void* request);

    // The cache of assets, a chained hash set (base/global/ChainedHashSet.h).
    UnkAssetNode_le96c60** buckets;  // 0x8
    u32 bucket_count;
    u32 modulus;
    u8 pad_0x18[0x18];
    u32 first_bucket;                  // 0x30
    UnkAssetNode_le96c60* first_node;  // 0x38
    base::IAllocator* node_allocator;
    u32 node_flags;  // 0x48
    u32 node_count;
    u32 version;  // 0x50
    u8 pad_0x54[0x59 - 0x54];
    bool changing_map;  // 0x59
    u8 pad_0x5a[0x68 - 0x5a];
    UnkAssetRef_le96c60 map;  // 0x68
    UnkMaps_le96c60 maps;     // 0x70
    u8 pad_0x98[0xbc - 0x98];
    u32 zoom;  // 0xbc
    u8 pad_0xc0[0x110 - 0xc0];
    CStrId area;                      // 0x110
    u8 grid[0xd63e40 - 0x118];        // 0x118
    u8 timer[0x100];                  // 0xd63e40
    UnkMinimapEntry_le96c60* entry;  // 0xd63f40
    u8 pad_0xd63f48[0xd641bb - 0xd63f48];
    bool field_0xd641bb;
    u8 pad_0xd641bc[0xd64210 - 0xd641bc];
    UnkMinimapRecordSet_le96c60 records;  // 0xd64210
    u8 pad_0xd642a0[0xf0];
    CRntVector<CStrId> field_0xd64390;
    u8 pad_0xd643b8[0xd64750 - 0xd643b8];
    u32 field_0xd64750;
};
static_assert(__builtin_offsetof(UnkMinimapOwner_le96c60, changing_map) == 0x59, "layout");
static_assert(__builtin_offsetof(UnkMinimapOwner_le96c60, map) == 0x68, "layout");
static_assert(__builtin_offsetof(UnkMinimapOwner_le96c60, area) == 0x110, "layout");
static_assert(__builtin_offsetof(UnkMinimapOwner_le96c60, entry) == 0xd63f40, "layout");
static_assert(__builtin_offsetof(UnkMinimapOwner_le96c60, records) == 0xd64210, "layout");
static_assert(__builtin_offsetof(UnkMinimapOwner_le96c60, field_0xd64390) == 0xd64390, "layout");
static_assert(__builtin_offsetof(UnkMinimapOwner_le96c60, field_0xd64750) == 0xd64750, "layout");

// The asset as map data, or an empty reference when it is of another class.
static inline UnkAssetRef_le96c60 AsMapData(const UnkAssetRef_le96c60& ref) {
    CAsset* asset = ref.ptr;
    if (asset && fn_710009d50c(asset->refl_GetDynamicClass(), fn_7100e31c70()))
        return UnkAssetRef_le96c60(asset);
    return UnkAssetRef_le96c60();
}

// Adds the asset to the manager's cache under its path.
static inline UnkAssetNode_le96c60* CacheAsset(UnkMinimapOwner_le96c60* self, const CFilePathStrId& path, CAsset* asset) {
    ++self->version;
    void* p = self->node_allocator->Allocate(sizeof(UnkAssetNode_le96c60), 8, self->node_flags);
    UnkAssetNode_le96c60* node = p ? new (p) UnkAssetNode_le96c60(path, asset) : nullptr;
    const u32 bucket = self->bucket_count ? path.Hash() % self->modulus : -1;
    const u32 first = self->first_bucket;
    self->first_bucket = bucket < first ? bucket : first;
    if (bucket <= first)
        self->first_node = node;
    UnkAssetNode_le96c60** slot = reinterpret_cast<UnkAssetNode_le96c60**>(fn_71002f7a2c(&self->buckets, bucket));
    node->next = *slot;
    *slot = node;
    ++self->node_count;
    return node;
}

void fn_7100e96c60(UnkMinimapOwner_le96c60* self, const CStrId* scenario) {
    self->changing_map = true;
    self->records.Clear();
    self->field_0xd64390.Clear();

    UnkMaps_le96c60& maps = self->maps;
    UnkAssetRef_le96c60* map = maps.Find(*scenario);
    if (map == &maps.values[maps.count]) {
        UnkMapPath_le96c60 path(*fn_7100e8b980(*scenario).Str());
        const UnkMapAssetID_le96c60 asset_id(reinterpret_cast<const CStrId&>(g_unk_71727c4670), path.Id());
        UnkAssetRef_le96c60 data = AsMapData(self->vf_0x8(asset_id, 12, nullptr));
        if (!data.ptr && *scenario == *fn_7100de9bf8(g_unk_7101d47310)) {
            const UnkAssetRef_le96c60 created(CacheAsset(self, asset_id.path, fn_7100e3eb10(asset_id))->asset);
            data = AsMapData(created);
        }
        map = maps.Add(*scenario, data);
    }

    self->area = *scenario;
    self->map = *map;
    if (self->map.ptr) {
        fn_7100e789ec(reinterpret_cast<UnkMapGrid*>(self->grid),
                      reinterpret_cast<const UnkMapSource_le789ec*>(
                          reinterpret_cast<UnkMapData_le96c60*>(self->map.ptr)->cells));
        fn_7100e95480(reinterpret_cast<UnkMinimapOwner_e*>(self));
    }
    fn_7100e98a38(reinterpret_cast<UnkMinimapOwner_le98a38*>(self));
    fn_7100e993a0(reinterpret_cast<UnkMinimap_le993a0*>(self));
    fn_7100e996b4(reinterpret_cast<UnkMarkersOwner_996b4*>(self));
    fn_7100e9748c(reinterpret_cast<UnkMinimapOwner_le9748c*>(self));
    fn_7100e90e6c(reinterpret_cast<UnkMinimapOwner*>(self));
    fn_7100e91d68(reinterpret_cast<UnkMinimapOwner*>(self));
    fn_7100e91f18(reinterpret_cast<UnkMinimapManager_e9336c*>(self));
    fn_7100e931b0(reinterpret_cast<UnkMinimapOwner_u*>(self));
    fn_7100e9336c(reinterpret_cast<UnkMinimapManager_e9336c*>(self));
    fn_7100e93848(reinterpret_cast<UnkMinimapManager_le93848*>(self));
    fn_7100e93e04(reinterpret_cast<UnkMinimapOwner*>(self));

    self->field_0xd641bb = true;
    self->field_0xd64750 = static_cast<const UnkMinimapTunable_le96c60&>(g_tunable_minimap_manager).field_0x2b0;
    if (fn_710002fb70(self->timer))
        self->zoom = self->field_0xd64750;
    if (self->entry && self->entry->object)
        fn_7100b3c9f4(self->entry->object);
    self->changing_map = false;
}
