// CCharClassTunnelTrapMorphballComponent's unit: closes the trap at once: resets its colliders, lowers the
// owner's shield, plays the close action, clears the navigation item and stores the "forced opened" flag in
// the current scenario's blackboard section.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CCharClassTunnelTrapMorphballComponent.h"
#include "game/CCollisionComponent.h"
#include "game/CForcedMovementAreaComponent.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CScenario.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU372.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "game/UnkActionSend.h"
#include "types.h"

using base::global::CStrId;

struct UnkWeakTarget;

struct UnkTunnelTrapCloseOwner_la44074 {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
    u8 pad_0x228[0x2a0 - 0x228];
    UnkCollisionContainer* collisions;  // 0x2a0
};

struct UnkTunnelTrapCloseValue_la44074 {
    UnkPropertyName name;
    u64 field_0x8;
};

struct UnkTunnelTrapClose_la44074 {
    u8 pad_0x0[0x30];
    UnkTunnelTrapCloseOwner_la44074* owner;  // 0x30
    u8 pad_0x38[0x8];
    u8 field_0x40[0x40];
    UnkTunnelTrapCloseValue_la44074* values;  // 0x80
    u64* keys;                                // 0x88
    u32 count;                                // 0x90

    // Where the property's value sits in the values (count when it has none).
    u64 IndexOf(const UnkProperty& property) const {
        u64 index = 0;
        u32 n = count;
        if (n) {
            const u64* list = keys;
            u64 key = (u64)property.name.data;
            for (; index != n; ++index) {
                if (list[index] == key)
                    break;
            }
        }
        return index;
    }
};

static inline void SetCollider(UnkCollisionContainer* collisions, const CStrId* name, bool enabled) {
    fn_7100d35a98(reinterpret_cast<UnkEntry*>(fn_71008640a4(collisions, name)), enabled);
}

// Stores `value` under `name` in `section` unless the blackboard is locked.
static inline void SetSectionBool(CBlackboard* blackboard, CBlackboard::CSection* section, UnkPropertyName* name,
                                  bool* value) {
    if (!blackboard->field_0xe8) {
        UnkTypedValue v;
        v.type = base::reflection::ValueType<bool>();
        v.value = value;
        fn_7100332c80(section, name, &v);
    }
}

void fn_7100a44074(UnkTunnelTrapMorphball* trap) {
    UnkTunnelTrapClose_la44074* self = reinterpret_cast<UnkTunnelTrapClose_la44074*>(trap);
    void* animation = self->owner->animation;
    void* target = fn_71002b3b84(reinterpret_cast<UnkWeakTarget*>(self->owner));
    if (!animation || !target)
        return;

    if (UnkCollisionContainer* collisions = self->owner->collisions) {
        fn_71008659c4(collisions, 0x10000, 0x10, self->field_0x40);
        SetCollider(collisions, &g_unk_717274a6e0[1], true);
        SetCollider(collisions, &g_unk_717274a6e0[0], false);
        if (UnkCollisionContainer* collisions = self->owner->collisions) {
            // The unit's three collider names in a row: the single one, then the pair.
            const CStrId* names = reinterpret_cast<const CStrId*>(&g_unk_717274a6d8);
            SetCollider(collisions, &names[2], false);
            SetCollider(collisions, &names[1], true);
            SetCollider(collisions, &names[0], false);
        }
    }
    if (UnkDoorLifeShield_b56* shield = fn_710030a820(reinterpret_cast<UnkDoorLifeOwner_b56*>(self->owner)))
        fn_71007e9ea0(shield, false);

    UnkSendAction(animation, 0x6909d27d2c787fba, 0xf4061ff25a2163d6, 0, base::global::timeline::AllLayers().bits);
    fn_71009c0f1c(target, 0x13ae275a1bcd6558);
    fn_71009c0974(target, false);

    UnkGameManager* manager = g_unk_7101d47310;
    CBlackboard* blackboard = &manager->field_0x968;
    CBlackboard::CSection* section = fn_71010472e0(blackboard, fn_71011a2fbc(manager->field_0x608));
    if (!section)
        return;
    u64 index = self->IndexOf(g_unk_717274a648);
    UnkTunnelTrapCloseValue_la44074* value = &self->values[index];
    bool opened = true;
    SetSectionBool(blackboard, section, &value->name, &opened);
}
