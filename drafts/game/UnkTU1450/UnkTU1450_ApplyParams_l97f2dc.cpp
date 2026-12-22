// Unit 1450: reads the movement params held by a reflected value, releases the grapple beam gun's hooked
// object, and hands the params to the state they name before switching the component's state machine to it.
// Names and layouts are placeholders.
#include "base/UnkCountedArray.h"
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

struct UnkActor_l97f2dc;
void fn_710099a51c(UnkActor_l97f2dc* self);

// CSamusMovementState::CParams, as far as this function reads it.
struct UnkParams_l97f2dc {
    virtual const CType* GetDynamicClass();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetStateId();
};

struct UnkStateBase_l97f2dc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void OnEnter(s32 previous);
    virtual void OnExit(s32 next);

    void* machine;
    u32 id;
};

struct UnkState_l97f2dc : UnkStateBase_l97f2dc {
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void SetParams(UnkParams_l97f2dc* params);
};

struct UnkMachine_l97f2dc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEntered(UnkStateBase_l97f2dc* previous, UnkStateBase_l97f2dc* next);
    virtual void OnExited(UnkStateBase_l97f2dc* current, UnkStateBase_l97f2dc* next);

    void* owner;
    UnkStateBase_l97f2dc* current;
    UnkStateBase_l97f2dc* previous;
    base::UnkCountedArray<UnkState_l97f2dc*, 16> states;
    u32 pending;
    bool busy;

    static const u32 kNone = 15;

    bool Find(u32 id, UnkState_l97f2dc*& out) {
        out = base::FindState(states, id);
        return out != nullptr;
    }

};

// State 0 may be switched to without a registered state.
static inline void SwitchTo(UnkMachine_l97f2dc* self, u32 id, UnkStateBase_l97f2dc* current) {
    if (current && current->id == id)
        return;
    UnkState_l97f2dc* found;
    UnkStateBase_l97f2dc* next;
    bool enter;
    if (self->Find(id, found)) {
        next = found;
        enter = true;
    } else {
        if (id != 0)
            return;
        next = nullptr;
        enter = false;
    }
    if (current) {
        current->OnExit(id);
        self->OnExited(self->current, next);
    }
    self->previous = self->current;
    self->current = found;
    if (enter) {
        next->OnEnter(self->previous ? self->previous->id : UnkMachine_l97f2dc::kNone);
        self->OnEntered(self->previous, next);
    }
}

static inline void Request(UnkMachine_l97f2dc* self, u32 id) {
    self->pending = id;
    if (self->busy)
        return;
    UnkStateBase_l97f2dc* current = self->current;
    if (id >= UnkMachine_l97f2dc::kNone)
        return;
    SwitchTo(self, id, current);
    self->pending = UnkMachine_l97f2dc::kNone;
}

struct UnkOwnerLink_l97f2dc {
    u8 pad_0x0[0x2a8];
    UnkAuraGunOwner* gun_owner;
};

struct UnkComponent_l97f2dc {
    u8 pad_0x0[0x30];
    UnkOwnerLink_l97f2dc* link;
    u8 pad_0x38[0x2cf8 - 0x38];
    UnkMachine_l97f2dc machine;  // 0x2cf8
};
static_assert(__builtin_offsetof(UnkComponent_l97f2dc, machine) == 0x2cf8, "layout");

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
    value.kind = 2;
    value.by_reference = 1;
    self->ReadValue(arg, &value);
    if (UnkGun_l97f2dc* gun = reinterpret_cast<UnkGun_l97f2dc*>(
            fn_710030c5fc(gun_owner, GameManagerIdTable().field_0x1240))) {
        if (UnkSmOwner_b60<0x480>* target = gun->Target())
            fn_710081b510(reinterpret_cast<UnkTarget1449*>(target));
        if (UnkSmOwner_b60<0x480>* target = gun->Target())
            fn_7100818ab8(target);
    }
    fn_710099a51c(actor);
    UnkParams_l97f2dc* params = ParamsOf(&value);
    if (params && fn_710009d50c(params->GetDynamicClass(), fn_71009b0304())) {
        u32 id = params->GetStateId();
        UnkState_l97f2dc* state;
        if (id < UnkMachine_l97f2dc::kNone && component->machine.Find(id, state))
            state->SetParams(params);
        Request(&component->machine, id);
    }
    fn_71000a1c60(&value);
}
