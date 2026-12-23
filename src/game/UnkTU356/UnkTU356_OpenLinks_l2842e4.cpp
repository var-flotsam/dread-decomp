// Unit 356: opens the search nodes a node's cell links to, from the precomputed cell links or from
// the dynamic smart link rules. Returns 1 when every node opened was a new one (3), 0 otherwise.
// Names and layouts are placeholders.
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/UnkObject_0x100.h"
#include "reflected/navmesh/CDynamicSmartLinkRules.h"
#include "types.h"

using namespace base::global;

// A file-path id (on CFilePathStrId's pool) that moves, and whose release reloads the id and its
// count after the decrement.
struct UnkLinkPath_ovb0128 : FilePathStrIdBase {
    UnkLinkPath_ovb0128() {
        data = nullptr;
        if (!g_file_path_pool)
            EnsureFilePathPool();
        data = &g_file_path_pool->empty;
    }
    UnkLinkPath_ovb0128(const UnkLinkPath_ovb0128& other) : FilePathStrIdBase(other) {
        if (&g_file_path_pool->empty != data)
            ++data->ref_count;
    }
    UnkLinkPath_ovb0128(UnkLinkPath_ovb0128&& other) : FilePathStrIdBase(other) {
        other.data = &g_file_path_pool->empty;
    }
    ~UnkLinkPath_ovb0128() {
        if (StringPool* pool = g_file_path_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_file_path_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

// A counted reference to a resource (base/core/CAsset.h); moves copy it.
struct UnkSmartLinkRef_ovb0128 {
    base::core::CAsset* ptr;

    UnkSmartLinkRef_ovb0128() : ptr(nullptr) {}
    UnkSmartLinkRef_ovb0128(const UnkSmartLinkRef_ovb0128& other) : ptr(nullptr) {
        if (base::core::CAsset* p = other.ptr)
            Assign(p);
    }
    ~UnkSmartLinkRef_ovb0128() {
        if (base::core::CAsset* p = ptr) {
            if (--p->ref_count == 0)
                fn_710001737c(p);
        }
    }

    // Takes a reference to p (not null), dropping the held one.
    void Assign(base::core::CAsset* p) {
        ++p->ref_count;
        if (base::core::CAsset* old = ptr) {
            if (--old->ref_count == 0)
                fn_710001737c(old);
        }
        ptr = p;
    }
};

struct UnkSmartLinkEntry_ovb0128 {
    UnkLinkPath_ovb0128 path;
    UnkSmartLinkRef_ovb0128 object;
};

void fn_71002681a8(base::global::CRntVector<UnkSmartLinkEntry_ovb0128>* self,
                   const base::global::CRntVector<UnkSmartLinkEntry_ovb0128>* other);

struct UnkNavLink;
struct UnkNavMesh;
struct UnkNavMeshLinks;
struct UnkNavMeshQueryState;
struct UnkNavPathNode;
struct UnkUnit357Object;

struct UnkSize2f {
    f32 x, y;
    UnkSize2f(f32 x, f32 y) : x(x), y(y) {}
    UnkSize2f(const UnkSize2f& o) : x(o.x), y(o.y) {}
};

UnkSize2f fn_7100286a0c(UnkUnit357Object* self, u32 arg);
u32 fn_710028340c(UnkNavMeshQueryState* self, u16 cell, u8 side, UnkNavPathNode* parent,
                  const UnkObject_0x100* data);

// A link between two cell sides (0x100 bytes; the data a search node carries).
struct UnkTU356Link {
    u8 field_0x0;
    u8 from_side;
    u16 from_cell;
    u8 pad_0x4[0x1c - 0x4];
    u8 to_side;
    u8 pad_0x1d;
    u16 to_cell;
    u8 pad_0x20[0x100 - 0x20];

    const UnkObject_0x100* Object() const { return reinterpret_cast<const UnkObject_0x100*>(this); }
    UnkObject_0x100* Object() { return reinterpret_cast<UnkObject_0x100*>(this); }
};
static_assert(sizeof(UnkTU356Link) == 0x100, "UnkTU356Link layout");

// Up to ten links, in byte storage right after their count.
struct UnkTU356LinkList {
    u32 count;
    u8 storage[10 * sizeof(UnkTU356Link)];

    UnkTU356LinkList() : count(0) {}
    ~UnkTU356LinkList() { Clear(); }

    UnkTU356Link* begin() { return reinterpret_cast<UnkTU356Link*>(storage); }
    UnkTU356Link* end() { return begin() + count; }
    void Clear() {
        for (u32 i = 0; i < count; ++i)
            fn_71002b6094(begin()[i].Object());
        count = 0;
    }
};

// Can the link be taken from `node` (the mesh, a node's size, flags and two filters)?
struct UnkTU356Node;
bool fn_71002b63a0(UnkNavLink* link, UnkNavMeshLinks* mesh, const UnkSize2f& size, u32 flags, u32 kind,
                   void* filter_a, void* filter_b, bool check);

// The search node expanded (a UnkNavPathNode).
struct UnkTU356Node {
    u8 data[0x100];
    u16 cell;  // 0x100
    u8 side;   // 0x102
    u32 kind;  // 0x104
    u32 field_0x108;
};

struct UnkTU356RuleKeyData {
    u8 pad_0x0[0x30];
    void* key;  // 0x30
};

struct UnkTU356RuleKey {
    UnkTU356RuleKeyData* data;
};

class UnkTU356Rule {
public:
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    // Adds the links the rule makes from `node` to `out`.
    virtual void Collect(void* target, UnkNavMesh* mesh, UnkUnit357Object* context, UnkTU356Node* node,
                         UnkTU356LinkList* out, u32 a, u32 b);
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual const UnkTU356RuleKey* GetKey();
};

// navmesh::CDynamicSmartLinkRules with its rules.
struct UnkTU356SmartLinkRules : base::core::CAsset {
    u8 pad_0x58[0x10];
    CRntVector<UnkTU356Rule*> rules;  // 0x68
};

// The object the smart links come from.
struct UnkTU356LinkSource {
    u8 pad_0x0[0x88];
    bool use_cell_links;  // 0x88
};
const CRntVector<UnkSmartLinkEntry_ovb0128>* fn_710026626c(UnkTU356LinkSource* self);

struct UnkTU356Owner {
    u8 pad_0x0[0x220];
    UnkStruct_7101176ea8* targets;  // 0x220
};

// The search's context (passed as a UnkUnit357Object).
struct UnkTU356Context {
    u8 pad_0x0[0x50];
    UnkTU356Owner* owner;  // 0x50
    u8 pad_0x58[0x60 - 0x58];
    u32 field_0x60;
    u8 pad_0x64[4];
    u32 field_0x68;
    u32 field_0x6c;
    u8 pad_0x70[0x180 - 0x70];
    UnkTU356LinkSource* source;                   // 0x180
    CRntVector<CRntVector<UnkTU356Link*>>* cell_links;  // 0x188, by cell
    void* filter_a;                               // 0x190
    void* filter_b;                               // 0x198

    UnkUnit357Object* AsObject() { return reinterpret_cast<UnkUnit357Object*>(this); }
};

// The search (a UnkNavMeshQueryState).
struct UnkTU356Search {
    UnkNavMesh* mesh;
    u8 pad_0x8[0x5dc20 - 0x8];
    UnkTU356Context context;  // 0x5dc20

    u32 Open(const UnkTU356Link* link, UnkTU356Node* node) {
        return fn_710028340c(reinterpret_cast<UnkNavMeshQueryState*>(this), link->to_cell, link->to_side,
                             reinterpret_cast<UnkNavPathNode*>(node), link->Object());
    }
};
static_assert(__builtin_offsetof(UnkTU356Search, context) == 0x5dc20, "UnkTU356Search layout");
static_assert(__builtin_offsetof(UnkTU356Context, cell_links) == 0x188, "UnkTU356Context layout");

u32 fn_71002842e4(UnkTU356Search* self, UnkTU356Node* node) {
    UnkNavMesh* mesh = self->mesh;
    if (!mesh)
        return 0;
    UnkTU356Context& context = self->context;
    UnkTU356LinkSource* source = context.source;
    if (!source)
        return 1;

    if (source->use_cell_links) {
        CRntVector<CRntVector<UnkTU356Link*>>* cell_links = context.cell_links;
        if (!cell_links)
            return 1;
        u32 ok = 1;
        CRntVector<UnkTU356Link*>& links = (*cell_links)[node->cell];
        for (UnkTU356Link** it = links.begin(); it != links.end(); ++it) {
            UnkTU356Link* link = *it;
            if (link->from_cell == node->cell && (link->from_side == node->side || node->kind == 1)) {
                bool can_take = fn_71002b63a0(reinterpret_cast<UnkNavLink*>(link),
                                              reinterpret_cast<UnkNavMeshLinks*>(mesh),
                                              fn_7100286a0c(context.AsObject(), node->field_0x108),
                                              context.field_0x60, node->kind, context.filter_a, context.filter_b, true);
                if (can_take)
                    ok &= self->Open(link, node) == 3;
            }
        }
        return ok & 1;
    }

    u32 ok = 1;
    {
        UnkTU356LinkList found;
        alignas(8) u8 entries_storage[sizeof(CRntVector<UnkSmartLinkEntry_ovb0128>)];
        CRntVector<UnkSmartLinkEntry_ovb0128>* entries =
            reinterpret_cast<CRntVector<UnkSmartLinkEntry_ovb0128>*>(entries_storage);
        fn_71002681a8(entries, fn_710026626c(source));

        for (UnkSmartLinkEntry_ovb0128 entry : *entries) {
            base::core::CAsset* asset = entry.object.ptr;
            if (!asset)
                continue;
            if (!fn_710009d50c(asset->refl_GetDynamicClass(), navmesh::CDynamicSmartLinkRules::refl_GetClass()))
                continue;
            UnkTU356SmartLinkRules* rules = static_cast<UnkTU356SmartLinkRules*>(asset);
            for (UnkTU356Rule** it = rules->rules.begin(); it != rules->rules.end(); ++it) {
                UnkTU356Rule* rule = *it;
                if (!rule)
                    continue;
                UnkTU356Owner* owner = context.owner;
                if (owner && owner->targets) {
                    UnkStruct_7101176ea8* targets = owner->targets;
                    void* target = fn_7101176d34(targets, rule->GetKey()->data->key);
                    if (target) {
                        rule->Collect(target, mesh, context.AsObject(), node, &found, context.field_0x6c,
                                      context.field_0x68);
                        for (UnkTU356Link* link = found.begin(); link != found.end(); ++link)
                            ok &= self->Open(link, node) == 3;
                    }
                }
                found.Clear();
            }
        }
        entries->Free();
    }
    return ok & 1;
}
