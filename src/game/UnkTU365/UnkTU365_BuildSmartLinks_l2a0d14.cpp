// navmesh::CNavMeshGenerator's unit (tools/tu_map.py unit 365): for every breakable actor, makes the per-cell
// link lists of each smart-link rule its AI component names (one list a mesh cell, per scenario and rule),
// then runs the link builder over the given cells, or over every cell when none is given.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CActorDef.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU315.h"
#include "game/UnkTU365.h"
#include "game/navmesh/CDynamicSmartLinkGroup.h"
#include "game/navmesh/CDynamicSmartLinkRules.h"
#include "game/navmesh/CNavMesh.h"
#include "game/UnkActor_l28a764.h"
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

struct UnkSmartLinkEntry_ovb0128;

// A dynamic smart link as the walk below copies it: its path and a counted reference to its rules.
struct UnkSmartLinkObject_l2a0d14 {
    base::core::CAsset* ptr;

    UnkSmartLinkObject_l2a0d14(const UnkSmartLinkObject_l2a0d14& other) : ptr(other.ptr) {
        if (ptr)
            ++ptr->ref_count;
    }
    ~UnkSmartLinkObject_l2a0d14() {
        base::core::CAsset* p = ptr;
        if (p && --p->ref_count == 0)
            fn_710001737c(p);
    }
};
struct UnkSmartLink_l2a0d14 {
    UnkLinkPath_ovb0128 path;
    UnkSmartLinkObject_l2a0d14 object;
};

struct UnkBreakablePart {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual bool vf_0x20();
    u8 pad_0x8[0x38];
};
static_assert(sizeof(UnkBreakablePart) == 0x40, "UnkBreakablePart placeholder layout");

struct UnkBreakableTarget {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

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

// The scenario an actor is in: its id at +0x30.
struct UnkNavScenario_l2a0d14 {
    u8 pad_0x0[0x30];
    CStrId id;  // 0x30
};

struct UnkNavActor_l2a0d14 {
    u8 pad_0x0[0x30];
    UnkNavScenario_l2a0d14* scenario;  // 0x30
    u8 pad_0x38[0x10];
    CStrId type;  // 0x48
    u8 pad_0x50[0x1b8 - 0x50];
    UnkBreakablePart part;  // 0x1b8
};

struct UnkNavActorSlot_l2a0d14 {
    u8 pad_0x0[0x10];
    UnkNavActor_l2a0d14* actor;  // 0x10
};

// The game's actors, an array of slots with gaps.
struct UnkNavActorList_l2a0d14 {
    UnkNavActorSlot_l2a0d14** slots;
    u32 count;

    UnkNavActorSlot_l2a0d14** begin() const { return slots; }
    UnkNavActorSlot_l2a0d14** end() const { return slots + count; }
};
struct UnkActorList_l28a764;
static inline const UnkNavActorList_l2a0d14& Actors_l2a0d14() {
    return *reinterpret_cast<const UnkNavActorList_l2a0d14*>(fn_71011267fc());
}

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

// The link tables by rule, and those by scenario.
using UnkNavRuleTables_l2a0d14 = UnkNavIdMap_l2a0d14<UnkNavLinkTable_l2a0d14>;
using UnkNavScenarioRules_l2a0d14 = UnkNavIdMap_l2a0d14<UnkNavRuleTables_l2a0d14>;

static inline void Reserve_l2a0d14(UnkNavRuleTables_l2a0d14* map, u32 capacity) {
    fn_710027f54c(reinterpret_cast<UnkIdMap<UnkOwnedList>*>(map), capacity);
}
static inline void Reserve_l2a0d14(UnkNavScenarioRules_l2a0d14* map, u32 capacity) {
    fn_710027f348(reinterpret_cast<UnkNavLoadMap<UnkNavLoadCellRecordMap>*>(map), capacity);
}

// The object an actor's breakable part belongs to: its id at +0x30.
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

// The object of the target of the actor's breakable part, or null.
static inline UnkNavTargetObject_l2a0d14* TargetObject_l2a0d14(UnkNavActor_l2a0d14* actor) {
    UnkBreakableTarget* target = *fn_71002a76a4(&actor->part);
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
    for (UnkNavActorSlot_l2a0d14* slot : Actors_l2a0d14()) {
        UnkNavActor_l2a0d14* actor = slot ? slot->actor : nullptr;
        if (actor && TargetObject_l2a0d14(actor)) {
            UnkNavActorDefRef_l2a0d14 def;
            def.Take(FindDef_l2a0d14(*self->defs, actor->type));
            if (def.ptr) {
                auto* object = reinterpret_cast<UnkNavAIComponentDef_l2a0d14*>(
                    fn_7100255368(reinterpret_cast<const UnkActorDef345*>(def.ptr), AIComponentId_l2a0d14()));
                UnkNavAIComponentDef_l2a0d14* component =
                    object && IsA_l2a0d14<fn_7100408b2c>(object) ? object : nullptr;
                if (component && component->links) {
                    alignas(8) u8 links_storage[sizeof(base::global::CRntVector<UnkSmartLink_l2a0d14>)];
                    auto* links = reinterpret_cast<base::global::CRntVector<UnkSmartLink_l2a0d14>*>(links_storage);
                    fn_71002681a8(reinterpret_cast<base::global::CRntVector<UnkSmartLinkEntry_ovb0128>*>(links),
                                  fn_710026626c(component->links));
                    for (UnkSmartLink_l2a0d14 link : *links) {
                        base::core::CAsset* asset = link.object.ptr;
                        base::core::CAsset* rules =
                            asset && IsA_l2a0d14<fn_710026cad8>(asset) ? asset : nullptr;
                        CStrId scenario = actor->scenario->id;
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
