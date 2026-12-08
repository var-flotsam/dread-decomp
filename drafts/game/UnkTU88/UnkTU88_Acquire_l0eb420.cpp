// Resource registry (unit 88): the resource a key names, counted. A loaded one is handed the type
// record's load request (fn_7100017390) first; otherwise the resource is loaded (fn_71000eaf20).
// Names and layouts are placeholders.
#include "base/UnkCache.h"
#include "base/UnkResKey.h"
#include "base/core/CAsset.h"
#include "base/global/ChainedHashSet.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkSetNode_b257j;
using UnkNamedSet_b257j = base::global::ChainedHashSet<UnkSetNode_b257j>;

// The bucket head of the registry's type set.
UnkSetNode_b257j** fn_71000ec52c(UnkNamedSet_b257j* set, u32 index);

struct UnkResPathMapView;
struct UnkResPathNode;
// The bucket head of a path map.
UnkResPathNode** fn_71000ec350(UnkResPathMapView* map, u32 bucket);

base::core::CAsset* fn_71000eaf20(UnkResRegistry* self, const UnkResKey* key, u8 flag, void* a);

namespace {

// A pooled id's data as the maps hash it.
struct IdHashView {
    u8 pad_0x0[0x30];
    u32 key_lo;
    u32 key_hi;
};

inline u32 IdHash(const StringPoolEntry* data) {
    const IdHashView* v = reinterpret_cast<const IdHashView*>(data);
    return v->key_lo ^ v->key_hi;
}

struct PathNode {
    StringPoolEntry* path;
    base::core::CAsset* resource;
    PathNode* next;
};

struct PathMap {
    void* buckets;
    u32 count;
    u32 modulus;
};

struct TypeNode {
    StringPoolEntry* type;
    PathMap paths;  // +0x8
    u8 pad_0x18[0x40];
    TypeNode* next;  // +0x58
};

// A type's record (0x90 bytes).
struct Desc {
    u8 pad_0x0[0x50];
    u32 load_mode;  // +0x50
    u8 pad_0x54[0x4];
    void* load_arg;  // +0x58
    u8 pad_0x60[0x30];
};
static_assert(sizeof(Desc) == 0x90, "record size");

struct RegistryView {
    u8 pad_0x0[0x60];
    u8 types[0x8];    // +0x60, a chained hash set of TypeNode
    u32 type_count;   // +0x68
    u32 type_modulus; // +0x6c
    u8 pad_0x70[0x80];
    Desc* descs;                 // +0xf0
    base::global::CStrId* names; // +0xf8
    u32 desc_count;              // +0x100
    u8 pad_0x104[0x14];
    u8 field_0x118[0x30];
};
static_assert(__builtin_offsetof(RegistryView, descs) == 0xf0, "registry layout");
static_assert(__builtin_offsetof(RegistryView, field_0x118) == 0x118, "registry layout");

inline TypeNode* FindType(RegistryView* self, const UnkResKey* key) {
    if (self->type_count == 0)
        return nullptr;
    u32 bucket = IdHash(key->type.data) % self->type_modulus;
    if (bucket >= self->type_count)
        return nullptr;
    TypeNode* node = reinterpret_cast<TypeNode*>(
        *fn_71000ec52c(reinterpret_cast<UnkNamedSet_b257j*>(self->types), bucket));
    for (; node; node = node->next)
        if (node->type == key->type.data)
            return node;
    return nullptr;
}

inline base::core::CAsset* FindPath(TypeNode* node, const UnkResKey* key) {
    if (node->paths.count == 0)
        return nullptr;
    u32 bucket = IdHash(key->path.data) % node->paths.modulus;
    if (bucket >= node->paths.count)
        return nullptr;
    PathNode* p = reinterpret_cast<PathNode*>(
        *fn_71000ec350(reinterpret_cast<UnkResPathMapView*>(&node->paths), bucket));
    for (; p; p = p->next)
        if (p->path == key->path.data)
            return p->resource;
    return nullptr;
}

inline Desc* FindDesc(RegistryView* self, const UnkResKey* key) {
    u64 i = 0;
    for (; i < self->desc_count; ++i)
        if (self->names[i].data == key->type.data)
            break;
    return &self->descs[i];
}

// A counted reference to `res` (empty when it is null).
inline UnkResRef Counted(base::core::CAsset* res) {
    UnkResRef result;
    if (res) {
        ++res->ref_count;
        result.ptr = res;
    }
    return result;
}

}  // namespace

UnkResRef fn_71000eb420(UnkResRegistry* registry, const UnkResKey* key, u32 mode, void* arg) {
    RegistryView* self = reinterpret_cast<RegistryView*>(registry);
    base::core::CAsset* res = nullptr;
    if (TypeNode* node = FindType(self, key)) {
        res = FindPath(node, key);
        base::UnkLoadRequest request;
        request.field_0x18 = nullptr;
        request.vtable = g_unk_7101a19610 + 0x10;
        request.field_0x8 = 0;
        request.field_0x10 = 2;
        Desc* desc = FindDesc(self, key);
        if (desc != &self->descs[self->desc_count]) {
            request.field_0x8 = reinterpret_cast<u64>(self->field_0x118);
            request.field_0x10 = mode == 1 ? desc->load_mode : mode;
            request.field_0x18 = arg ? arg : desc->load_arg;
        }
        if (res) {
            fn_7100017390(reinterpret_cast<UnkRefCounted_2f7324*>(res), &request);
            return Counted(res);
        }
    }
    return Counted(fn_71000eaf20(registry, key, mode, arg));
}
