// CDemolitionBlockLifeComponent unit (tools/tu_map.py unit 1374): the destruction handler. Hides the
// intact block's camera effect, flags the "_DEBRIS" colliders, writes the destroyed flag to the blackboard,
// plays the destroy action on the owner's timeline and animation (or toggles the model's parts when it
// has neither), then raises "<name>_DemolitionBlock_Destroyed" and runs the base handler.
// Names and layouts are placeholders.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CAbilityShinespark.h"
#include "game/CCoreXAIComponent.h"
#include "game/CInputComponent.h"
#include "base/UnkRefHandle.h"
#include "game/UnkActor.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkTU1730.h"
#include "game/CBlackboard.h"
#include "game/CCollisionComponent.h"
#include "game/CDemolitionBlockLifeComponent.h"
#include "game/CDropComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CScenario.h"
#include "game/CTimelineComponent.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU253.h"
#include "game/UnkTU341.h"
#include "game/UnkTU372.h"
#include "game/UnkTU883.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTypedValue.h"
#include "game_s2/UnkWeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

struct UnkPowerBombCollider_ovb0127;
struct UnkPowerBombColliders_ovb0127;
struct UnkPowerBombPartList_ovb0127;
struct UnkPowerBombPart_ovb0127;
struct UnkHitInfo_A5_b63;

void fn_7100a68480(char* object, bool flag);
void fn_7100a2d4c8(void* target, void* link);
void fn_710082efe8(void* owner, void* slot);
void fn_710116064c(void* self, s32 state, void* info);
u32 fn_71008c9050(char* p0, char* p1);
u32 fn_71008c9068(char* p0, char* p1);
extern const u64 g_unk_710164b008 __attribute__((visibility("hidden")));
extern const u64 g_unk_710164b078 __attribute__((visibility("hidden")));
extern const u64 g_unk_710164b070 __attribute__((visibility("hidden")));
extern const u64 g_unk_710164b068 __attribute__((visibility("hidden")));
extern const char g_unk_710164b958[] __attribute__((visibility("hidden")));
extern "C" int sprintf(char* buf, const char* fmt, ...);
extern StringPoolEntry* g_unk_7172730d48 __attribute__((visibility("hidden")));

struct UnkZeroVec {
    u64 a;
    u32 b;
};

struct UnkDemolitionEvents {
    u8 pad_0x0[0x140];
    StringPoolEntry* first;   // 0x140
    StringPoolEntry* second;  // 0x148
};

struct UnkDemolitionLink_l8c7e54 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Release();  // 0x10
    u32 ref_count;           // 0x8
    void* owner;             // 0x10
};

struct UnkDemolitionPart_l8c7e54 {
    StringPoolEntry* name;
};

struct UnkDemolitionModelResource_l8c7e54 {
    u8 pad_0x0[0x8];
};

struct UnkDemolitionModelData_l8c7e54 {
    u8 pad_0x0[0x138];
    UnkPowerBombPartList_ovb0127* parts;  // 0x138
};

struct UnkDemolitionModel_l8c7e54 {
    u8 pad_0x0[0x50];
    UnkDemolitionModelData_l8c7e54* data;  // 0x50
};

struct UnkDemolitionCollider_l8c7e54 {
    u8 pad_0x0[0x20];
    StringPoolEntry* name;  // 0x20
};

struct UnkDemolitionOwner_l8c7e54 {
    u8 pad_0x0[0x30];
    StringPoolEntry* name;  // 0x30
    u8 pad_0x38[0x220 - 0x38];
    void* animation;  // 0x220
    u8 pad_0x228[0x2a0 - 0x228];
    UnkCollisionContainer* colliders;  // 0x2a0
    u8 pad_0x2a8[0x2e8 - 0x2a8];
    void* timeline;  // 0x2e8
};

struct UnkDemolitionName {
    CStrId id;
    u64 field_0x8;
};

struct UnkDemolitionLife_l8c7e54 {
    u8 pad_0x0[0x30];
    UnkDemolitionOwner_l8c7e54* owner;  // 0x30
    u8 pad_0x38[0x268 - 0x38];
    UnkDemolitionName* names;  // 0x268
    u64* keys;      // 0x270
    u32 key_count;  // 0x278
    u8 pad_0x27c[0x290 - 0x27c];
    UnkDemolitionEvents* events;  // 0x290
    u8 pad_0x298[0x310 - 0x298];
    u8 timeline_listener[0x18];                // 0x310
    UnkDemolitionLink_l8c7e54* timeline_link;  // 0x328
    u8 pad_0x330[0x350 - 0x330];
    void* hit;  // 0x350
    u8 pad_0x358[0x3b0 - 0x358];
    u8 link_callbacks[0x28];  // 0x3b0
    s32 link_state;           // 0x3d8
    u8 pad_0x3dc[0x4];
    UnkDemolitionLink_l8c7e54* link_handle;  // 0x3e0
    u8 pad_0x3e8[0x8];
};

static inline bool NameHas(StringPoolEntry* const& name, const char* str) {
    ++name->reads;
    if (name == &g_string_pool->empty)
        return false;
    return CRntString_Contains(&name->String(), str);
}

static inline void DropLink(UnkDemolitionLink_l8c7e54*& link) {
    if (link && --link->ref_count == 0)
        link->Release();
}

void fn_71008c7e54(UnkDemolitionLife_l8c7e54* self, s32 state, void* info) {
    UnkDemolitionEvents* events = self->events;
    if (events->first != &g_string_pool->empty && events->second != &g_string_pool->empty)
        fn_7100e03a78(g_unk_7101d47310, &events->first);
    events = self->events;
    if (events->second != &g_string_pool->empty) {
        UnkZeroVec vec;
        vec.a = 0;
        vec.b = 0;
        fn_7100e038b0(g_unk_7101d47310, &events->second, reinterpret_cast<UnkVec*>(&vec), 0);
    }

    if (char* object = fn_71005c1008(reinterpret_cast<u64>(self->owner)))
        fn_7100a68480(object, true);
    if (void* object = fn_71002b3b84(reinterpret_cast<UnkWeakTarget*>(self->owner)))
        fn_71009c0f1c(object, g_unk_7172730d48->Key());

    if (UnkCollisionContainer* colliders = self->owner->colliders) {
        for (u32 i = 0; i < colliders->records.count; ++i) {
            auto* collider = reinterpret_cast<UnkDemolitionCollider_l8c7e54*>(
                fn_710086420c(reinterpret_cast<UnkPowerBombColliders_ovb0127*>(colliders), i));
            StringPoolEntry* const& name = collider->name;
            ++name->reads;
            bool debris;
            if (name != &g_string_pool->empty && CRntString_Contains(&name->String(), "_DEBRIS"))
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
    for (u32 n = self->key_count; index != n; ++index)
        if (self->keys[index] == reinterpret_cast<u64>(g_unk_7172730c98.name.data))
            break;
    UnkDemolitionName* name = &self->names[index];
    bool flag = true;
    if (CBlackboard::CSection* section = fn_71010472e0(blackboard, section_id)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = &flag;
            fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(name), &v);
        }
    }
    }

    UnkDemolitionOwner_l8c7e54* owner = self->owner;
    void* timeline = owner->timeline;
    void* animation = owner->animation;
    if (timeline || animation) {
        self->hit = info;
        if (self->link_state == 1) {
            {
                UnkRefPtr ref = fn_710023b580(self->link_callbacks);
                fn_7100234f78(reinterpret_cast<base::UnkRefHandle*>(&self->link_handle),
                              reinterpret_cast<const base::UnkRefHandle*>(&ref));
            }
            self->link_state = 2;
        }
        const u64* id_a = &g_unk_710164b008;
        const u64* id_b = &g_unk_710164b078;
        UnkDemolitionLink_l8c7e54* link = self->link_handle;
        if (link && link->owner && self->hit && static_cast<UnkDemolitionLink_l8c7e54*>(self->hit)->owner &&
            link->owner == static_cast<UnkDemolitionLink_l8c7e54*>(self->hit)->owner) {
            id_a = &g_unk_710164b070;
            id_b = &g_unk_710164b068;
        }
        bool has_timeline = timeline && fn_7100a2c13c(static_cast<UnkTimelineComponent*>(timeline), id_b);
        bool has_animation = animation && fn_7101176e78(static_cast<UnkStruct_7101176ea8*>(animation),
                                                          const_cast<u64*>(id_a), nullptr);
        if (has_timeline) {
            u32 type_id = base::reflection::UnkReflTypeId<base::reflection::UnkReflTypeIdTag>::id();
            fn_7100a2cb7c(static_cast<UnkTimelineComponent*>(timeline), id_b, &type_id, false, -1.0f);
            *reinterpret_cast<void**>(&self->timeline_listener[8]) = self;
            *reinterpret_cast<void**>(&self->timeline_listener[16]) = reinterpret_cast<void*>(fn_71008c9050);
            if (self->timeline_link) {
                if (self->timeline_link->owner)
                    fn_7100a2d4d0(self->timeline_link->owner, self->timeline_listener);
                DropLink(self->timeline_link);
                self->timeline_link = nullptr;
            }
            if (timeline) {
                fn_710082efe8(timeline, &self->timeline_link);
                fn_7100a2d4c8(self->timeline_link ? self->timeline_link->owner : nullptr, self->timeline_listener);
            }
        }
        if (has_animation) {
            base::reflection::UnkReflTypeIdArg mode;
            mode.id = 1;
            base::reflection::UnkReflTypeIdArg arg;
            arg.id = base::reflection::UnkReflTypeId<base::reflection::UnkReflTypeIdTag>::id();
            CAnimationComponent_SendActionToTrack(animation, *id_a, 0xf4061ff25a2163d6, &mode, g_unk_710164b958,
                                                  &g_unk_7172769740, &arg);
        }
    } else {
        bool found = false;
        auto* model = reinterpret_cast<UnkDemolitionModel_l8c7e54*>(
            fn_7100233684(reinterpret_cast<UnkStruct_7100233684*>(owner)));
        if (model && model->data) {
            UnkDemolitionModelData_l8c7e54* data = model->data;
            for (u32 i = 0; i < fn_71001c1440(data->parts); ++i) {
                auto* part = reinterpret_cast<UnkDemolitionPart_l8c7e54*>(fn_71001c1450(data->parts, i));
                if (NameHas(part->name, "_DEBRIS")) {
                    u64 key = part->name->Key();
                    fn_7101172764(reinterpret_cast<UnkFlagTarget*>(model), reinterpret_cast<const char*>(&key));
                    found = true;
                } else if (!NameHas(part->name, "Root")) {
                    u64 key = part->name->Key();
                    fn_7101172780(reinterpret_cast<UnkFlagTarget*>(model), reinterpret_cast<const char*>(&key));
                }
            }
        }
        if (!found && !fn_71005c1008(reinterpret_cast<u64>(self->owner))) {
            fn_7100232864(reinterpret_cast<UnkEntityState*>(self->owner), false);
            if (fn_71004dad10(reinterpret_cast<UnkActor*>(self->owner)) && self->hit) {
                fn_71007c1ce0(fn_71004dad10(reinterpret_cast<UnkActor*>(self->owner)),
                              static_cast<UnkHitInfo_A5_b63*>(self->hit));
                self->hit = nullptr;
            }
            fn_7100874460(reinterpret_cast<char*>(self) + 0x3e8, reinterpret_cast<UnkWeakTarget**>(&self->owner));
        }
    }

    char buffer[0x80];
    StringPoolEntry* owner_name = self->owner->name;
    ++owner_name->reads;
    sprintf(buffer, "%s%s", owner_name->string.data ? owner_name->string.data : g_empty_text,
            "_DemolitionBlock_Destroyed");
    UnkManager* events_manager = g_unk_7101d47360;
    if (!events_manager) {
        events_manager = static_cast<UnkManager*>(fn_71000839a0(0xae8, 0x3f));
        fn_7100ee1f34(events_manager);
        g_unk_7101d47360 = events_manager;
    }
    CStrId destroyed(buffer, true);
    fn_7100eea3fc(events_manager, &destroyed, true, false);
    fn_710116064c(self, state, info);
}
