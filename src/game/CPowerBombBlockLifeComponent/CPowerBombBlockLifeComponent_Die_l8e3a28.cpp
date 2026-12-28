// CPowerBombBlockLifeComponent's unit (tools/tu_map.py): the block's death. Sends the "destroyed" id,
// makes the "_BREAK" colliders solid, stores "Dead" in the scenario's blackboard section, plays the
// break on the timeline and animation (or breaks the model's parts when neither plays it), then runs
// the base life component's handler.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdTable.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CAnimationComponent.h"
#include "game/CCollisionComponent.h"
#include "game/CLifeComponent.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CPowerBombBlockLifeComponent.h"
#include "game/CScenario.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU372.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkTypedValue.h"
#include "game/UnkActionSend.h"
#include "types.h"

using base::global::CStrId;

struct UnkWeakTarget;

__attribute__((visibility("hidden"))) extern const u64 g_unk_710164b1a0;

struct UnkPowerBombDieOwner_l8e3a28 {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
    u8 pad_0x228[0x2a0 - 0x228];
    UnkPowerBombColliders_ovb0127* colliders;  // 0x2a0
    u8 pad_0x2a8[0x2e8 - 0x2a8];
    UnkTimelineComponent* timeline;  // 0x2e8
};

struct UnkPowerBombBlockLifeDie_l8e3a28 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkPowerBombDieOwner_l8e3a28* owner;  // 0x30
    u8 pad_0x38[0x250 - 0x38];
    UnkStrIdTable properties;  // 0x250
};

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

void fn_71008e3a28(UnkPowerBombBlockLifeDie_l8e3a28* self, u32 kind, UnkHitInfo_A5_b63* info) {
    if (void* target = fn_71002b3b84(reinterpret_cast<UnkWeakTarget*>(self->owner)))
        fn_71009c0f1c(target, g_unk_7172732638.data->Key());

    if (UnkPowerBombColliders_ovb0127* colliders = self->owner->colliders) {
        for (u32 i = 0; i < colliders->count; ++i) {
            UnkPowerBombCollider_ovb0127* collider = fn_710086420c(colliders, i);
            UnkPowerBombNameEntry_ovb0127* const& name = collider->name;
            ++name->uses;
            bool broken;
            if (name != reinterpret_cast<UnkPowerBombNameEntry_ovb0127*>(&g_string_pool->empty) &&
                CRntString_Contains(&name->buffer, "_BREAK"))
                broken = true;
            else
                broken = false;
            fn_7100d35a98(reinterpret_cast<UnkEntry*>(collider), broken);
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
            base::global::StringPoolEntry* key = g_unk_71727325b0.name.data;
            for (; index != count; ++index) {
                if (keys[index].data == key)
                    break;
            }
        }
        UnkStrIdTableValue* values = self->properties.values;
        bool dead = true;
        SetSectionBool(blackboard, section_id, reinterpret_cast<UnkPropertyName*>(&values[index].id), &dead);
    }

    // Play the break on the owner's timeline and animation; break the model's parts when neither plays it.
    UnkTimelineComponent* timeline = self->owner->timeline;
    void* animation = self->owner->animation;
    bool played = false;
    if (timeline || animation) {
        if (timeline) {
            base::reflection::UnkReflTypeIdArg mask;
            mask.id = base::global::timeline::AllLayers().bits;
            fn_7100a2cb7c(timeline, &g_unk_710164b1a0, &mask.id, false, -1.0f);
        }
        const u64 hash = 0xc567047b7a4bf0cf;
        if (animation &&
            fn_7101176e78(static_cast<UnkStruct_7101176ea8*>(animation), reinterpret_cast<void*>(hash), nullptr)) {
            UnkSendAction(animation, hash, 0xf4061ff25a2163d6, 1, base::global::timeline::AllLayers().bits);
            played = true;
        } else if (timeline && fn_7100a2c13c(timeline, &g_unk_710164b1a0)) {
            played = true;
        }
    }
    if (!played)
        CPowerBombBlockLifeComponent_SwitchModelToBreakParts(reinterpret_cast<UnkPowerBombBlockLifeParts_ovb0127*>(self));
    fn_710116064c(reinterpret_cast<UnkLifeBase_A5_b63*>(self), kind, info);
}
