// navmesh::CNavMeshGenerator's unit (tools/tu_map.py unit 365): for every spawn point with a wpNavigableShape, makes
// the per-cell link lists of the first smart-link rules its class names (one list a mesh cell, per spawn point's name),
// then runs the link builder over the given cells, or over every cell when none is given.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/core/CAsset.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CActorDef.h"
#include "game/UnkActor_71002a0d14.h"
#include "game/UnkActor_l28a764.h"
#include "game/UnkBreakableTarget.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkSmartLinkRulesSet_71002a0d14.h"
#include "game/UnkTU315.h"
#include "game/UnkTU365.h"
#include "game/navmesh/CDynamicSmartLinkGroup.h"
#include "game/navmesh/CDynamicSmartLinkRules.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using namespace base::global;

struct UnkSmartLinkEntry_ovb0128;

struct UnkActorDef345;
struct UnkActorDefEntry345;
struct UnkNavLoadSlot360;
struct UnkOwnedList;
template <class V>
struct UnkNavLoadMap;
template <class V>
struct UnkIdMap;
struct UnkTU356LinkSource;

using UnkNavLoadCellRecordMap = UnkNavLoadMap<base::global::CRntVector<UnkNavLoadSlot360>>;
void fn_710027f348(UnkNavLoadMap<UnkNavLoadCellRecordMap>* self, u32 capacity);
void fn_710027f54c(UnkIdMap<UnkOwnedList>* self, u32 capacity);

// An actor definition (a counted resource) and the type it defines.
struct UnkNavActorDef_l2a0d14 : base::core::CAsset {
    u8 pad_0x58[0x98 - 0x58];
    CStrId type;  // 0x98
};

// An AI component's definition: its smart links.
struct UnkNavAIComponentDef_l2a0d14 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x1d0 - 0x8];
    UnkTU356LinkSource* links;  // 0x1d0
};

// A counted reference to an actor definition.
struct UnkNavActorDefRef_l2a0d14 {
    UnkNavActorDef_l2a0d14* ptr;

    UnkNavActorDefRef_l2a0d14() : ptr(nullptr) {}
    ~UnkNavActorDefRef_l2a0d14() {
        UnkNavActorDef_l2a0d14* p = ptr;
        if (p && --p->ref_count == 0)
            fn_710001737c(p);
    }

    // Takes a reference to p; the reference holds nothing yet.
    void Take(UnkNavActorDef_l2a0d14* p) {
        if (p) {
            ++p->ref_count;
            ptr = p;
        }
    }
};
using UnkNavActorDefList_l2a0d14 = base::global::CRntVector<UnkNavActorDefRef_l2a0d14>;

// A map from string ids to values: two arrays of `capacity` entries, grown together out of line.
template <class V>
struct UnkNavIdMap_l2a0d14 {
    V* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    explicit UnkNavIdMap_l2a0d14(u32 flags)
        : values(nullptr), keys(nullptr), count(0), capacity(0), step(10), flags(flags),
          allocator(GetDefaultAllocator()) {}
    UnkNavIdMap_l2a0d14(UnkNavIdMap_l2a0d14&& other)
        : values(other.values), keys(other.keys), count(other.count), capacity(other.capacity),
          step(other.step), flags(other.flags), allocator(other.allocator) {
        other.values = nullptr;
        other.keys = nullptr;
        other.count = 0;
        other.capacity = 0;
    }

    V* Find(const CStrId& key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i].data == key.data)
                return &values[i];
        return &values[count];
    }
    V* End() { return &values[count]; }
    // The value under `key`, or null.
    V* Lookup(const CStrId& key) {
        V* found = Find(key);
        return found == End() ? nullptr : found;
    }
    V& operator[](const CStrId& key) { return *Find(key); }

    void Add(const CStrId& key, V&& value) {
        if (count == capacity)
            Reserve_l2a0d14(this, step + count);
        new (&keys[count]) CStrId(key);
        new (&values[count]) V(static_cast<V&&>(value));
        ++count;
    }
};

struct UnkNavCellLink_l2a0d14;
using UnkNavCellLinks_l2a0d14 = base::global::CRntVector<UnkNavCellLink_l2a0d14*>;
// The link list of each mesh cell.
using UnkNavLinkTable_l2a0d14 = base::global::CRntVector<UnkNavCellLinks_l2a0d14*>;

// The link tables by rule, and those by the name of the spawn point's actor.
using UnkNavRuleTables_l2a0d14 = UnkNavIdMap_l2a0d14<UnkNavLinkTable_l2a0d14>;
using UnkNavScenarioRules_l2a0d14 = UnkNavIdMap_l2a0d14<UnkNavRuleTables_l2a0d14>;

static inline void Reserve_l2a0d14(UnkNavRuleTables_l2a0d14* map, u32 capacity) {
    fn_710027f54c(reinterpret_cast<UnkIdMap<UnkOwnedList>*>(map), capacity);
}
static inline void Reserve_l2a0d14(UnkNavScenarioRules_l2a0d14* map, u32 capacity) {
    fn_710027f348(reinterpret_cast<UnkNavLoadMap<UnkNavLoadCellRecordMap>*>(map), capacity);
}

// The actor of a spawn point's wpNavigableShape: its id at +0x30.
struct UnkNavTargetObject_l2a0d14 {
    u8 pad_0x0[0x30];
    CStrId id;  // 0x30
};

// The mesh the generator works on: its cell lists by id.
struct UnkNavMeshLists_l2a0d14 {
    u8 pad_0x0[0x2e8];
    UnkNavIdMap_l2a0d14<base::global::CRntVector<u16>> cell_lists;  // 0x2e8
};

struct UnkNavGenerator_l2a0d14 {
    UnkNavMesh* mesh;
    UnkNavActorDefList_l2a0d14* defs;

    UnkNavMeshLists_l2a0d14* Lists() const { return reinterpret_cast<UnkNavMeshLists_l2a0d14*>(mesh); }
};

// The index of a mesh cell.
struct UnkNavCellIndex_l2a0d14 {
    u16 value;

    UnkNavCellIndex_l2a0d14(const UnkNavCellIndex_l2a0d14& other) : value(other.value) {}
};

// The cells to build links for, stored right after their count (4-byte aligned).
struct UnkNavCellSet_l2a0d14 {
    u32 count;
    u32 storage[1];

    const UnkNavCellIndex_l2a0d14* begin() const {
        return reinterpret_cast<const UnkNavCellIndex_l2a0d14*>(storage);
    }
    const UnkNavCellIndex_l2a0d14* end() const { return begin() + count; }
};

// What the link builder of a cell (fn_71002a6598) reads.
struct UnkNavLinkBuilder_l2a0d14 {
    UnkNavMesh* mesh;
    void** group;
    base::global::CRntVector<u16>** target_cells;
    base::core::CAsset* rules;
    UnkNavLinkTable_l2a0d14* table;
    u32* made;
    UnkNavActorDefRef_l2a0d14* def;
    UnkNavAIComponentDef_l2a0d14** component;
};
void fn_71002a6598(UnkNavLinkBuilder_l2a0d14* self, u16 cell);

// The navigation mesh manager, created on first use.
static inline UnkNavMeshManager* Manager_l2a0d14() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

template <const base::reflection::CClass* (*GetClass)(), class T>
static inline bool IsA_l2a0d14(T* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), GetClass());
}

// The listed definition of `type`, or null.
static inline UnkNavActorDef_l2a0d14* FindDef_l2a0d14(const UnkNavActorDefList_l2a0d14& list, const CStrId& type) {
    for (const UnkNavActorDefRef_l2a0d14& ref : list)
        if (ref.ptr->type == type)
            return ref.ptr;
    return nullptr;
}

// The actor of the spawn point's wpNavigableShape, or null.
static inline UnkNavTargetObject_l2a0d14* TargetObject_l2a0d14(UnkActor_71002a0d14* actor) {
    UnkBreakableTarget* target = *fn_71002a76a4(&actor->field_0x1b8);
    return target ? static_cast<UnkNavTargetObject_l2a0d14*>(target->field_0x10) : nullptr;
}

// The id of the AI component in an actor definition (the callee reads the id table's slot as a u64).
static inline const u64* AIComponentId_l2a0d14() {
    return reinterpret_cast<const u64*>(&GameManagerIdTable().field_0x6c0);
}

struct UnkRecordBuilder_l29a3c0;
struct UnkCellTables_l29a3c0;

void fn_71002a0d14(UnkRecordBuilder_l29a3c0* builder, UnkCellTables_l29a3c0* out, const UnkNavMeshIdList<1024>* only) {
    auto* self = reinterpret_cast<UnkNavGenerator_l2a0d14*>(builder);
    auto* tables = reinterpret_cast<UnkNavScenarioRules_l2a0d14*>(out);
    auto* cells = reinterpret_cast<const UnkNavCellSet_l2a0d14*>(only);
    // The game's spawn points, an array of slots with gaps.
    for (UnkActorEntry_l28a764* slot : *fn_71011267fc()) {
        auto* actor = reinterpret_cast<UnkActor_71002a0d14*>(slot ? slot->actor : nullptr);
        if (actor && TargetObject_l2a0d14(actor)) {
            UnkNavActorDefRef_l2a0d14 def;
            def.Take(FindDef_l2a0d14(*self->defs, actor->field_0x48));
            if (def.ptr) {
                auto* object = reinterpret_cast<UnkNavAIComponentDef_l2a0d14*>(
                    fn_7100255368(reinterpret_cast<const UnkActorDef345*>(def.ptr), AIComponentId_l2a0d14()));
                UnkNavAIComponentDef_l2a0d14* component =
                    object && IsA_l2a0d14<fn_7100408b2c>(object) ? object : nullptr;
                if (component && component->links) {
                    alignas(8) u8 links_storage[sizeof(base::global::CRntVector<UnkSmartLinkRulesSet_71002a0d14>)];
                    auto* links =
                        reinterpret_cast<base::global::CRntVector<UnkSmartLinkRulesSet_71002a0d14>*>(links_storage);
                    fn_71002681a8(reinterpret_cast<base::global::CRntVector<UnkSmartLinkEntry_ovb0128>*>(links),
                                  fn_710026626c(component->links));
                    for (UnkSmartLinkRulesSet_71002a0d14 link : *links) {
                        base::core::CAsset* asset = link.object.p;
                        base::core::CAsset* rules =
                            asset && IsA_l2a0d14<fn_710026cad8>(asset) ? asset : nullptr;
                        // The name of the spawn point's actor, at its +0x30.
                        CStrId scenario = actor->field_0x30->field_0x30;
                        if (tables->Find(scenario) != tables->End())
                            continue;
                        tables->Add(scenario, UnkNavRuleTables_l2a0d14(0xe));
                        UnkNavRuleTables_l2a0d14& by_rule = (*tables)[scenario];
                        if (by_rule.Find(*fn_710026ce70(rules)) != by_rule.End())
                            continue;
                        u32 made = 0;
                        by_rule.Add(*fn_710026ce70(rules), UnkNavLinkTable_l2a0d14(0xf));
                        UnkNavLinkTable_l2a0d14& table = by_rule[*fn_710026ce70(rules)];
                        for (u16 i = 0; i < fn_710027a320(self->mesh); ++i)
                            table.EmplaceBack(new (AllocateObject(0x28, 4)) UnkNavCellLinks_l2a0d14(0xf));

                        void* group = fn_7100ec1344(Manager_l2a0d14(), &scenario);
                        base::global::CRntVector<u16>* target_cells =
                            self->Lists()->cell_lists.Lookup(TargetObject_l2a0d14(actor)->id);
                        UnkNavLinkBuilder_l2a0d14 build = {self->mesh, &group, &target_cells, rules,
                                                           &table,     &made,  &def,          &component};
                        if (cells->count != 0) {
                            for (UnkNavCellIndex_l2a0d14 cell : *cells)
                                fn_71002a6598(&build, cell.value);
                        } else {
                            for (u16 cell = 0; cell < fn_710027a320(self->mesh); ++cell)
                                fn_71002a6598(&build, cell);
                        }
                    }
                    links->Free();
                }
            }
        }
        fn_71002191a4(g_unk_7101d47300, 1);
    }
}
