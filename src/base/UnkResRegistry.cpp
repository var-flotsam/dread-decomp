// base::res's type registry: the object g_unk_7101d472f8 points at (0x1b8 bytes, created by
// fn_71000ea018 before the render resource types are registered), its constructor, the record a
// resource type is described by (UnkResDesc, base/UnkResDesc.h: built by fn_71000e9a7c, copied by
// fn_71000ec89c) and the growth of the registry's two parallel
// arrays of records and type names (fn_71000ec708).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/BlockFreeList.h"
#include "base/UnkCloneHelpers.h"
#include "base/UnkResDesc.h"
#include "base/UnkResKey.h"
#include "base/UnkResPathVec.h"
#include "base/core/AssetPathTable.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/file/UnkFileCacheSet.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/ChainedHashSet.h"
#include "game/UnkResPathMapView.h"
#include "game/UnkTU27.h"
#include "game/UnkTU88.h"
#include "types.h"

using base::IAllocator;
using base::global::CRntVector;
using base::global::CFilePathStrId;
using base::global::CStrId;
using base::global::StringPool;

// The record's list of file-path ids (base/UnkResPathVec.h): its copy reserves the source's
// capacity (fn_7100018450) and appends the ids one by one.
inline UnkResPathVec::UnkResPathVec(const UnkResPathVec& other)
    : CRntVector(SettingsOf(), other) {
    fn_7100018450(this, other.capacity);
    for (const CFilePathStrId* p = other.data, *end = other.data + other.count; p != end; ++p) {
        u32 n = count;
        u32 new_capacity = capacity;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        fn_7100018450(this, new_capacity);
        new (&data[count]) CFilePathStrId(*p);
        ++count;
    }
}

// Clang 9, the matching compiler, ignores the asm label on the record's constructor and emits its
// mangled symbol, so this alias gives the definition the address's name; a newer Clang (the
// port's) names the definition by its label.
#if defined(__clang__) && __clang_major__ <= 9
void fn_71000e9a7c(UnkResDesc*, const UnkResType*, UnkResFactory*)
    __attribute__((alias("_ZN10UnkResDescC1EPK10UnkResTypeP13UnkResFactory")));
#endif

// The registry's records and their type names: two parallel arrays sharing a count, a capacity
// and a growth step (embedded at +0xf0).
using UnkResDescArrays = base::global::CRntSmallDictionary<CStrId, UnkResDesc>;

// The registry's hash set of entries (base/global/ChainedHashSet.h) with its node pool; fn_71000ec184
// sets it up.
struct UnkResSetNode;
using UnkResSet = base::global::PooledChainedHashSet<UnkResSetNode>;

struct UnkResRegistry {
    char* vtable;
    char* vtable_0x8;                // a second base's: records keep a pointer to it
    u8 field_0x10[0x50];             // built by fn_71000e9d60
    UnkResSet set;                   // 0x60
    UnkResDescArrays descs;          // 0xf0
    base::core::AssetPathTable paths;  // 0x118: the search rules of each registered type
    u8 field_0x148[0x70];            // a pooled list (fn_71000e9f00)
};
static_assert(sizeof(UnkResRegistry) == 0x1b8, "");

UnkResDesc::UnkResDesc(const UnkResType* type, UnkResFactory* factory)
    : UnkResDescHead(type, g_unk_7101d472f8 ? &g_unk_7101d472f8->vtable_0x8 : nullptr),
      name(base::global::CStrId::Empty()),
      field_0x18(g_empty_file_path_id),
      field_0x20(),
      field_0x28(nullptr, reinterpret_cast<void (*)()>(fn_71000204c4)),
      field_0x38(nullptr, reinterpret_cast<void (*)()>(fn_71000204cc)),
      factory(factory),
      type(9),
      field_0x58(0),
      paths(0xf),
      field_0x88() {}

// The record's copy constructor, out of line.
__attribute__((noinline, flatten)) void fn_71000ec89c(UnkResDesc* self, const UnkResDesc* other) {
    new (self) UnkResDesc(*other);
}

// Grows both arrays to `new_capacity`: the records are copied and destroyed, the names moved.
void fn_71000ec708(UnkResDescArrays* self, u32 new_capacity) {
    if (self->capacity < new_capacity) {
        UnkResDesc* descs =
            static_cast<UnkResDesc*>(self->allocator->Allocate((u64)new_capacity * sizeof(UnkResDesc), 8, self->flags));
        CStrId* names = static_cast<CStrId*>(self->allocator->Allocate((u64)new_capacity * sizeof(CStrId), 8, self->flags));
        if (UnkResDesc* old = self->values) {
            UnkResDesc* dst = descs;
            for (u32 i = 0; i < self->count; ++i, ++dst, ++old) {
                fn_71000ec89c(dst, old);
                old->~UnkResDesc();
            }
            self->allocator->Free(self->values);
        }
        if (CStrId* old = self->keys) {
            CStrId* dst = names;
            for (u32 i = 0; i < self->count; ++i, ++old, ++dst) {
                CStrId::MoveConstruct(dst, *old);
                old->Reset();
            }
            self->allocator->Free(self->keys);
        }
        self->values = descs;
        self->keys = names;
        self->capacity = new_capacity;
    }
}

// Sets the set up with `nodes` pooled nodes of 0x60 bytes and `buckets` buckets (the file cache set's
// set-up, base/file/UnkFileCacheSet.h, with the same layout).
void fn_71000ec184(UnkResSet* set, u32 buckets, u32 nodes) {
    UnkFileCacheSetSetUp<0x60>(reinterpret_cast<UnkFileCacheSet*>(set), buckets, nodes);
}

void fn_71000e9d60(void* self, u32 a, u32 flags);
void fn_71000e9f00(void* list, u32 n, u32, u32 flags, IAllocator* allocator);

// The registry's constructor.
void fn_71000e9c78(UnkResRegistry* self) {
    self->vtable = g_unk_7101a1b888 + 0x10;
    self->vtable_0x8 = g_unk_7101a1b888 + 0x60;
    fn_71000e9d60(self->field_0x10, 300, 0xe);
    UnkResSet* set = &self->set;
    new (&set->buckets) CRntVector<UnkResSetNode*>(0xe);
    set->first_node = nullptr;
    set->first_bucket = -1;
    set->node_allocator = GetDefaultAllocator();
    set->node_flags = 0xe;
    set->node_count = 0;
    set->version = 1;
    new (&set->nodes) base::BlockPool();
    fn_71000ec184(set, 5, 0x14);
    self->descs.values = nullptr;
    self->descs.keys = nullptr;
    self->descs.count = 0;
    self->descs.capacity = 0;
    self->descs.step = 10;
    self->descs.flags = 0xe;
    self->descs.allocator = GetDefaultAllocator();
    fn_7100016b80(&self->paths);
    fn_71000e9f00(self->field_0x148, 10, 0, 0x13, nullptr);
}

// ---- fn_71000eac38: the resource already loaded under a key ----

using base::global::StringPoolEntry;

// A pooled id's data as the maps hash it.
struct UnkResIdHashView {
    u8 pad_0x0[0x30];
    u32 key_lo;
    u32 key_hi;
};

static inline u32 IdHash(const StringPoolEntry* data) {
    const UnkResIdHashView* v = reinterpret_cast<const UnkResIdHashView*>(data);
    return v->key_lo ^ v->key_hi;
}

struct UnkResPathNode {
    StringPoolEntry* path;
    base::core::CAsset* resource;
    UnkResPathNode* next;
};

struct UnkResTypeNode {
    StringPoolEntry* type;
    UnkResPathMapView paths;  // +0x8
    u8 pad_0x18[0x40];
    UnkResTypeNode* next;  // +0x58
};

struct UnkResPlainPathNode {
    StringPoolEntry* path;
    void* field_0x8;
    UnkResPlainPathNode* next;
};

struct UnkResRegistryFindView {
    u8 pad_0x0[0x10];
    UnkResPlainPathNode** path_buckets;  // +0x10
    u32 path_count;                      // +0x18
    u32 path_modulus;                    // +0x1c
    u8 pad_0x20[0x40];
    UnkResTypeNode** type_buckets;  // +0x60
    u32 type_count;                 // +0x68
    u32 type_modulus;               // +0x6c
};

// The resource already loaded under a key, counted, or null. The registry keeps, per type name, a chained map
// of paths to resources (+0x60); both levels hash an id by the two words of its key (+0x30 and +0x34). When the
// type is known but the path isn't, the path map at +0x10 is searched too, and its answer isn't used, as in the
// original.
UnkResRef fn_71000eac38(UnkResRegistry* registry, const UnkResKey* key) {
    UnkResRegistryFindView* self = reinterpret_cast<UnkResRegistryFindView*>(registry);
    if (self->type_count == 0)
        return UnkResRef();
    StringPoolEntry* type = key->type.data;
    u32 bucket = IdHash(type) % self->type_modulus;
    if (bucket >= self->type_count)
        return UnkResRef();
    UnkResTypeNode* node = self->type_buckets[bucket];
    for (; node; node = node->next)
        if (node->type == type)
            break;
    if (!node)
        return UnkResRef();
    if (node->paths.count != 0) {
        u32 b = IdHash(key->path.data) % node->paths.modulus;
        if (b < node->paths.count) {
            for (UnkResPathNode* p = *fn_71000ec350(&node->paths, b); p; p = p->next) {
                if (p->path == key->path.data) {
                    if (base::core::CAsset* res = p->resource) {
                        UnkResRef r;
                        ++res->ref_count;
                        r.ptr = res;
                        return r;
                    }
                    break;
                }
            }
        }
    }
    if (self->path_count != 0) {
        StringPoolEntry* path = key->path.data;
        u32 b = IdHash(path) % self->path_modulus;
        if (b < self->path_count) {
            UnkResPlainPathNode* p = self->path_buckets[b];
            while (p && p->path != path)
                p = p->next;
        }
    }
    return UnkResRef();
}

// ---- fn_71000ead80: the resource a key names ----

// The record of `key`'s type, or the slot past the last one: the names and the records walked
// together.
static inline UnkResDesc* FindDesc(UnkResRegistry* self, const UnkResKey* key) {
    UnkResDescArrays& d = self->descs;
    for (u64 i = 0; i < d.count; ++i)
        if (d.keys[i].data == key->type.data)
            return &d.values[i];
    return &d.values[d.count];
}

// The index of `key`'s type's record, or the count.
static inline u64 FindDescIndex(UnkResRegistry* self, const UnkResKey* key) {
    UnkResDescArrays& d = self->descs;
    u64 i = 0;
    for (; i < d.count; ++i)
        if (d.keys[i].data == key->type.data)
            break;
    return i;
}

// The resource `key` names: the loaded one, else a newly loaded one, else (when the type's record
// names another key) that key's resource.
UnkResRef fn_71000ead80(UnkResRegistry* self, const UnkResKey* key, u32 flag, void* a) {
    UnkResRef result = fn_71000eac38(self, key);
    if (!result.ptr) {
        if (base::core::CAsset* res = fn_71000eaf20(self, key, flag, a)) {
            ++res->ref_count;
            result.ptr = res;
        } else {
            UnkResDesc* desc = FindDesc(self, key);
            if (desc->name.data != &g_string_pool->empty && desc->field_0x18.data != &g_file_path_pool->empty) {
                desc = &self->descs.values[FindDescIndex(self, key)];
                if (desc->name.data != key->type.data || desc->field_0x18.data != key->path.data) {
                    // The other key's resource, copied into the result and released as the temporary.
                    UnkResRef other = fn_71000ead80(self, reinterpret_cast<const UnkResKey*>(&desc->name), flag, a);
                    result = other;
                }
            }
        }
    }
    return result;
}
