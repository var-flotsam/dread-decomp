// Unit 83 (base::reflection): the registry's pass over every registered type at start-up: each type is
// added to the registry's name set and to its parent's list of derived types (types without a parent are
// gathered, sorted and walked into the registry's list).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/file/UnkFileCacheSet.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::reflection::CType;

struct UnkVersionRegistry;
struct UnkTreeNode_ovb0173;

extern base::reflection::CType* g_unk_7101d5bdc0;  // the registry's list of types (linked through CType+0x88)

UnkFileCacheSetNode** fn_71000a5c1c(base::global::CRntVector<UnkFileCacheSetNode*>* self, u32 index);
void fn_710009ea28(CType* type);
// Sorts the root types (std::sort over [first, last); src/game_s7/fn_71000a5e00.cpp).
void fn_71000a5e00(CType** first, CType** last);
void fn_71000a5020(UnkTreeNode_ovb0173* node, base::global::CRntVector<UnkTreeNode_ovb0173*>* out);

// The registry as far as this pass uses it.
struct UnkTypeRegistry_l0a4b60 {
    char* vtable;
    UnkFileCacheSet names;
    CRntVector<UnkTreeNode_ovb0173*> roots;
};
static_assert(__builtin_offsetof(UnkTypeRegistry_l0a4b60, roots) == 0x98, "layout");

// A node of the name set: a type's name and the type.
struct UnkTypeNode_l0a4b60 {
    CStrId name;
    CType* type;
    UnkTypeNode_l0a4b60* next;

    UnkTypeNode_l0a4b60(const CStrId& name, CType* type) : name(name), type(type), next(nullptr) {}
};

// Adds `type` to the set under `name`, at the front of its bucket.
static inline void AddType(UnkFileCacheSet* set, const CStrId& name, CType* type) {
    ++set->version;
    UnkTypeNode_l0a4b60* node =
        static_cast<UnkTypeNode_l0a4b60*>(set->node_allocator->Allocate(sizeof(UnkTypeNode_l0a4b60), 8, set->node_flags));
    if (node)
        new (node) UnkTypeNode_l0a4b60(name, type);
    u32 index = set->buckets.count ? name.Hash() % set->buckets.capacity : (u32)-1;
    u32 first = (u32)set->first_bucket;
    set->first_bucket = index < first ? index : first;
    if (index <= first)
        set->first_node = reinterpret_cast<UnkFileCacheSetNode*>(node);
    UnkTypeNode_l0a4b60** slot = reinterpret_cast<UnkTypeNode_l0a4b60**>(fn_71000a5c1c(&set->buckets, index));
    node->next = *slot;
    *slot = node;
    ++set->node_count;
}

// Moves the array to one of `capacity` elements, freeing the old block.
static inline void Grow(CRntVector<CType*>& v, u32 capacity) {
    CType** grown = static_cast<CType**>(v.allocator->Allocate((u64)capacity * sizeof(CType*), 8, v.flags));
    if (void* old = v.data) {
        __builtin_memcpy(grown, old, (u64)v.count * sizeof(CType*));
        v.allocator->Free(old);
    }
    v.data = grown;
    v.capacity = capacity;
}

// Appends `type`, growing by the vector's step (a vector without one hangs, as CRntVector's own appends do).
static inline void Append(CRntVector<CType*>& v, CType* type) {
    u32 capacity = v.capacity;
    if (capacity <= v.count && v.step != 0)
        capacity = v.GrownCapacity(v.count);
    if ((s32)v.count >= (s32)capacity)
        for (;;) {
        }
    if (v.capacity < capacity)
        Grow(v, capacity);
    v.data[v.count] = type;
    ++v.count;
}

void fn_71000a4b60(UnkVersionRegistry* self_) {
    auto* self = reinterpret_cast<UnkTypeRegistry_l0a4b60*>(self_);
    CRntVector<CType*> roots(0xf);
    roots.Reserve(0x880);
    for (CType* type = g_unk_7101d5bdc0; type; type = type->m_nextRegistered) {
        {
            CStrId name = type->sName;
            AddType(&self->names, name, type);
        }
        if (const CType* parent = type->m_parent) {
            const_cast<CType*>(parent)->m_derivedTypes.PushBack(type);
        } else {
            Append(roots, type);
        }
    }
    for (CType* type = g_unk_7101d5bdc0; type; type = type->m_nextRegistered)
        fn_710009ea28(type);
    fn_71000a5e00(roots.data, roots.data + roots.count);
    for (CType** root = roots.data; root != roots.data + roots.count; ++root)
        fn_71000a5020(reinterpret_cast<UnkTreeNode_ovb0173*>(*root), &self->roots);
    roots.Free();
}
