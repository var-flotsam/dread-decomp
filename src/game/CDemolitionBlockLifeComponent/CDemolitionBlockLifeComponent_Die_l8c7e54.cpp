// CDemolitionBlockLifeComponent unit (tools/tu_map.py unit 1374): the block's death. Raises its two scenario
// events, sends the "destroyed" id, makes the "_DEBRIS" colliders solid, stores the flag in the scenario's
// blackboard section, plays the destruction on the timeline and animation and listens for its end (or shows the
// model's debris parts when the owner has neither), raises "<name>_DemolitionBlock_Destroyed", then runs the
// base life component's handler.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/UnkStrIdTable.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/AnimationListener.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAbilityShinespark.h"
#include "game/CAnimationComponent.h"
#include "game/CBlackboard.h"
#include "game/CCollisionComponent.h"
#include "game/CCoreXAIComponent.h"
#include "game/CDemolitionBlockLifeComponent.h"
#include "game/CDropComponent.h"
#include "game/CInputComponent.h"
#include "game/CLifeComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CPowerBombBlockLifeComponent.h"
#include "game/CPullOffGrapplePointComponent.h"
#include "game/CScenario.h"
#include "game/CTimelineComponent.h"
#include "game/CWaterTriggerChangeComponent.h"
#include "game/TimelineListener.h"
#include "game/UnkActionSend.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU253.h"
#include "game/UnkTU341.h"
#include "game/UnkTU372.h"
#include "game/UnkTU883.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkTypedValue.h"
#include "game/UnkVec.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

extern "C" int sprintf(char* buf, const char* fmt, ...);

u32 fn_71008c9050(char* p0, char* p1);
u32 fn_71008c9068(char* p0, char* p1);

__attribute__((visibility("hidden"))) extern CStrId g_unk_7172730d48;

// The ids of the destruction: the animation's action and the timeline, then the two for a block destroyed by
// the object it is linked to.
extern const u64 g_unk_710164b008;
extern const u64 g_unk_710164b078;
extern const u64 g_unk_710164b070;
extern const u64 g_unk_710164b068;

struct UnkDemolitionPart_l8c7e54 {
    StringPoolEntry* name;
};

struct UnkDemolitionResource_l8c7e54;

static inline u32 PartCount(UnkDemolitionResource_l8c7e54* resource) {
    return fn_71001c1440(reinterpret_cast<UnkPowerBombPartList_ovb0127*>(resource));
}
static inline UnkDemolitionPart_l8c7e54* PartAt(UnkDemolitionResource_l8c7e54* resource, u32 index) {
    return reinterpret_cast<UnkDemolitionPart_l8c7e54*>(
        fn_71001c1450(reinterpret_cast<UnkPowerBombPartList_ovb0127*>(resource), index));
}

struct UnkDemolitionModelData_l8c7e54 {
    u8 pad_0x0[0x138];
    UnkDemolitionResource_l8c7e54* resource;  // 0x138
};

struct UnkDemolitionModel_l8c7e54 {
    u8 pad_0x0[0x50];
    UnkDemolitionModelData_l8c7e54* data;  // 0x50
};

struct UnkDemolitionOwner_l8c7e54 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
    u8 pad_0x38[0x220 - 0x38];
    void* animation;  // 0x220
    u8 pad_0x228[0x2a0 - 0x228];
    UnkPowerBombColliders_ovb0127* colliders;  // 0x2a0
    u8 pad_0x2a8[0x2e8 - 0x2a8];
    UnkTimelineComponent* timeline;  // 0x2e8
};

static inline UnkDemolitionModel_l8c7e54* ModelOf(UnkDemolitionOwner_l8c7e54* owner) {
    return reinterpret_cast<UnkDemolitionModel_l8c7e54*>(
        fn_7100233684(reinterpret_cast<UnkStruct_7100233684*>(owner)));
}

// Whether the name contains `str` (an empty name doesn't); reading it counts a use of the string.
static inline bool NameHas(StringPoolEntry* const& name, const char* str) {
    ++name->reads;
    if (name == &g_string_pool->empty)
        return false;
    return CRntString_Contains(&name->String(), str);
}

// Stores the bool at `value` under `name` in the blackboard section `section` names (unless the
// blackboard is locked).
static inline void SetSectionBool(CBlackboard* blackboard, const CStrId& section, UnkPropertyName* name, bool* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = value;
            fn_7100332c80(s, name, &v);
        }
    }
}

// Listens to the owner's timeline component.
struct UnkDemolitionTimelineListener_l8c7e54 {
    void* vtable;
    void* context;                    // 0x8
    u32 (*callback)(char*, char*);  // 0x10
    UnkRefPtr timeline;               // 0x18

    void Detach() {
        if (UnkRefObject* handle = timeline.ptr) {
            if (UnkWeakTarget* target = static_cast<WeakHandle*>(handle)->target)
                fn_7100a2d4d0(target, this);
            ResetRef(&timeline.ptr);
        }
    }
    void Attach(UnkTimelineComponent* component) {
        Detach();
        if (component) {
            UnkWeakRef* ref = reinterpret_cast<UnkWeakRef*>(&timeline);
            fn_710082efe8(component, &ref->handle);
            fn_7100a2d4c8(ref->handle ? ref->handle->target : nullptr, this);
        }
    }
};

// Listens to the owner's animation component.
struct UnkDemolitionAnimationListener_l8c7e54 {
    void* vtable;
    void* context;                    // 0x8
    u32 (*callback)(char*, char*);  // 0x10
    UnkRefPtr component;              // 0x18

    void Detach() {
        if (UnkRefObject* handle = component.ptr) {
            if (UnkWeakTarget* target = static_cast<WeakHandle*>(handle)->target)
                fn_710117b3f0(target, this);
            ResetRef(&component.ptr);
        }
    }
    void Attach(UnkWeakTarget* animation) {
        Detach();
        if (animation) {
            UnkWeakRef* ref = reinterpret_cast<UnkWeakRef*>(&component);
            fn_7100316018(animation, ref);
            fn_710117b3e8(ref->handle ? ref->handle->target : nullptr, this);
        }
    }
};

// Shows the model's "_DEBRIS" parts and hides the others (but "Root"); whether it has any.
static inline bool ShowDebris_l8c7e54(UnkDemolitionOwner_l8c7e54* owner) {
    bool shown = false;
    if (UnkDemolitionModel_l8c7e54* model = ModelOf(owner)) {
        if (UnkDemolitionModelData_l8c7e54* data = model->data) {
            for (u32 i = 0; i < PartCount(data->resource); ++i) {
                UnkDemolitionPart_l8c7e54* part = PartAt(data->resource, i);
                if (NameHas(part->name, "_DEBRIS")) {
                    u64 key = part->name->Key();
                    fn_7101172764(reinterpret_cast<UnkFlagTarget*>(model), reinterpret_cast<const char*>(&key));
                    shown = true;
                } else if (!NameHas(part->name, "Root")) {
                    u64 key = part->name->Key();
                    fn_7101172780(reinterpret_cast<UnkFlagTarget*>(model), reinterpret_cast<const char*>(&key));
                }
            }
        }
    }
    return shown;
}

// Plays a timeline on every layer, at once.
static inline void PlaySequence_l8c7e54(UnkTimelineComponent* timeline, const u64* id) {
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, id, &mask.id, false, -1.0f);
}

struct UnkDemolitionEvents_l8c7e54 {
    u8 pad_0x0[0x140];
    CStrId first;   // 0x140
    CStrId second;  // 0x148
};

struct UnkDemolitionHit_l8c7e54 {
    u8 pad_0x0[0x10];
    WeakHandle* source;  // 0x10
};

struct UnkDemolitionLife_l8c7e54 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkDemolitionOwner_l8c7e54* owner;  // 0x30
    u8 pad_0x38[0x268 - 0x38];
    UnkStrIdTable properties;             // 0x268
    UnkDemolitionEvents_l8c7e54* events;  // 0x290
    u8 pad_0x298[0x310 - 0x298];
    UnkDemolitionTimelineListener_l8c7e54 timeline_listener;    // 0x310
    UnkDemolitionAnimationListener_l8c7e54 animation_listener;  // 0x330
    UnkHitInfo_A5_b63* info;                                    // 0x350
    u8 pad_0x358[0x3b0 - 0x358];
    u8 link_source[0x28];  // 0x3b0
    s32 link_state;        // 0x3d8
    base::CountedRef link;  // 0x3e0
    u8 targets[0x8];        // 0x3e8

    // The object the block is linked to, its handle fetched on first use.
    UnkWeakTarget* Linked() {
        if (link_state == 1) {
            {
                UnkRefPtr fetched = fn_710023b580(link_source);
                fn_7100234f78(&link, reinterpret_cast<const base::CountedRef*>(&fetched));
            }
            link_state = 2;
        }
        WeakHandle* handle = reinterpret_cast<WeakHandle*>(link.ptr);
        return handle ? handle->target : nullptr;
    }
    // The object the last hit came from.
    UnkWeakTarget* HitSource() const {
        WeakHandle* handle = reinterpret_cast<const UnkDemolitionHit_l8c7e54*>(info)->source;
        return handle ? handle->target : nullptr;
    }
};
static_assert(__builtin_offsetof(UnkDemolitionLife_l8c7e54, info) == 0x350, "layout");
static_assert(__builtin_offsetof(UnkDemolitionLife_l8c7e54, link) == 0x3e0, "layout");

// The two ids of a destruction: the animation's action and the timeline.
struct UnkDemolitionIds_l8c7e54 {
    const u64* action;
    const u64* sequence;
    UnkDemolitionIds_l8c7e54(const u64* action_id, const u64* sequence_id) : action(action_id), sequence(sequence_id) {}
};

// The second pair for a block that the object it is linked to destroyed, else the first.
static inline UnkDemolitionIds_l8c7e54 ChooseIds_l8c7e54(UnkDemolitionLife_l8c7e54* self) {
    UnkWeakTarget* linked = self->Linked();
    if (linked && linked == self->HitSource())
        return {&g_unk_710164b070, &g_unk_710164b068};
    return {&g_unk_710164b008, &g_unk_710164b078};
}

// The sub-area manager, created on first use.
static inline UnkManager* Manager_l8c7e54() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return manager;
}

void fn_71008c7e54(UnkDemolitionLife_l8c7e54* self, u32 kind, UnkHitInfo_A5_b63* info) {
    if (self->events->first.data != &g_string_pool->empty && self->events->second.data != &g_string_pool->empty)
        fn_7100e03a78(g_unk_7101d47310, &self->events->first);
    if (self->events->second.data != &g_string_pool->empty) {
        UnkVec vec;
        vec.field_0x0 = 0;
        vec.field_0x4 = 0;
        vec.field_0x8 = 0;
        fn_7100e038b0(g_unk_7101d47310, &self->events->second, &vec, 0);
    }

    if (char* object = fn_71005c1008(reinterpret_cast<u64>(self->owner)))
        fn_7100a68480(reinterpret_cast<UnkWaterTriggerChange_la68480*>(object), true);
    if (void* target = fn_71002b3b84(reinterpret_cast<UnkWeakTarget*>(self->owner)))
        fn_71009c0f1c(target, g_unk_7172730d48.data->Key());

    if (UnkPowerBombColliders_ovb0127* colliders = self->owner->colliders) {
        for (u32 i = 0; i < colliders->count; ++i) {
            UnkPowerBombCollider_ovb0127* collider = fn_710086420c(colliders, i);
            UnkPowerBombNameEntry_ovb0127* const& name = collider->name;
            ++name->uses;
            bool debris;
            if (name != reinterpret_cast<UnkPowerBombNameEntry_ovb0127*>(&g_string_pool->empty) &&
                CRntString_Contains(&name->buffer, "_DEBRIS"))
                debris = true;
            else
                debris = false;
            fn_7100d35a98(reinterpret_cast<UnkEntry*>(collider), debris);
        }
    }

    {
        UnkGameManager* manager = g_unk_7101d47310;
        CBlackboard* blackboard = &manager->field_0x968;
        CStrId section_id = fn_71011a2fbc(manager->field_0x608);
        u64 index = 0;
        u32 count = self->properties.count;
        if (count) {
            CStrId* keys = self->properties.keys;
            StringPoolEntry* key = g_unk_7172730c98.name.data;
            for (; index != count; ++index) {
                if (keys[index].data == key)
                    break;
            }
        }
        UnkStrIdTableValue* values = self->properties.values;
        bool dead = true;
        SetSectionBool(blackboard, section_id, reinterpret_cast<UnkPropertyName*>(&values[index].id), &dead);
    }

    UnkTimelineComponent* timeline = self->owner->timeline;
    void* animation = self->owner->animation;
    if (timeline || animation) {
        self->info = info;
        UnkDemolitionIds_l8c7e54 ids = ChooseIds_l8c7e54(self);
        bool has_sequence = timeline && fn_7100a2c13c(timeline, ids.sequence);
        bool has_action = animation && fn_7101176e78(static_cast<UnkStruct_7101176ea8*>(animation),
                                                     reinterpret_cast<void*>(*ids.action), nullptr);
        if (has_sequence) {
            PlaySequence_l8c7e54(timeline, ids.sequence);
            self->timeline_listener.context = self;
            self->timeline_listener.callback = fn_71008c9050;
            self->timeline_listener.Attach(timeline);
        }
        if (has_action) {
            UnkSendAction(animation, *ids.action, 0xf4061ff25a2163d6, 1, base::global::timeline::AllLayers().bits);
            if (!has_sequence) {
                self->animation_listener.context = self;
                self->animation_listener.callback = fn_71008c9068;
                self->animation_listener.Attach(static_cast<UnkWeakTarget*>(animation));
            }
        }
    } else {
        // The entity stays while its debris shows or its object is still found.
        bool keep = ShowDebris_l8c7e54(self->owner);
        if (fn_71005c1008(reinterpret_cast<u64>(self->owner)))
            keep = true;
        if (!keep) {
            fn_7100232864(reinterpret_cast<UnkEntityState*>(self->owner), false);
            if (char* drop = fn_71004dad10(reinterpret_cast<UnkActor*>(self->owner))) {
                if (self->info) {
                    fn_71007c1ce0(drop, self->info);
                    self->info = nullptr;
                }
            }
            fn_7100874460(self->targets, reinterpret_cast<UnkWeakTarget**>(&self->owner));
        }
    }

    char name[0x80];
    sprintf(name, "%s%s", self->owner->name.Text(), "_DemolitionBlock_Destroyed");
    {
        UnkManager* manager = Manager_l8c7e54();
        CStrId destroyed(name, true);
        fn_7100eea3fc(manager, &destroyed, true, false);
    }
    fn_710116064c(reinterpret_cast<UnkLifeBase_A5_b63*>(self), kind, info);
}
