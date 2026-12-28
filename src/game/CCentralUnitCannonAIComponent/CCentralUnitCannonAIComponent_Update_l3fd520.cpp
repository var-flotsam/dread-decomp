// CCentralUnitCannonAIComponent's unit: turns the cannon's aim towards the target, then counts its timer up
// to the tunable at 0x2c; once there and aimed within the tunable at 0x28, asks the state machine for state 5.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAim.h"
#include "base/UnkCountedArray.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCentralUnitCannonAIComponent.h"
#include "game/CCharClassCentralUnitCannonAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::reflection::CClass;

struct UnkSelf_71003fd0b0;
extern "C" f32 atan2f(f32 y, f32 x);

struct UnkCannonObject_l3fd520 {
    virtual const CClass* vf_0x0();
};

struct UnkCannonTunables_l3fd520 {
    u8 pad_0x0[0x24];
    f32 turn_rate;      // 0x24
    f32 aim_tolerance;  // 0x28
    f32 wait_time;      // 0x2c
};

struct UnkCannonState_l3fd520 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

struct UnkCannonMachine_l3fd520 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkCannonState_l3fd520* previous, UnkCannonState_l3fd520* next);  // after entering
    virtual void vf_0x28(UnkCannonState_l3fd520* current, UnkCannonState_l3fd520* next);   // after leaving

    u64 field_0x8;
    UnkCannonState_l3fd520* current;
    UnkCannonState_l3fd520* previous;
    base::UnkCountedArray<UnkCannonState_l3fd520*, 16> states;
    s32 pending;
    bool busy;

    static const s32 kNoState = 0x7fffffff;

    // `storage` is the states' array, which the caller reaches from the component.
    void RequestState(s32 id, u8* storage) {
        pending = id;
        if (busy)
            return;
        UnkCannonState_l3fd520* cur = current;
        if (!cur || cur->id != id) {
            UnkCannonState_l3fd520** slot;
            UnkCannonState_l3fd520* next =
                base::FindStateSlot(storage, states.count, id, slot) ? *slot : nullptr;
            if (next) {
                if (cur) {
                    cur->vf_0x18(id);
                    vf_0x28(current, next);
                }
                previous = current;
                current = next;
                next->vf_0x10(previous ? previous->id : kNoState);
                vf_0x20(previous, next);
            }
        }
        pending = kNoState;
    }
};
static_assert(__builtin_offsetof(UnkCannonMachine_l3fd520, pending) == 0xa4, "layout");

struct UnkCannon_l3fd520 {
    u8 pad_0x0[0x10];
    UnkCannonObject_l3fd520* object;  // 0x10
    u8 pad_0x18[0x18];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x14684];
    UnkAim aim;  // 0x146bc
    f32 timer;   // 0x146c4
    u8 pad_0x146c8[0x2b0];
    UnkCannonMachine_l3fd520 machine;  // 0x14978

    const UnkCannonTunables_l3fd520& GetTunables() {
        if (object)
            fn_710009d50c(object->vf_0x0(), fn_71003feb44());
        return reinterpret_cast<const UnkCannonTunables_l3fd520&>(g_tunable_char_class_central_unit_cannon_ai_component);
    }
};
static_assert(__builtin_offsetof(UnkCannon_l3fd520, aim) == 0x146bc, "layout");
static_assert(__builtin_offsetof(UnkCannon_l3fd520, machine) == 0x14978, "layout");

// Moves the current angle towards the target angle by at most `step`.
static inline void StepAim(UnkAim& aim, f32 step) {
    f32 value = aim.angle;
    f32 from = aim.current;
    f32 lo = from - step;
    f32 hi = step + from;
    f32 up = value > lo ? value : lo;
    f32 down = value < hi ? value : hi;
    bool target_is_below = !(value > from);
    aim.current = target_is_below ? up : down;
}

// CLEANUP(steering): barrier: the states' address comes from the component's base (self + 0x1499c), not from
// the machine's address (self + 0x14978)
void fn_71003fd520(UnkCannon_l3fd520* self, f32 dt) {
    UnkAim& aim = self->aim;
    f32 rate = self->GetTunables().turn_rate;
    if (UnkActor* target = fn_7100d7c990(self->actor)) {
        UnkActor* me = self->actor;
        f32 tx = target->field_0x44;
        f32 ty = target->field_0x54;
        f32 mx = me->field_0x44;
        f32 my = me->field_0x54;
        f32 dx = tx - mx;
        f32 dy = ty - my;
        aim.angle = atan2f(dy, dx);
        fn_710007a170(&aim, aim.current);
        StepAim(aim, rate * dt);
    }
    fn_71003fd194(reinterpret_cast<UnkSelf_71003fd0b0*>(self), aim.current);

    if (self->timer < self->GetTunables().wait_time) {
        self->timer += dt;
        return;
    }
    f32 error = __builtin_fabsf(aim.current - aim.angle);
    if (error < self->GetTunables().aim_tolerance) {
        UnkCannon_l3fd520* owner = self;
        // the states' address comes from the owner's base, not from the machine's address
        asm("" : "+r"(owner));
        self->machine.RequestState(5, owner->machine.states.storage);
    }
}
