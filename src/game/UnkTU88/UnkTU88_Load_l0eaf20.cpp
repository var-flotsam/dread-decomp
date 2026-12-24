// Unit 88 of tools/tu_map.py: the resource registry loads the resource a key names. The type's record
// gives the class to build and the load's flags; the new object is loaded and, when that works, put in
// the registry's path map and in its type's own path map. Names and layouts are placeholders.
#include "base/UnkCache.h"
#include "base/UnkResKey.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/ChainedHashSet.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU88.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::reflection::CType;

// A path id and the resource loaded from it, chained in its bucket.
struct UnkResPathNode {
    StringPoolEntry* path;
    base::core::CAsset* resource;
    UnkResPathNode* next;
};

struct UnkResPathMapView {
    void* field_0x0;
    u32 count;
    u32 modulus;
};

// A chained map of paths to resources (the registry's at +0x10, and each type node's at +0x8), laid out as
// base::global::ChainedHashSet.
struct UnkResLoadPathMap {
    UnkResPathMapView buckets;
    u8 pad_0x10[0x18];
    u32 first_bucket;  // 0x28
    UnkResPathNode* first_node;
    base::IAllocator* node_allocator;  // 0x38
    u32 node_flags;
    u32 node_count;
    u32 version;  // 0x48
};
static_assert(sizeof(UnkResLoadPathMap) == 0x50, "path map layout");

// A type's node: its name, its paths and the next node in the bucket.
struct UnkResLoadTypeNode {
    StringPoolEntry* type;
    UnkResLoadPathMap paths;  // 0x8
    UnkResLoadTypeNode* next;  // 0x58
};

// The registry's type map, with its node pool.
using UnkResLoadTypeMap = base::global::PooledChainedHashSet<UnkResLoadTypeNode>;

// An iterator into the type map.
struct UnkResLoadTypeIter {
    UnkResLoadTypeNode* node;
    UnkResLoadTypeNode* previous;
    UnkResLoadTypeMap* map;
    u32 bucket;
    u32 version;
};

// The record a type is registered with (0x90 bytes).
struct UnkResLoadDesc {
    u8 pad_0x0[0x48];
    const CType* type;  // 0x48, the class of what is loaded
    u32 flags;  // 0x50
    void* field_0x58;
    u8 pad_0x60[0x30];
};
static_assert(sizeof(UnkResLoadDesc) == 0x90, "record layout");

struct UnkResLoadRegistry {
    u8 pad_0x0[0x10];
    UnkResLoadPathMap paths;  // 0x10
    UnkResLoadTypeMap types;  // 0x60
    UnkResLoadDesc* descs;  // 0xf0
    base::global::CStrId* names;  // 0xf8
    u32 desc_count;  // 0x100
    u8 pad_0x104[0x14];
    u8 field_0x118[0x30];
};
static_assert(__builtin_offsetof(UnkResLoadRegistry, field_0x118) == 0x118, "registry layout");

struct UnkSetNode_b257j;
struct UnkNamedSet_b257j;
UnkSetNode_b257j** fn_71000ec52c(UnkNamedSet_b257j* set, u32 index);
UnkResLoadTypeIter fn_71000eb300(UnkResLoadTypeMap* map, const UnkResKey* key, const void* tag, u32&& flags);
__attribute__((visibility("hidden"))) extern const char g_unk_71016478c8[];

static inline u32 IdHash(const StringPoolEntry* data) {
    const StringPoolEntry* s = static_cast<const StringPoolEntry*>(data);
    return s->Hash();
}

// The bucket of `key`'s path, or ~0 while the map has none.
inline u32 PathBucketOf(const UnkResLoadPathMap* map, const UnkResKey* key) {
    if (map->buckets.count)
        return IdHash(key->path.data) % map->buckets.modulus;
    return ~0u;
}

// Links a node for `key`'s path and `resource` into `map`.
inline void AddPath(UnkResLoadPathMap* map, const UnkResKey* key, base::core::CAsset* resource) {
    ++map->version;
    UnkResPathNode* node =
        static_cast<UnkResPathNode*>(map->node_allocator->Allocate(sizeof(UnkResPathNode), 8, map->node_flags));
    if (node) {
        StringPoolEntry* path = key->path.data;
        node->path = path;
        if (&g_file_path_pool->empty != path)
            ++path->ref_count;
        node->resource = resource;
        node->next = nullptr;
    }
    u32 i = PathBucketOf(map, key);
    u32 first = map->first_bucket;
    map->first_bucket = i < first ? i : first;
    if (i <= first)
        map->first_node = node;
    UnkResPathNode** bucket = fn_71000ec350(&map->buckets, i);
    node->next = *bucket;
    *bucket = node;
    ++map->node_count;
}

// The record of `key`'s type, or the slot past the last one.
static inline UnkResLoadDesc* FindDesc(UnkResLoadRegistry* self, const UnkResKey* key) {
    for (u64 i = 0; i < self->desc_count; ++i)
        if (self->names[i].data == key->type.data)
            return &self->descs[i];
    return &self->descs[self->desc_count];
}

// The index of `key`'s type's record, or the count.
static inline u64 FindDescIndex(UnkResLoadRegistry* self, const UnkResKey* key) {
    u64 i = 0;
    for (; i < self->desc_count; ++i)
        if (self->names[i].data == key->type.data)
            break;
    return i;
}

// Puts what the record of `key`'s type says of its loads into the request, when the type has one: `flags` unless
// they are 1, and `arg` when there is one, stand for the record's.
static inline void FillRequest(UnkResLoadRegistry* self, const UnkResKey* key, u32 flags, void* arg,
                               base::UnkLoadRequest* request) {
    UnkResLoadDesc* desc = FindDesc(self, key);
    if (desc != &self->descs[self->desc_count]) {
        if (flags == 1)
            flags = desc->flags;
        if (!arg)
            arg = desc->field_0x58;
        request->field_0x8 = reinterpret_cast<u64>(self->field_0x118);
        request->field_0x10 = flags;
        request->field_0x18 = arg;
    }
}

base::core::CAsset* fn_71000eaf20(UnkResRegistry* registry, const UnkResKey* key, u32 flag, void* a) {
    UnkResLoadRegistry* self = reinterpret_cast<UnkResLoadRegistry*>(registry);
    if (key->type.data == &g_string_pool->empty || key->path.data == &g_file_path_pool->empty)
        return nullptr;

    base::UnkLoadRequest request;
    request.vtable = g_unk_7101a19610 + 0x10;
    request.field_0x8 = 0;
    request.field_0x10 = 2;
    request.field_0x18 = nullptr;

    FillRequest(self, key, flag, a, &request);

    const CType* type = self->descs[FindDescIndex(self, key)].type;

    base::core::CAsset* resource = nullptr;
    if (fn_710009d50c(type, reinterpret_cast<const CType*>(fn_71000e8a5c())) && type->m_construct) {
        resource = static_cast<base::core::CAsset*>(GetDefaultAllocator()->Allocate(type->m_size, 8, request.field_0x10));
        if (resource) {
            reinterpret_cast<void (*)(void*)>(type->m_construct)(resource);
            if (fn_71000171a0(resource, reinterpret_cast<const char*>(key), &request)) {
                AddPath(&self->paths, key, resource);

                UnkResLoadTypeMap* types = &self->types;
                UnkResLoadTypeNode* node = nullptr;
                if (types->buckets.count) {
                    u32 h = IdHash(key->type.data) % types->buckets.capacity;
                    if (h < types->buckets.count) {
                        node = reinterpret_cast<UnkResLoadTypeNode*>(
                            *fn_71000ec52c(reinterpret_cast<UnkNamedSet_b257j*>(types), h));
                        StringPoolEntry* name = key->type.data;
                        while (node && node->type != name)
                            node = node->next;
                    }
                }
                if (!node)
                    node = fn_71000eb300(types, key, g_unk_71016478c8, 0xe).node;
                AddPath(&node->paths, key, resource);
                return resource;
            }
        }
    }
    fn_7100019fc0(resource, true);
    return nullptr;
}
