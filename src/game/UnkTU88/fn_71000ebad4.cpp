// Unit 88 (tools/tu_map.py): the resource registry's destructor (its constructor and layout are in
// src/base/UnkResRegistry.cpp): its members are destroyed last to first: the pooled list, the table of asset
// paths (its base path, then its records, fn_7100017ce8), the dictionary of descriptions, the pooled type set and
// the first set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/BlockFreeList.h"
#include "base/UnkCloneHelpers.h"
#include "base/UnkResDesc.h"
#include "base/core/AssetPathTable.h"
#include "base/core/AssetTypePaths.h"
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "base/global/ChainedHashSet.h"
#include "game/UnkTU88.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::global::StringPool;

struct UnkSetNode_b257j;
struct UnkFirstSetNode_l0ebad4;

using UnkNamedSet_b257j = base::global::ChainedHashSet<UnkSetNode_b257j>;
void fn_71000ea16c(UnkNamedSet_b257j* self);

extern char g_unk_7101a1b918[];
extern char g_unk_7101a1b938[];

struct UnkResListTag_l0ebad4;
template <>
struct base::UnkPoolListTraits<UnkResListTag_l0ebad4> {
    static char* vtable() { return g_unk_7101a1b918; }
    static char* base_vtable() { return g_unk_7101a1b938; }
};

template <class V, class Destroy>
static inline void DestroyDictionary(base::global::CRntSmallDictionary<CStrId, V>* dict, Destroy destroy) {
    if (dict->keys && dict->count) {
        for (u64 i = 0; i < dict->count; ++i)
            dict->keys[i].Reset();
    }
    if (dict->values) {
        for (u32 i = 0; i < dict->count; ++i)
            destroy(&dict->values[i]);
    }
    dict->count = 0;
    if (dict->keys)
        dict->allocator->Free(dict->keys);
    if (dict->values)
        dict->allocator->Free(dict->values);
}

// Releases a path id, leaving it the pool's empty id.
static inline void ResetPath(CFilePathStrId* id) {
    if (StringPool* pool = g_file_path_pool) {
        if (id->data && id->data != &pool->empty) {
            --id->data->ref_count;
            if (id->data->ref_count == 0) {
                StringPool_Release(pool, id->data);
                pool = g_file_path_pool;
            }
        }
        id->data = &pool->empty;
    }
}

struct UnkResRegistry_l0ebad4 {
    char* vtable;
    char* vtable_0x8;
    base::global::ChainedHashSet<UnkFirstSetNode_l0ebad4> first;                         // 0x10
    base::global::PooledChainedHashSet<UnkSetNode_b257j> types;                          // 0x60
    base::global::CRntSmallDictionary<CStrId, UnkResDesc> descs;                       // 0xf0
    base::core::AssetPathTable paths;                                                  // 0x118
    base::UnkPoolList<UnkResListTag_l0ebad4, 8, 0x10> list;                            // 0x148
};
static_assert(__builtin_offsetof(UnkResRegistry_l0ebad4, paths) == 0x118, "layout");
static_assert(__builtin_offsetof(UnkResRegistry_l0ebad4, list) == 0x148, "layout");
static_assert(sizeof(UnkResRegistry_l0ebad4) == 0x1b8, "layout");

void fn_71000ebad4(UnkResRegistry_l0ebad4* self) {
    self->vtable = g_unk_7101a1b888 + 0x10;
    self->vtable_0x8 = g_unk_7101a1b888 + 0x60;
    self->list.~UnkPoolList();
    ResetPath(&self->paths.base_path);
    DestroyDictionary(&self->paths.types, fn_7100017ce8);
    DestroyDictionary(&self->descs, [](UnkResDesc* desc) { desc->~UnkResDesc(); });
    base::global::PooledChainedHashSet<UnkSetNode_b257j>* types = &self->types;
    types->nodes.ignore_frees = true;
    fn_71000ea16c(types);
    types->node_allocator = nullptr;
    types->nodes.~BlockPool();
    fn_71000ea16c(types);
    types->buckets.Free();
    fn_71000ea064(&self->first);
    self->first.buckets.Free();
}
