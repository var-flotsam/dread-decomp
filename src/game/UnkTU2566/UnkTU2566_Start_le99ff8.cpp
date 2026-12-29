// Unit 2566 (CMinimapManager::CTunableMinimapManager): starts the minimap in a scenario: restores the visit
// history, the hidden icon kinds and the tutorial list from the blackboard, shows the current scenario and
// registers the owner's callbacks with the sets they listen to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/UnkCloneHelpers.h"
#include "base/UnkCloneRecords.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CCollectionType.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CBreakableHintComponent.h"
#include "game/CCharClassShootActivatorComponent.h"
#include "game/CEnemyLifeComponent.h"
#include "game/CGunComponent.h"
#include "game/CInputComponent.h"
#include "game/CItemLifeComponent.h"
#include "game/CMultiLockOnBlockComponent.h"
#include "game/CPickableItemComponent.h"
#include "game/CUsableComponent.h"
#include "game/UnkComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkLinkGroups.h"
#include "game/UnkMapNamedDef_b49.h"
#include "game/UnkMinimapRect.h"
#include "game/UnkStruct_7172731438.h"
#include "game/UnkSubId_7100fc4b34.h"
#include "game/UnkTU0.h"
#include "game/UnkTU106.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU372.h"
#include "game/UnkTU883.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::global::StringPool;
using base::global::StringPoolEntry;
using base::reflection::CType;

struct UnkReleasedStrId;
struct UnkIdValues;
using UnkIdValuesArrays = base::global::CRntSmallDictionary<UnkReleasedStrId, base::global::CRntVector<UnkIdValues>>;
void fn_7100eb1824(UnkIdValuesArrays* self);

// A string id and two words; moved with the id taken bitwise and the old one left empty, and released in
// two steps.
struct UnkIdWords_b0200 {
    StringPoolEntry* data;
    u32 field_0x8;
    u32 field_0xc;

    UnkIdWords_b0200(UnkIdWords_b0200&& other) {
        data = other.data;
        StringPoolEntry* empty = &g_string_pool->empty;
        other.data = empty;
        field_0x8 = other.field_0x8;
        field_0xc = other.field_0xc;
    }
    ~UnkIdWords_b0200() {
        if (StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};
void fn_7100eb408c(base::global::CRntVector<UnkIdWords_b0200>* self, u32 index);

struct UnkMinimapOwner;
struct UnkMinimapSelf_le96824;
struct UnkSelf_b0200;
struct UnkUsableInfo_b0200;
struct UnkHintRef_ovb0093;
struct UnkTileEventSet;
struct UnkMinimapCallback;
void fn_7100e9acd4(UnkMinimapOwner* self);
void fn_7100e98768(UnkMinimapOwner* self);
void fn_7100e96824(UnkMinimapSelf_le96824* self, bool add, CStrId* key);
void fn_7100e9af80(UnkSelf_b0200* self, UnkUsableInfo_b0200* info);
void fn_7100752d38(base::DeferredSet<UnkHintRef_ovb0093>* set, UnkHintRef_ovb0093* item);
void fn_7100eb41c8(base::DeferredSet<void>* set, void* item);
void fn_7100eb437c(base::DeferredSet<void>* set, void* item);
void fn_7100841270(void* target, void** slot);

extern UnkPropertyEx<> g_unk_71727ca150;  // the hidden icon kinds
extern UnkPropertyEx<> g_unk_71727ca1d0;  // the visit history
extern UnkPropertyEx<> g_unk_71727ca250;  // the tutorials
extern CType g_unk_71727cb7f0;
extern CType g_unk_71727cbbe8;
extern s32 g_unk_710164b8b4;
extern u8 g_unk_71729cdad0[] __attribute__((visibility("hidden")));
extern char g_unk_7172724df8[];
extern char g_unk_717272be00[];
extern UnkTileEventSet g_unk_7172795e08;
extern UnkMinimapCallback g_unk_71727cbd60;
extern UnkMinimapCallback g_unk_71727cbd78;

// Every kind made, with its name (two parallel arrays), destroyed at exit (fn_7100e7241c).
struct UnkKindRegistry_b0234 {
    CStrId** kinds;
    CStrId* ids;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    UnkKindRegistry_b0234()
        : kinds(nullptr), ids(nullptr), count(0), capacity(0), step(10), flags(0xe), allocator(GetDefaultAllocator()) {}
    ~UnkKindRegistry_b0234() asm("fn_7100e7241c");
};

inline UnkKindRegistry_b0234& KindRegistry_b0234() {
    static UnkKindRegistry_b0234 s_registry;
    return s_registry;
}

// The sets a callback registers with, by their out-of-line additions and removals.
struct UnkHintSet_le99ff8 {
    static void Add(void* set, void* item) {
        fn_7100752d38(static_cast<base::DeferredSet<UnkHintRef_ovb0093>*>(set), static_cast<UnkHintRef_ovb0093*>(item));
    }
    static void Remove(void* set, void* item) {
        fn_7100752ba8(static_cast<base::DeferredSet<UnkHintRef_ovb0093>*>(set), static_cast<UnkHintRef_ovb0093*>(item));
    }
};
struct UnkPlacedSet_le99ff8 {
    static void Add(void* set, void* item) { fn_71004f3cf0(static_cast<base::DeferredSet<void>*>(set), item); }
    static void Remove(void* set, void* item) { fn_71004f3ea4(static_cast<base::DeferredSet<void>*>(set), item); }
};
struct UnkModeSet_le99ff8 {
    static void Add(void* set, void* item) { fn_7100eb41c8(static_cast<base::DeferredSet<void>*>(set), item); }
    static void Remove(void* set, void* item) { fn_7100eb437c(static_cast<base::DeferredSet<void>*>(set), item); }
};
struct UnkSubAreaSet_le99ff8 {
    static void Add(void* set, void* item) { fn_71005c41bc(set, static_cast<UnkCallback_ac3184*>(item)); }
    static void Remove(void* set, void* item) { fn_71005c4828(set, static_cast<void**>(item)); }
};
struct UnkTileSet_le99ff8 {
    static void Add(void* set, void* item) {
        fn_71002b4538(static_cast<UnkLinkList*>(set), static_cast<UnkLinkList**>(item));
    }
    static void Remove(void* set, void* item) {
        fn_71002b46ec(static_cast<UnkLinkList*>(set), static_cast<UnkLinkList**>(item));
    }
};
struct UnkGunSet_le99ff8 {
    static void Add(void* set, void* item) { fn_7100841270(set, static_cast<void**>(item)); }
    static void Remove(void* set, void* item) { fn_7100840f50(set, static_cast<void**>(item)); }
};

// A callback bound to the owner: the set it is in, the object and the function.
struct UnkMinimapCallback_le99ff8 {
    base::DeferredSet<void>* set;
    void* object;
    void (*fn)(void*);

    // Moves the callback from the set it is in to `to`.
    template <class Set>
    void Register(void* to) {
        if (set) {
            Set::Remove(set, this);
            set = nullptr;
        }
        set = static_cast<base::DeferredSet<void>*>(to);
        Set::Add(to, this);
    }

    // The same, to one of the sets `owner` has.
    template <class Set, class Owner>
    void Register(Owner* owner, base::DeferredSet<void> Owner::*to) {
        if (set) {
            Set::Remove(set, this);
            set = nullptr;
        }
        set = &(owner->*to);
        Set::Add(&(owner->*to), this);
    }
};

// The sets of the managers the callbacks register with.
struct UnkGameManagerSets_le99ff8 {
    u8 pad_0x0[0x1ba8];
    base::DeferredSet<void> guns;  // 0x1ba8
    u8 pad_0x1c28[0x200];
    base::DeferredSet<void> placed;  // 0x1e28
};
static_assert(__builtin_offsetof(UnkGameManagerSets_le99ff8, placed) == 0x1e28, "layout");
struct UnkModeSets_le99ff8 {
    u8 pad_0x0[0x408];
    base::DeferredSet<void> modes;  // 0x408
};
struct UnkSubAreaSets_le99ff8 {
    u8 pad_0x0[0x9e0];
    base::DeferredSet<void> entered;  // 0x9e0
    base::DeferredSet<void> changed;  // 0xa60
};

struct UnkInputOwner_le99ff8 {
    u8 pad_0x0[0x1d8];
    UnkEnergyWaveTargetComp_b49* input;  // 0x1d8
};

// The input component of a component's actor.
static inline UnkEnergyWaveTargetComp_b49* InputOf(UnkBaseComponent* component) {
    return static_cast<UnkInputOwner_le99ff8*>(component->field_0x30)->input;
}

struct UnkPlayerInput_le99ff8 {
    u8 pad_0x0[0x1d8];
    UnkBaseComponent* input;  // 0x1d8
};

// The input listener's position in the owner, and the component it listens to.
struct UnkMinimapInput_le99ff8 {
    u8 listener[0x48];
    UnkBaseComponent* target;  // 0x48

    void SetTarget(UnkBaseComponent* to) {
        if (target) {
            if (target->field_0x30 && InputOf(target))
                fn_7100872908(InputOf(target), listener);
            target = nullptr;
        }
        if (to) {
            if (to->field_0x30 && InputOf(to))
                fn_7100872860(InputOf(to), listener);
            target = to;
        }
    }
};

// The scenarios visited (parallel arrays): each one's ids and words.
struct UnkHistory_le99ff8 {
    CRntVector<UnkIdWords_b0200>* values;
    void* keys;
    u32 count;
    u8 pad_0x14[0x14];
};

struct UnkMinimapManager_le99ff8 {
    u8 pad_0x0[0xac];
    f32 width;   // 0xac
    f32 height;  // 0xb0
    u8 pad_0xb4[0x110 - 0xb4];
    CStrId scenario;  // 0x110
    u8 pad_0x118[0xd63ce8 - 0x118];
    UnkMinimapRect bounds;  // 0xd63ce8
    u8 pad_0xd63cf8[0xd63ef0 - 0xd63cf8];
    UnkMinimapInput_le99ff8 input;  // 0xd63ef0
    u8 pad_0xd63f40[0xd63fd8 - 0xd63f40];
    UnkMinimapCallback_le99ff8 callbacks[20];  // 0xd63fd8
    u8 pad_0xd641b8[0x10];
    f32 shown_width;   // 0xd641c8
    f32 shown_height;  // 0xd641cc
    u8 pad_0xd641d0[0x38];
    CStrId used;  // 0xd64208, the usable to show
    u8 pad_0xd64210[0x90];
    UnkHistory_le99ff8 history;      // 0xd642a0
    base::UnkStrIdVec hidden_kinds;  // 0xd642c8
    u8 pad_0xd642f0[0x130];
    CRntVector<u32> tutorials;  // 0xd64420
};
static_assert(__builtin_offsetof(UnkMinimapManager_le99ff8, input) == 0xd63ef0, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_le99ff8, callbacks) == 0xd63fd8, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_le99ff8, used) == 0xd64208, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_le99ff8, hidden_kinds) == 0xd642c8, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_le99ff8, tutorials) == 0xd64420, "layout");

static inline const CGameBBPropID& DefId_le99ff8(UnkPropertyEx<>& def) {
    CGameBBPropID& qid = ItemQualifiedId(def);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(def), g_empty_str_id);
    return qid;
}

// The reflected types of the values read.
struct UnkBlackboardTag_le99ff8;
struct UnkHistoryTag_le99ff8;
struct UnkHiddenKindsTag_le99ff8;
struct UnkTutorialsTag_le99ff8;
template <>
struct base::reflection::UnkFieldTraits<UnkHistoryTag_le99ff8> {
    static const CType* type() { return &g_unk_71727cb7f0; }
};
template <>
struct base::reflection::UnkFieldTraits<UnkHiddenKindsTag_le99ff8> {
    static const CType* type() { return &g_type_CRntVector_CStrId; }
};
template <>
struct base::reflection::UnkFieldTraits<UnkTutorialsTag_le99ff8> {
    static const CType* type() { return &g_unk_71727cbbe8; }
};

// Reads the value `name` names in the blackboard section `section` into `out`; false when the section, the
// property or its value is missing.
template <class Tag>
static inline bool ReadValue_le99ff8(CBlackboard* blackboard, const CStrId& section, const CGameBBPropID& name,
                                     void* out) {
    CBlackboard::CSection* s = fn_7101047270(blackboard, section);
    return s && base::refl_GetKeyedValue<Tag>(reinterpret_cast<char*>(s),
                                              reinterpret_cast<const base::UnkStrIdMember*>(&name.id), out);
}

// Whether the blackboard section `section` holds a property named `name`.
static inline bool HasProperty_le99ff8(CBlackboard::CSection* section, const CStrId& name) {
    auto* properties = reinterpret_cast<base::UnkKeyedValueLookup<UnkBlackboardTag_le99ff8>*>(&section->data.properties);
    return properties->Find(reinterpret_cast<const base::UnkStrIdMember&>(name)) != properties->End();
}

// Whether the game's intro is on record.
static inline bool SeenIntro_le99ff8(CBlackboard* blackboard) {
    CBlackboard::CSection* section = fn_71010472e0(blackboard, static_cast<const CStrId&>(g_unk_71727c7fe8));
    return section && HasProperty_le99ff8(section, CStrId("LUA:CAVES_GAME_INTRO", true));
}

// Hides every icon kind.
static inline void HideEveryKind_le99ff8(base::UnkStrIdVec& hidden) {
    for (u64 i = 0; i < hidden.count; ++i)
        hidden.data[i].Reset();
    hidden.count = 0;
    UnkKindRegistry_b0234& registry = KindRegistry_b0234();
    for (CStrId **it = registry.kinds, **end = it + registry.count; it != end; ++it)
        hidden.PushBack(**it);
}

// Removes every entry named `id` from the list.
static inline void RemoveId_le99ff8(CRntVector<UnkIdWords_b0200>& list, const CStrId& id) {
    UnkIdWords_b0200* it = list.data;
    while (list.data + list.count != it) {
        if (it->data == id.data) {
            u32 index = it - list.data;
            fn_7100eb408c(&list, index);
            it = list.data + index;
        } else {
            ++it;
        }
    }
}

static inline UnkSubId_7100fc4b34 SubId_le99ff8(UnkMapNamedDef_b49& def, const CStrId& name) {
    if (!def.name.str || !def.name.str[0])
        fn_7100ae9d7c(&def.name, &def, base::global::CStrId::Empty());
    return fn_71003327a4(&def.name, &name);
}

// Stores the scenario's bounds in the minimap's section, unless the blackboard is locked.
static inline void StoreBounds_le99ff8(CBlackboard* blackboard, const UnkSubId_7100fc4b34& name, UnkMinimapRect* rect) {
    if (CBlackboard::CSection* section = fn_71010472e0(blackboard, g_unk_71727cc990)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue value;
            value.type = reinterpret_cast<const CType*>(g_type_base_spatial_CAABox2D);
            value.value = rect;
            fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(const_cast<CStrId*>(&name.id)), &value);
        }
    }
}

// The sub-area manager, created on first use.
static inline UnkSubAreaSets_le99ff8* SubAreaManager_le99ff8() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return reinterpret_cast<UnkSubAreaSets_le99ff8*>(manager);
}

void fn_7100e99ff8(UnkMinimapManager_le99ff8* self) {
    if (!fn_7100deabc4(g_unk_7101d47310))
        return;
    UnkMinimapOwner* owner = reinterpret_cast<UnkMinimapOwner*>(self);
    fn_7100e8efac(reinterpret_cast<UnkMinimapOwner_le8efac*>(self));

    CBlackboard* blackboard = &g_unk_7101d47310->field_0x968;
    fn_7100eb1824(reinterpret_cast<UnkIdValuesArrays*>(&self->history));
    ReadValue_le99ff8<UnkHistoryTag_le99ff8>(blackboard, g_unk_71727cc990, DefId_le99ff8(g_unk_71727ca1d0),
                                             &self->history);
    if (ReadValue_le99ff8<UnkHiddenKindsTag_le99ff8>(blackboard, g_unk_71727cc990, DefId_le99ff8(g_unk_71727ca150),
                                                     &self->hidden_kinds)) {
        fn_7100e9acd4(owner);
    } else if (!SeenIntro_le99ff8(blackboard)) {
        HideEveryKind_le99ff8(self->hidden_kinds);
        fn_7100e9acd4(owner);
    }
    self->tutorials.count = 0;
    ReadValue_le99ff8<UnkTutorialsTag_le99ff8>(blackboard, g_unk_71727cc990, DefId_le99ff8(g_unk_71727ca250),
                                               &self->tutorials);

    for (auto *list = self->history.values, *end = list + self->history.count; list != end; ++list)
        RemoveId_le99ff8(*list, g_unk_71727c8030);

    fn_7100e96c60(reinterpret_cast<UnkMinimapOwner_le96c60*>(owner), fn_7100de9bf8(g_unk_7101d47310));

    {
        UnkMinimapRect bounds = self->bounds;
        CBlackboard* current = &g_unk_7101d47310->field_0x968;
        StoreBounds_le99ff8(current, SubId_le99ff8(g_unk_71727c9e00, self->scenario), &bounds);
    }
    if (g_unk_710164b8b4 < 4)
        fn_7100e98768(owner);
    fn_7100e96824(reinterpret_cast<UnkMinimapSelf_le96824*>(self), false,
                  reinterpret_cast<CStrId*>(g_unk_71729cdad0));
    self->shown_width = self->width;
    self->shown_height = self->height;
    if (self->used.data != &g_string_pool->empty) {
        fn_7100e9af80(reinterpret_cast<UnkSelf_b0200*>(self), reinterpret_cast<UnkUsableInfo_b0200*>(&self->used));
        self->used.Reset();
    }

    UnkLinkGroup* usables = g_unk_7172753260.groups;
    self->callbacks[2].Register<UnkHintSet_le99ff8>(&usables[0]);
    self->callbacks[3].Register<UnkHintSet_le99ff8>(&usables[1]);
    self->callbacks[0].Register<UnkHintSet_le99ff8>(&usables[2]);
    self->callbacks[1].Register<UnkHintSet_le99ff8>(&usables[4]);
    u8* doors = reinterpret_cast<u8*>(&g_unk_7172731438);
    self->callbacks[4].Register<UnkHintSet_le99ff8>(doors + 0x180);
    self->callbacks[5].Register<UnkHintSet_le99ff8>(doors + 0x200);
    self->callbacks[7].Register<UnkHintSet_le99ff8>(&g_unk_7172731438.field_0x100);
    self->callbacks[6].Register<UnkHintSet_le99ff8>(doors);
    self->callbacks[8].Register<UnkHintSet_le99ff8>(&g_unk_7172732378);
    self->callbacks[9].Register<UnkHintSet_le99ff8>(g_unk_7172a09b98);
    self->callbacks[10].Register<UnkHintSet_le99ff8>(g_unk_717273fe60);
    self->callbacks[11].Register<UnkHintSet_le99ff8>(g_unk_7172724df8);
    self->callbacks[12].Register<UnkHintSet_le99ff8>(&g_unk_717272b660);
    self->callbacks[13].Register<UnkHintSet_le99ff8>(g_unk_717272be00);
    self->callbacks[14].Register<UnkHintSet_le99ff8>(g_unk_717272c9c0);
    self->callbacks[15].Register<UnkPlacedSet_le99ff8>(
        reinterpret_cast<UnkGameManagerSets_le99ff8*>(g_unk_7101d47310), &UnkGameManagerSets_le99ff8::placed);
    self->callbacks[16].Register<UnkModeSet_le99ff8>(
        reinterpret_cast<UnkModeSets_le99ff8*>(g_unk_7101d47310->field_0x608), &UnkModeSets_le99ff8::modes);
    reinterpret_cast<UnkMinimapCallback_le99ff8&>(g_unk_71727cbd60)
        .Register<UnkSubAreaSet_le99ff8>(SubAreaManager_le99ff8(), &UnkSubAreaSets_le99ff8::entered);
    reinterpret_cast<UnkMinimapCallback_le99ff8&>(g_unk_71727cbd78)
        .Register<UnkSubAreaSet_le99ff8>(SubAreaManager_le99ff8(), &UnkSubAreaSets_le99ff8::changed);
    self->callbacks[19].Register<UnkTileSet_le99ff8>(&g_unk_7172795e08);
    self->callbacks[18].Register<UnkGunSet_le99ff8>(
        reinterpret_cast<UnkGameManagerSets_le99ff8*>(g_unk_7101d47310), &UnkGameManagerSets_le99ff8::guns);

    self->input.SetTarget(reinterpret_cast<UnkPlayerInput_le99ff8*>(fn_7100dec788(g_unk_7101d47310))->input);
}
