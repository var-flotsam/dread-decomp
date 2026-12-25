// Unit 2577 (CSubAreaManager): for each kind of group, lists the objects of the scenario's groups that no sub-area
// refers to through its own group, and links them to that kind's "ORPHANS_Default" group.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/CountedRef.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "game/CScenario.h"
#include "game/UnkCallbackSet_7101a20950.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU341.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntDictionary;
using base::global::CRntVector;
using base::global::CStrId;

struct UnkHashNode_b189;
struct UnkHashMap_b189;
template <int Tag>
struct UnkListIter_b55;

extern const u32 g_unk_710164bf1c[3];  // the kinds of group

void* fn_71011a3220(UnkScenarioLayer_ovb0032* layers, u32 index, UnkScenarioKey_ovb0032* const* key);
UnkHashNode_b189* fn_7100eecb08(UnkHashMap_b189* m, const base::UnkStrIdMember* key);  // Erases a key.
void fn_7100ef1abc(UnkListIter_b55<2>* self);
u32 fn_7100faf7d0(u32 kind);  // where a sub-area's object keeps its group of a kind

// A scenario's group: its name and its objects.
struct UnkGroup_leebbd4 {
    u8 pad_0x0[0x8];
    CStrId id;                              // 0x8
    CRntDictionary<CStrId, void*> objects;  // 0x10
    u8 pad_0x58[0x8];
};
static_assert(sizeof(UnkGroup_leebbd4) == 0x60, "layout");

// The groups of one kind (a scenario layer, game/CScenario.h).
struct UnkGroupLayer_leebbd4 {
    u8 pad_0x0[0x20];
    u8 link_sets[0x8];           // 0x20: what fn_710025bda0 brings up to date
    UnkGroup_leebbd4* groups;    // 0x28
    u8 pad_0x30[0x8];
    u32 group_count;             // 0x38
    u8 pad_0x3c[0xc8 - 0x3c];
};
static_assert(sizeof(UnkGroupLayer_leebbd4) == 0xc8, "layout");

// What a sub-area sets up: the group it takes of each kind.
struct UnkSubAreaSetup_leebbd4 {
    u8 pad_0x0[0x30];
    CStrId groups[3];  // 0x30
};

struct UnkSubArea_leebbd4 {
    u8 pad_0x0[0x10];
    UnkSubAreaSetup_leebbd4** setups;  // 0x10
    u32 setup_count;                   // 0x18
    u8 pad_0x1c[0x188 - 0x1c];
};
static_assert(sizeof(UnkSubArea_leebbd4) == 0x188, "layout");

struct UnkSubAreaManager_leebbd4 {
    u8 pad_0x0[0x860];
    UnkSubArea_leebbd4* areas;  // 0x860
    u32 area_count;             // 0x868
};

// The weak handle a resolved link holds.
struct UnkLinkTarget_leebbd4 : base::RefCounted {
    void* object;  // 0x10
};

// A link of a group's set.
struct UnkGroupLink_leebbd4 {
    u8 pad_0x0[8];
    u8 property[0x28];  // 0x8
    u32 state;          // 0x30: 1 until resolved, then 2
    u8 pad_0x34[4];
    base::CountedRef handle;  // 0x38

    // The object the link leads to, or null; resolves the link first if that has not been done.
    void* Object() {
        if (state == 1) {
            {
                UnkRefPtr ref = fn_710023b580(property);
                fn_7100234f78(&handle, reinterpret_cast<const base::CountedRef*>(&ref));
            }
            state = 2;
        }
        UnkLinkTarget_leebbd4* target = static_cast<UnkLinkTarget_leebbd4*>(handle.ptr);
        return target ? target->object : nullptr;
    }
};
static_assert(sizeof(UnkGroupLink_leebbd4) == 0x40, "layout");

// A reference to a weak handle, taken from the plain pointer.
struct UnkHandleRef_leebbd4 {
    UnkLinkTarget_leebbd4* ptr;

    explicit UnkHandleRef_leebbd4(UnkLinkTarget_leebbd4* target) : ptr(nullptr) {
        if (target) {
            ++target->ref_count;
            ptr = target;
        }
    }
    ~UnkHandleRef_leebbd4() {
        if (ptr) {
            if (--ptr->ref_count == 0)
                ptr->Delete();
        }
    }
};

// A group's set of links.
struct UnkLinkSet_leebbd4 : CRntVector<UnkCallbackSet_7101a20950> {
    void MoveReserve(u32 n) {
        if (capacity < n) {
            auto* links = static_cast<UnkCallbackSet_7101a20950*>(
                allocator->Allocate((u64)n * sizeof(UnkCallbackSet_7101a20950), 8, flags));
            if (UnkCallbackSet_7101a20950* from = data) {
                UnkCallbackSet_7101a20950* to = links;
                for (u32 i = 0; i < count; ++i) {
                    new (to) UnkCallbackSet_7101a20950(static_cast<UnkCallbackSet_7101a20950&&>(*from));
                    (from++)->vf0();
                    ++to;
                }
                allocator->Free(data);
            }
            data = links;
            capacity = n;
        }
    }
    void Append(UnkCallbackSet_7101a20950&& link) {
        u32 n = count;
        u32 new_capacity = capacity;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        MoveReserve(new_capacity);
        new (&data[count]) UnkCallbackSet_7101a20950(static_cast<UnkCallbackSet_7101a20950&&>(link));
        ++count;
    }
};

struct UnkObjectList_leebbd4 : CRntVector<void*> {
    explicit UnkObjectList_leebbd4(u32 flags) : CRntVector<void*>(flags) {}
    ~UnkObjectList_leebbd4() { Free(); }
};

// The objects of each group.
struct UnkGroupObjects_leebbd4 : CRntDictionary<CStrId, UnkObjectList_leebbd4> {
    UnkGroupObjects_leebbd4() : CRntDictionary<CStrId, UnkObjectList_leebbd4>(0xe) { Start(11); }
    ~UnkGroupObjects_leebbd4() {
        Clear();
        buckets.Free();
    }

    // Sets the bucket count to n, clearing the new buckets, and starts the walk's list empty. The base constructor
    // has emptied that list already; the original's order of stores needs both.
    void Start(u32 n) {
        u32 old = buckets.count;
        last = nullptr;
        first = nullptr;
        if (old < n) {
            buckets.Reserve(n);
            __builtin_memset(&buckets.data[buckets.count], 0, (u64)(n - buckets.count) * sizeof(TNode*));
            buckets.count = n;
        } else if (n < old) {
            buckets.count = n;
        }
    }

    // Adds an empty list under `key`.
    TNode* Add(const CStrId& key) {
        TNode** bucket = nullptr;
        if (buckets.count != 0) {
            u32 index = key.Hash() % buckets.capacity;
            bucket = buckets.data + index;
        }
        TNode* old = *bucket;
        auto* node = static_cast<TNode*>(allocator->Allocate(sizeof(TNode), 8, flags));
        if (node)
            new (node) TNode{key, UnkObjectList_leebbd4(0xf), nullptr, nullptr, nullptr};
        node->bucket_next = old;
        *bucket = node;
        if (!first)
            first = node;
        else if (last) {
            node->Prev() = last;
            last->Next() = node;
        }
        last = node;
        ++count;
        return node;
    }
};

// A walk over the lists. It keeps a view of the current one: a copy of the group's name and list (1), or
// references to the node's (2).
struct UnkObjectsIter_leebbd4 {
    struct Entry {
        CStrId key;
        UnkObjectList_leebbd4 objects;
    };
    struct Ref {
        CStrId* key;
        UnkObjectList_leebbd4* objects;
    };

    UnkGroupObjects_leebbd4::TNode* node;
    alignas(8) u8 view[sizeof(Entry)];
    u32 state;

    explicit UnkObjectsIter_leebbd4(UnkGroupObjects_leebbd4::TNode* node) : node(node), state(0) { Sync(); }
    ~UnkObjectsIter_leebbd4() {
        switch (state) {
        case 1:
            reinterpret_cast<Entry*>(view)->~Entry();
            state = 0;
            break;
        case 2:
            state = 0;
            break;
        }
    }

    void Sync() { fn_7100ef1abc(reinterpret_cast<UnkListIter_b55<2>*>(this)); }
    void Next() {
        node = node->next;
        Sync();
    }
    UnkObjectList_leebbd4& Objects() {
        return state == 2 ? *reinterpret_cast<Ref*>(view)->objects : reinterpret_cast<Entry*>(view)->objects;
    }
};
static_assert(sizeof(UnkObjectsIter_leebbd4) == 0x40, "layout");

static inline bool operator!=(const UnkObjectsIter_leebbd4& a, const UnkObjectsIter_leebbd4& b) {
    return a.node != b.node;
}

static inline UnkScenarioKey_ovb0032* const* Key(const CStrId& id) {
    return reinterpret_cast<UnkScenarioKey_ovb0032* const*>(&id);
}

// Takes the objects a sub-area's own group links to off `objects`.
static inline void RemoveLinked(UnkObjectList_leebbd4& objects, UnkScenarioLayer_ovb0032* layers, u32 kind,
                                const CStrId& group) {
    auto* links = static_cast<UnkLinkSet_leebbd4*>(fn_71011a3234(layers, kind, Key(group)));
    if (!links)
        return;
    auto* link = reinterpret_cast<UnkGroupLink_leebbd4*>(links->data);
    for (UnkGroupLink_leebbd4* end = link + links->count; link != end; ++link) {
        if (void* object = link->Object())
            objects.Remove(object);
    }
}

// The set of links of a kind's group for objects without one.
static inline UnkLinkSet_leebbd4* OrphanLinks(UnkScenarioLayer_ovb0032* layers, u32 kind) {
    switch (kind) {
    case 0:
        return static_cast<UnkLinkSet_leebbd4*>(fn_71011a3220(layers, 0, Key(CStrId("eg_ORPHANS_Default", true))));
    case 1:
        return static_cast<UnkLinkSet_leebbd4*>(fn_71011a3220(layers, 1, Key(CStrId("sg_ORPHANS_Default", true))));
    case 2:
        return static_cast<UnkLinkSet_leebbd4*>(fn_71011a3220(layers, 2, Key(CStrId("lg_ORPHANS_Default", true))));
    default:
        return nullptr;
    }
}

void fn_7100eebbd4(UnkSubAreaManager_leebbd4* self) {
    auto* layers = reinterpret_cast<UnkScenarioLayer_ovb0032*>(g_unk_7101d47310->field_0x608);
    for (u32 kind : g_unk_710164bf1c) {
        UnkGroupObjects_leebbd4 orphans;
        UnkGroupLayer_leebbd4* layer = &reinterpret_cast<UnkGroupLayer_leebbd4*>(layers)[kind];
        for (UnkGroup_leebbd4 *group = layer->groups, *end = group + layer->group_count; group != end; ++group) {
            u32 object_count = group->objects.count;
            UnkGroupObjects_leebbd4::TNode* node = orphans.Add(group->id);
            UnkObjectList_leebbd4& objects = node->value;
            objects.Reserve(object_count);
            for (auto* entry = group->objects.first; entry; entry = entry->next) {
                void* object = entry->value;
                objects.PushBack(object);
            }

            for (UnkSubArea_leebbd4 *area = self->areas, *last = area + self->area_count; area != last; ++area) {
                for (UnkSubAreaSetup_leebbd4 **it = area->setups, **stop = it + area->setup_count; it != stop; ++it) {
                    UnkSubAreaSetup_leebbd4* setup = *it;
                    CStrId id(setup->groups[fn_7100faf7d0(kind)]);
                    RemoveLinked(objects, layers, kind, id);
                }
            }

            if (objects.count == 0)
                fn_7100eecb08(reinterpret_cast<UnkHashMap_b189*>(&orphans),
                              reinterpret_cast<const base::UnkStrIdMember*>(&group->id));
        }

        if (orphans.count != 0) {
            UnkLinkSet_leebbd4* links = OrphanLinks(layers, kind);
            for (UnkObjectsIter_leebbd4 it(orphans.first); it != UnkObjectsIter_leebbd4(nullptr); it.Next()) {
                UnkObjectList_leebbd4& objects = it.Objects();
                for (void **p = objects.data, **end = p + objects.count; p != end; ++p) {
                    void* object = *p;
                    UnkCallbackSet_7101a20950 link;
                    {
                        UnkHandleRef_leebbd4 ref(reinterpret_cast<UnkLinkTarget_leebbd4*>(
                            fn_7100232f18(static_cast<UnkPowerUpLifeEntry_b52*>(object))));
                        fn_7100234f78(reinterpret_cast<base::CountedRef*>(&link.owner),
                                      reinterpret_cast<const base::CountedRef*>(&ref));
                        link.field_0x30 = ref.ptr && ref.ptr->object ? 2 : 0;
                    }
                    links->Append(static_cast<UnkCallbackSet_7101a20950&&>(link));
                }
            }
            fn_710025bda0(reinterpret_cast<UnkLinkSets_l25bda0*>(
                reinterpret_cast<UnkGroupLayer_leebbd4*>(layers)[kind].link_sets));
        }
    }
}
