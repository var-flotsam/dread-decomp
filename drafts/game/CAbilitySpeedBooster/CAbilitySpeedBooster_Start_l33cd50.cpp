// CAbilitySpeedBooster's unit (tools/tu_map.py): unless the boost state machine (+0x3a8) is in state 1, tells
// the ability it is active, switches the machine to `state` (state 0 may leave it with none; "none" is 4) and
// clamps the owner's movement speed to the movement's top speed. Names and layouts are placeholders.
#include "game/CMovementComponent.h"
#include "game/UnkActor.h"
#include "game/UnkMovementVec_71010d08d4.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkTU1501.h"
#include "types.h"

struct UnkBoostState_l33cd50 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    u32 id;
};
typedef UnkBoostState_l33cd50* __attribute__((aligned(4))) UnkBoostStatePtr_l33cd50;

struct UnkBoostMachine_l33cd50 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkBoostState_l33cd50* previous, UnkBoostState_l33cd50* next);
    virtual void vf_0x28(UnkBoostState_l33cd50* current, UnkBoostState_l33cd50* next);

    u64 field_0x8;
    UnkBoostState_l33cd50* current;
    UnkBoostState_l33cd50* previous;
    u32 count;
    UnkBoostStatePtr_l33cd50 states[16];
    u32 pending;
    bool busy;

    static const u32 kNone = 4;

    bool IsIn(u32 id) const { return current && current->id == id; }

};

// Leaves the current state for `next` (none when null) and enters it.
static inline void SwitchTo_l33cd50(UnkBoostMachine_l33cd50* self, UnkBoostState_l33cd50* cur, u32 id,
                                    UnkBoostState_l33cd50* next) {
    if (cur) {
        cur->vf_0x18(id);
        self->vf_0x28(self->current, next);
    }
    self->previous = self->current;
    self->current = next;
    if (next) {
        next->vf_0x10(self->previous ? self->previous->id : UnkBoostMachine_l33cd50::kNone);
        self->vf_0x20(self->previous, next);
    }
}

// Asks for state `id`; switches now unless the machine is busy. State 0 is "no state".
static inline void RequestState_l33cd50(UnkBoostMachine_l33cd50* self, u32 id) {
    self->pending = id;
    if (id >= UnkBoostMachine_l33cd50::kNone || self->busy)
        return;
    UnkBoostState_l33cd50* cur = self->current;
    if (!cur || cur->id != id) {
        UnkBoostState_l33cd50* next = FindStateById(self->states, self->count, id);
        if (next || id == 0)
            SwitchTo_l33cd50(self, cur, id, next);
    }
    self->pending = UnkBoostMachine_l33cd50::kNone;
}

struct UnkBoostMovement_l33cd50 {
    u8 pad_0x0[0x1d8];
    f32 speed;  // 0x1d8
    f32 field_0x1dc;
    f32 field_0x1e0;
};
static_assert(__builtin_offsetof(UnkBoostMovement_l33cd50, field_0x1e0) == 0x1e0, "layout");

struct UnkBoostOwner_l33cd50 {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
};

struct UnkSpeedBooster_l33cd50 {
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
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0(bool active);

    u8 pad_0x8[0xc0 - 0x8];
    UnkBoostOwner_l33cd50* owner;  // 0xc0
    u8 pad_0xc8[0x3a3 - 0xc8];
    bool field_0x3a3;
    u8 pad_0x3a4[0x3a8 - 0x3a4];
    UnkBoostMachine_l33cd50 machine;  // 0x3a8
};
static_assert(__builtin_offsetof(UnkSpeedBooster_l33cd50, machine.pending) == 0x44c, "layout");

struct UnkMove_b152;

void fn_710033cd50(UnkSpeedBooster_l33cd50* self, u32 state) {
    if (self->machine.IsIn(1))
        return;
    UnkActor* actor = self->owner->actor;
    UnkBoostMovement_l33cd50* movement =
        actor ? static_cast<UnkBoostMovement_l33cd50*>(actor->field_0x208) : nullptr;
    self->vf_0xa0(true);
    self->field_0x3a3 = false;
    RequestState_l33cd50(&self->machine, state);
    if (movement) {
        UnkMovementVec_71010d08d4 velocity;
        velocity.y = movement->field_0x1dc;
        f32 speed = movement->speed;
        velocity.z = movement->field_0x1e0;
        f32 limit = fn_71009e754c(reinterpret_cast<UnkMove_b152*>(movement));
        f32 x = limit <= speed ? limit : speed;
        if (!(speed > -limit))
            x = -limit;
        velocity.x = x;
        fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(movement), &velocity, true);
    }
}
