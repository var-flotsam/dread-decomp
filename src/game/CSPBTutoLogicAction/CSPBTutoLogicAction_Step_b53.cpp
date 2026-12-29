// CSPBTutoLogicAction unit (tools/tu_map.py, the name from reflection): the action's step. After the base
// step (fn_7100a55ac0) it resolves its first actor reference (+0x20); when that names an actor, the
// handle slot at +0x198 is moved to the actor's +0x68 list of its fn_71005012bc component; otherwise
// the second reference (+0x60) names a central unit whose linked entity (+0x6d8, its +0x10) gives the
// value at +0x1b0 and the component instead. Then both references are copied into the embedded
// CSPRTutoLogicAction-like object at +0xa0 (its references at +0x10 and +0x50), which runs its own step
// (fn_7100a53778).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/ErasedValueVector.h"
#include "base/CountedRef.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CEmmyWakeUpComponent.h"
#include "game/CGameLink.h"
#include "game/CSpawnPointComponent.h"
#include "game/UnkSPRTutoLogicAction.h"
#include "game/UnkTU811.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CHeatableShieldComponent.h"
#include "types.h"

void fn_7100a55ac0(void* self, void* arg);

struct UnkTutoHandle;

struct UnkRefl_fn_71005012bc;
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_71005012bc>(void*);

struct UnkCentralUnitProto;

void fn_7100a53778(void* self, void* arg);

static inline void CopyLink(CGameLink<CActor>& link, CGameLink<CActor>& other) {
    const base::CountedRef* from = &other.handle;
    fn_7100234f78(&link.handle, from);
    link.state = other.state;
    fn_710023b29c(&link.path, &other.path);
}

// Takes copies of both references, then runs the action's step.
static inline void Run(UnkSPRTutoLogicAction_b52& action, CGameLink<CActor>& a, CGameLink<CActor>& b, void* arg) {
    CopyLink(action.wpCentralUnitDoor, a);
    CopyLink(action.wpCentralUnit, b);
    fn_7100a53778(&action, arg);
}

// Keeps the unit's test after the link's.
static inline char* Pin(char* p) {
    asm("" : "+r"(p));
    return p;
}

struct UnkSPBTutoAction_b53 {
    void* vtable;
    u8 pad_0x8[0x18];
    CGameLink<CActor> wpCentralUnitDoor;  // 0x20
    CGameLink<CActor> wpCentralUnit;      // 0x60
    UnkSPRTutoLogicAction_b52 inner;  // 0xa0, the embedded action
    u8 pad_0x190[0x8];
    UnkTutoHandle* slot;  // 0x198
    u8 pad_0x1a0[0x10];
    void* field_0x1b0;

    // Moves the handle slot to the component's +0x68 list.
    void Attach(CHeatableShieldComponent* comp) {
        if (slot) {
            fn_7100565ef0(slot, &slot);
            slot = nullptr;
        }
        slot = reinterpret_cast<UnkTutoHandle*>(&comp->on_shield_broken);
        fn_7100565d38(slot, &slot);
    }
};

struct UnkSPBTutoEntity_b53 {
    u8 pad_0x0[0x278];
    void* field_0x278;  // 0x278
};

struct UnkSPBTutoLink_b53 {
    u8 pad_0x0[0x10];
    UnkSPBTutoEntity_b53* field_0x10;  // 0x10
};

struct UnkSPBTutoUnit_b53 {
    u8 pad_0x0[0x6d8];
    UnkSPBTutoLink_b53* field_0x6d8;  // 0x6d8
};

// Resolves the reference and gives the actor it names, or null.
static inline void* ResolveActor(CGameLink<CActor>& ref) {
    CSpawnPointComponent::ResolveLink(ref);
    return ref.Target();
}

void CSPBTutoLogicAction_ResolveCentralUnitLinksAndRunSPRTuto(UnkSPBTutoAction_b53* self, void* arg) {
    fn_7100a55ac0(self, arg);
    if (ResolveActor(self->wpCentralUnitDoor) != nullptr) {
        if (auto* comp = reinterpret_cast<CHeatableShieldComponent*>(
                base::reflection::refl_FindTyped<UnkRefl_fn_71005012bc>(ResolveActor(self->wpCentralUnitDoor))))
            self->Attach(comp);
    } else if (ResolveActor(self->wpCentralUnit) != nullptr) {
        UnkSPBTutoUnit_b53* unit = reinterpret_cast<UnkSPBTutoUnit_b53*>(fn_71007d74b0(ResolveActor(self->wpCentralUnit)));
        UnkSPBTutoLink_b53* link = unit->field_0x6d8;
        if (link && Pin(reinterpret_cast<char*>(unit))) {  // the link is read before the unit is tested
            UnkSPBTutoEntity_b53* entity = link->field_0x10;
            if (entity) {
                self->field_0x1b0 = entity->field_0x278;
                if (auto* comp = reinterpret_cast<CHeatableShieldComponent*>(
                        base::reflection::refl_FindTyped<UnkRefl_fn_71005012bc>(entity)))
                    self->Attach(comp);
            }
        }
    }
    Run(self->inner, self->wpCentralUnitDoor, self->wpCentralUnit, arg);
}
