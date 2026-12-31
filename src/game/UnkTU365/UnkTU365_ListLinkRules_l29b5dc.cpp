// navmesh::CNavMeshGenerator's unit (tools/tu_map.py unit 365): gathers the actor definitions of the
// spawn points that have a wpNavigableShape, then registers, per name of a spawn point's actor, the id of
// the first dynamic smart-link rules their AI components name.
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
#include "game/UnkActor_71002a0d14.h"
#include "game/UnkActor_l28a764.h"
#include "game/UnkBreakableTarget.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkRenderManager.h"
#include "game/UnkSmartLinkRulesSet_71002a0d14.h"
#include "game/UnkSpawnDefRef_b52.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU315.h"
#include "game/UnkTU344.h"
#include "game/UnkTU365.h"
#include "game/navmesh/CDynamicSmartLinkGroup.h"
#include "game/navmesh/CDynamicSmartLinkRules.h"
#include "game/navmesh/UnkNavResRef_b64a2.h"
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

// Per name of a spawn point's actor, the ids of the smart-link rules in use.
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
                                                      const UnkActor_71002a0d14* actor) {
    for (const UnkNavResRef_b64a2& ref : list) {
        UnkNavActorDef_l29b5dc* def = DefOf_l29b5dc(ref);
        if (def->type == actor->field_0x48)
            return def;
    }
    return nullptr;
}

// Whether the spawn point's wpNavigableShape (+0x1b8) has an object.
static inline bool HasBreakableTarget_l29b5dc(UnkActor_71002a0d14* actor) {
    UnkBreakableTarget* target = *fn_71002a76a4(&actor->field_0x1b8);
    return target && target->field_0x10;
}

// The id of the AI component in an actor definition (the callee reads the id table's slot as a u64).
static inline const u64* AIComponentId_l29b5dc() {
    return reinterpret_cast<const u64*>(&GameManagerIdTable().field_0x6c0);
}

void fn_710029b5dc(UnkNoArg, UnkNavLinkRules_l29b5dc* out) {
    UnkNavActorDefList_l29b5dc defs(0xf);

    // The definitions the spawn points make, each once.
    // The game's spawn points, an array of slots with gaps.
    for (UnkActorEntry_l28a764* slot : *fn_71011267fc()) {
        auto* actor = reinterpret_cast<UnkActor_71002a0d14*>(slot ? slot->actor : nullptr);
        if (actor && HasBreakableTarget_l29b5dc(actor)) {
            UnkSpawnDefRef_b52 def = fn_71011938bc(g_unk_71726a0220, &actor->field_0x48, &g_empty_file_path_id);
            if (def.ptr && !Contains_l29b5dc(defs, def))
                Add_l29b5dc(defs, def);
        }
    }

    fn_71002191a4(g_unk_7101d47300, 1);

    // The first rules each definition's AI component links, per name of the spawn point's actor.
    for (UnkActorEntry_l28a764* slot : *fn_71011267fc()) {
        auto* actor = reinterpret_cast<UnkActor_71002a0d14*>(slot ? slot->actor : nullptr);
        if (!actor || !HasBreakableTarget_l29b5dc(actor))
            continue;
        UnkNavActorDefHold_l29b5dc def(FindDef_l29b5dc(defs, actor));
        if (!def.ptr)
            continue;
        auto* component = reinterpret_cast<UnkNavAIComponentDef_l29b5dc*>(
            fn_7100255368(reinterpret_cast<const UnkActorDef345*>(def.ptr), AIComponentId_l29b5dc()));
        if (!component || !IsA_l29b5dc<fn_7100408b2c>(component) || !component->links)
            continue;

        alignas(8) u8 links_storage[sizeof(base::global::CRntVector<UnkSmartLinkRulesSet_71002a0d14>)];
        auto* links = reinterpret_cast<base::global::CRntVector<UnkSmartLinkRulesSet_71002a0d14>*>(links_storage);
        fn_71002681a8(reinterpret_cast<base::global::CRntVector<UnkSmartLinkEntry_ovb0128>*>(links),
                      fn_710026626c(component->links));
        for (UnkSmartLinkRulesSet_71002a0d14 link : *links) {
            base::core::CAsset* object = link.object.p;
            base::core::CAsset* rules = object && IsA_l29b5dc<fn_710026cad8>(object) ? object : nullptr;
            // The name of the spawn point's actor, at its +0x30.
            CStrId scenario = actor->field_0x30->field_0x30;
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
