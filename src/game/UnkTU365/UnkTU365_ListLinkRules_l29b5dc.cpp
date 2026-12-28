// navmesh::CNavMeshGenerator's unit (tools/tu_map.py unit 365): gathers the actor definitions of the
// breakable actors, then registers, per scenario, the ids of the dynamic smart-link rules their AI
// components name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkNoArg.h"
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CActorDef.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU315.h"
#include "game/UnkTU344.h"
#include "game/UnkTU365.h"
#include "game/navmesh/CDynamicSmartLinkGroup.h"
#include "game/navmesh/CDynamicSmartLinkRules.h"
#include "game/navmesh/UnkNavResRef_b64a2.h"
#include "game/UnkActor_l28a764.h"
#include "types.h"

using namespace base::global;

// A counted reference to a resource whose destructor reads the pointer once (as in
// src/game/CSpawnPointComponent/CSpawnPointComponent_b52.cpp).
struct UnkSpawnDefRef_b52 {
    base::core::CAsset* ptr;

    UnkSpawnDefRef_b52& operator=(const UnkSpawnDefRef_b52& other) {
        base::core::CAsset* p = other.ptr;
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            base::core::CAsset* old = ptr;
            if (old && --old->ref_count == 0)
                fn_710001737c(old);
            ptr = p;
        }
        return *this;
    }
    ~UnkSpawnDefRef_b52() {
        base::core::CAsset* p = ptr;
        if (p && --p->ref_count == 0)
            fn_710001737c(p);
    }
};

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
struct UnkSmartLinkObject_l29b5dc {
    base::core::CAsset* ptr;

    UnkSmartLinkObject_l29b5dc(const UnkSmartLinkObject_l29b5dc& other) : ptr(other.ptr) {
        if (ptr)
            ++ptr->ref_count;
    }
    ~UnkSmartLinkObject_l29b5dc() {
        base::core::CAsset* p = ptr;
        if (p && --p->ref_count == 0)
            fn_710001737c(p);
    }
};
struct UnkSmartLink_l29b5dc {
    UnkLinkPath_ovb0128 path;
    UnkSmartLinkObject_l29b5dc object;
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
struct UnkNavScenario_l29b5dc {
    u8 pad_0x0[0x30];
    CStrId id;  // 0x30
};

struct UnkNavActor_l29b5dc {
    u8 pad_0x0[0x30];
    UnkNavScenario_l29b5dc* scenario;  // 0x30
    u8 pad_0x38[0x10];
    CStrId type;  // 0x48
    u8 pad_0x50[0x1b8 - 0x50];
    UnkBreakablePart part;  // 0x1b8
};

struct UnkNavActorSlot_l29b5dc {
    u8 pad_0x0[0x10];
    UnkNavActor_l29b5dc* actor;  // 0x10
};

// The game's actors, an array of slots with gaps.
struct UnkNavActorList_l29b5dc {
    UnkNavActorSlot_l29b5dc** slots;
    u32 count;

    UnkNavActorSlot_l29b5dc** begin() const { return slots; }
    UnkNavActorSlot_l29b5dc** end() const { return slots + count; }
};
struct UnkActorList_l28a764;
static inline const UnkNavActorList_l29b5dc& Actors_l29b5dc() {
    return *reinterpret_cast<const UnkNavActorList_l29b5dc*>(fn_71011267fc());
}

// An actor definition (a counted resource) and the type it defines.
struct UnkNavActorDef_l29b5dc : base::core::CAsset {
    u8 pad_0x58[0x98 - 0x58];
    CStrId type;  // 0x98
};

// An AI component's definition: its smart links.
struct UnkNavAIComponentDef_l29b5dc : base::reflection::ReflectedObject {
    u8 pad_0x8[0x1d0 - 0x8];
    UnkTU356LinkSource* links;  // 0x1d0
};

// The definition a reference in the list holds.
static inline UnkNavActorDef_l29b5dc* DefOf_l29b5dc(const UnkNavResRef_b64a2& ref) {
    return static_cast<UnkNavActorDef_l29b5dc*>(ref.ptr);
}

using UnkNavActorDefList_l29b5dc = base::global::CRntVector<UnkNavResRef_b64a2>;

// A counted reference held while an actor is looked at.
struct UnkNavActorDefHold_l29b5dc {
    UnkNavActorDef_l29b5dc* ptr;

    explicit UnkNavActorDefHold_l29b5dc(UnkNavActorDef_l29b5dc* p) : ptr(p) {
        if (p)
            ++p->ref_count;
    }
    ~UnkNavActorDefHold_l29b5dc() {
        UnkNavActorDef_l29b5dc* p = ptr;
        if (p && --p->ref_count == 0)
            fn_710001737c(p);
    }
};

// A map from string ids to values: two arrays of `capacity` entries, grown together out of line.
template <class V>
struct UnkNavIdMap_l29b5dc {
    V* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    explicit UnkNavIdMap_l29b5dc(u32 flags)
        : values(nullptr), keys(nullptr), count(0), capacity(0), step(10), flags(flags),
          allocator(GetDefaultAllocator()) {}
    UnkNavIdMap_l29b5dc(UnkNavIdMap_l29b5dc&& other)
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
    V& operator[](const CStrId& key) { return *Find(key); }

    void Add(const CStrId& key, V&& value) {
        if (count == capacity)
            Reserve_l29b5dc(this, step + count);
        new (&keys[count]) CStrId(key);
        new (&values[count]) V(static_cast<V&&>(value));
        ++count;
    }
};

// Per scenario, the ids of the smart-link rules in use.
using UnkNavRuleIds_l29b5dc = UnkNavIdMap_l29b5dc<base::global::CRntVector<UnkNavLoadSlot360>>;
using UnkNavScenarioRules_l29b5dc = UnkNavIdMap_l29b5dc<UnkNavRuleIds_l29b5dc>;

static inline void Reserve_l29b5dc(UnkNavRuleIds_l29b5dc* map, u32 capacity) {
    fn_710027f54c(reinterpret_cast<UnkIdMap<UnkOwnedList>*>(map), capacity);
}
static inline void Reserve_l29b5dc(UnkNavScenarioRules_l29b5dc* map, u32 capacity) {
    fn_710027f348(reinterpret_cast<UnkNavLoadMap<UnkNavLoadCellRecordMap>*>(map), capacity);
}

struct UnkNavLinkRules_l29b5dc {
    u8 pad_0x0[0x360];
    UnkNavScenarioRules_l29b5dc rules;  // 0x360
};

template <const base::reflection::CClass* (*GetClass)(), class T>
static inline bool IsA_l29b5dc(T* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), GetClass());
}

inline bool Contains_l29b5dc(const UnkNavActorDefList_l29b5dc& list, const UnkSpawnDefRef_b52& def) {
    for (u32 i = 0; i < list.count; ++i)
        if (list.data[i].ptr == def.ptr)
            return true;
    return false;
}

// The capacity a push grows a list to; it hangs when that leaves no room, as base::global::CRntVector does.
template <class T>
inline u32 PushCapacity_l29b5dc(const base::global::CRntVector<T>& list) {
    u32 n = list.count;
    u32 capacity = list.capacity;
    if (capacity <= n && list.step != 0)
        capacity = (n / list.step + 1) * list.step;
    if ((s32)n >= (s32)capacity)
        for (;;) {
        }
    return capacity;
}

inline void Add_l29b5dc(UnkNavActorDefList_l29b5dc& list, UnkSpawnDefRef_b52& def) {
    fn_71002a790c(&list, PushCapacity_l29b5dc(list));
    new (&list.data[list.count])
        UnkNavResRef_b64a2(static_cast<UnkNavResRef_b64a2&&>(reinterpret_cast<UnkNavResRef_b64a2&>(def)));
    ++list.count;
}

// The listed definition of `actor`'s type, or null.
static inline UnkNavActorDef_l29b5dc* FindDef_l29b5dc(const UnkNavActorDefList_l29b5dc& list,
                                                      const UnkNavActor_l29b5dc* actor) {
    for (const UnkNavResRef_b64a2& ref : list) {
        UnkNavActorDef_l29b5dc* def = DefOf_l29b5dc(ref);
        if (def->type == actor->type)
            return def;
    }
    return nullptr;
}

// Whether the actor's breakable part has a target with an object.
static inline bool HasBreakableTarget_l29b5dc(UnkNavActor_l29b5dc* actor) {
    UnkBreakableTarget* target = *fn_71002a76a4(&actor->part);
    return target && target->field_0x10;
}

// The id of the AI component in an actor definition (the callee reads the id table's slot as a u64).
static inline const u64* AIComponentId_l29b5dc() {
    return reinterpret_cast<const u64*>(&GameManagerIdTable().field_0x6c0);
}

void fn_710029b5dc(UnkNoArg, UnkNavLinkRules_l29b5dc* out) {
    UnkNavActorDefList_l29b5dc defs(0xf);

    // The definitions of the breakable actors, each once.
    for (UnkNavActorSlot_l29b5dc* slot : Actors_l29b5dc()) {
        UnkNavActor_l29b5dc* actor = slot ? slot->actor : nullptr;
        if (actor && HasBreakableTarget_l29b5dc(actor)) {
            UnkSpawnDefRef_b52 def = fn_71011938bc(g_unk_71726a0220, &actor->type, &g_empty_file_path_id);
            if (def.ptr && !Contains_l29b5dc(defs, def))
                Add_l29b5dc(defs, def);
        }
    }

    fn_71002191a4(g_unk_7101d47300, 1);

    // The rules each breakable actor's AI component links, per scenario.
    for (UnkNavActorSlot_l29b5dc* slot : Actors_l29b5dc()) {
        UnkNavActor_l29b5dc* actor = slot ? slot->actor : nullptr;
        if (!actor || !HasBreakableTarget_l29b5dc(actor))
            continue;
        UnkNavActorDefHold_l29b5dc def(FindDef_l29b5dc(defs, actor));
        if (!def.ptr)
            continue;
        auto* component = reinterpret_cast<UnkNavAIComponentDef_l29b5dc*>(
            fn_7100255368(reinterpret_cast<const UnkActorDef345*>(def.ptr), AIComponentId_l29b5dc()));
        if (!component || !IsA_l29b5dc<fn_7100408b2c>(component) || !component->links)
            continue;

        alignas(8) u8 links_storage[sizeof(base::global::CRntVector<UnkSmartLink_l29b5dc>)];
        auto* links = reinterpret_cast<base::global::CRntVector<UnkSmartLink_l29b5dc>*>(links_storage);
        fn_71002681a8(reinterpret_cast<base::global::CRntVector<UnkSmartLinkEntry_ovb0128>*>(links),
                      fn_710026626c(component->links));
        for (UnkSmartLink_l29b5dc link : *links) {
            base::core::CAsset* object = link.object.ptr;
            base::core::CAsset* rules = object && IsA_l29b5dc<fn_710026cad8>(object) ? object : nullptr;
            CStrId scenario = actor->scenario->id;
            UnkNavScenarioRules_l29b5dc& map = out->rules;
            if (map.Find(scenario) == map.End()) {
                map.Add(scenario, UnkNavRuleIds_l29b5dc(0xe));
                UnkNavRuleIds_l29b5dc& ids = map[scenario];
                if (ids.Find(*fn_710026ce70(rules)) == ids.End())
                    ids.Add(*fn_710026ce70(rules), base::global::CRntVector<UnkNavLoadSlot360>(0xf));
            }
        }
        links->Free();
    }

    defs.Free();
    fn_71002191a4(g_unk_7101d47300, 1);
}
