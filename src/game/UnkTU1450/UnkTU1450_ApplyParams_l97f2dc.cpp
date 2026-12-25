// Unit 1450: reads the movement params held by a reflected value, releases the grapple beam gun's hooked
// object, and hands the params to the state they name before switching the component's state machine to it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CGrappleBeamComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSmOwner_b60.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflValue;

void fn_7100818ab8(UnkSmOwner_b60<0x480>* self);

struct UnkGrappleMovement_l99a51c;
void fn_710099a51c(UnkGrappleMovement_l99a51c* self);

// CSamusMovementState::CParams, as far as this function reads it.
struct UnkParams_l97f2dc {
    virtual const CType* GetDynamicClass();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetStateId();
};

struct UnkState_l97f2dc : base::UnkUpdatedState {
    virtual void vf_0x28();
    virtual void SetParams(UnkParams_l97f2dc* params);  // 0x30
};

struct UnkStates_l97f2dc : base::UnkUpdatedStateMachine<UnkState_l97f2dc, 14, 15> {
    void RequestState(u32 id) {
        pending = id;
        if (!busy)
            ApplyPending();
    }
};

struct UnkOwnerLink_l97f2dc {
    u8 pad_0x0[0x2a8];
    UnkAuraGunOwner* gun_owner;
};

struct UnkComponent_l97f2dc {
    u8 pad_0x0[0x30];
    UnkOwnerLink_l97f2dc* link;
    u8 pad_0x38[0x2cf8 - 0x38];
    UnkStates_l97f2dc states;  // 0x2cf8
};
static_assert(__builtin_offsetof(UnkComponent_l97f2dc, states) == 0x2cf8, "layout");

struct UnkActor_l97f2dc {
    u8 pad_0x0[0x38];
    UnkComponent_l97f2dc* component;
};

struct UnkHolder_l97f2dc {
    u8 pad_0x0[0x8];
    UnkActor_l97f2dc* actor;
};

struct UnkGunSlot_l97f2dc {
    u8 pad_0x0[0x10];
    UnkSmOwner_b60<0x480>* target;
};

struct UnkGun_l97f2dc {
    u8 pad_0x0[0x1888];
    UnkGunSlot_l97f2dc* slot;

    UnkSmOwner_b60<0x480>* Target() { return slot ? slot->target : nullptr; }
};

struct Unk_l97f2dc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void ReadValue(void* arg, UnkReflValue* out);

    UnkHolder_l97f2dc* holder;
};

// The params the value holds, or null when it holds none of them.
static inline UnkParams_l97f2dc* ParamsOf(UnkReflValue* value) {
    if (!value->type || !fn_710009d50c(value->type, fn_71009b0304()))
        return nullptr;
    if (!value->type)
        return nullptr;
    return static_cast<UnkParams_l97f2dc*>(
        value->by_reference == 1 || value->type->m_size > 8 ? value->data : static_cast<void*>(value));
}

void fn_710097f2dc(Unk_l97f2dc* self, void* arg) {
    UnkActor_l97f2dc* actor = self->holder->actor;
    UnkComponent_l97f2dc* component = actor->component;
    UnkAuraGunOwner* gun_owner = component->link->gun_owner;
    UnkReflValue value;
    value.data = nullptr;
    value.type = nullptr;
    value.alloc_flags = 2;
    value.by_reference = 1;
    self->ReadValue(arg, &value);
    if (UnkGun_l97f2dc* gun = reinterpret_cast<UnkGun_l97f2dc*>(
            fn_710030c5fc(gun_owner, GameManagerIdTable().field_0x1240))) {
        if (UnkSmOwner_b60<0x480>* target = gun->Target())
            fn_710081b510(reinterpret_cast<UnkTarget1449*>(target));
        if (UnkSmOwner_b60<0x480>* target = gun->Target())
            fn_7100818ab8(target);
    }
    fn_710099a51c(reinterpret_cast<UnkGrappleMovement_l99a51c*>(actor));
    UnkParams_l97f2dc* params = ParamsOf(&value);
    if (params && fn_710009d50c(params->GetDynamicClass(), fn_71009b0304())) {
        u32 id = params->GetStateId();
        if (id <= 14) {
            UnkState_l97f2dc* state;
            if (component->states.Find(id, state))
                state->SetParams(params);
        }
        component->states.RequestState(id);
    }
    fn_71000a1c60(&value);
}
