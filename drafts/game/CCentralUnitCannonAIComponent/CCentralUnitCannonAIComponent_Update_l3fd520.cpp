// CCentralUnitCannonAIComponent's unit: turns the cannon's aim towards the target, then counts its timer up
// to the tunable at 0x2c; once it is there and the aim is within the tunable at 0x28 of the target angle,
// asks the state machine for state 5. Names and layouts are placeholders.
#include "base/UnkAim.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharClassCentralUnitCannonAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::reflection::CClass;

struct UnkSelf_71003fd0b0;
void fn_71003fd194(UnkSelf_71003fd0b0* self, f32 current);
extern "C" f32 atan2f(f32 y, f32 x);

struct UnkCannonObject_l3fd520 {
    virtual const CClass* vf_0x0();
};

struct UnkCannonTunables_l3fd520 {
    u8 pad_0x0[0x24];
    f32 turn_rate;     // 0x24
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
typedef UnkCannonState_l3fd520* __attribute__((aligned(4))) UnkCannonStatePtr_l3fd520;

struct UnkCannonMachine_l3fd520 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkCannonState_l3fd520* previous, UnkCannonState_l3fd520* next);
    virtual void vf_0x28(UnkCannonState_l3fd520* current, UnkCannonState_l3fd520* next);
    u64 field_0x8;
    UnkCannonState_l3fd520* current;
    UnkCannonState_l3fd520* previous;
    u32 count;
    UnkCannonStatePtr_l3fd520 states[16];
    s32 pending;
    bool busy;
};

static inline void RequestState(UnkCannonMachine_l3fd520* self, s32 id) {
    self->pending = id;
    if (self->busy)
        return;
    UnkCannonState_l3fd520* current = self->current;
    if (!current || current->id != id) {
        if (UnkCannonState_l3fd520* next = FindStateById(self->states, self->count, id)) {
            if (current) {
                current->vf_0x18(id);
                self->vf_0x28(self->current, next);
            }
            self->previous = self->current;
            self->current = next;
            next->vf_0x10(self->previous ? self->previous->id : 0x7fffffff);
            self->vf_0x20(self->previous, next);
        }
    }
    self->pending = 0x7fffffff;
}
static_assert(__builtin_offsetof(UnkCannonMachine_l3fd520, pending) == 0xa4, "layout");

struct UnkCannon_l3fd520 {
    u8 pad_0x0[0x10];
    UnkCannonObject_l3fd520* object;  // 0x10
    u8 pad_0x18[0x18];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x14684];
    UnkAim aim;   // 0x146bc
    f32 timer;    // 0x146c4
    u8 pad_0x146c8[0x2b0];
    UnkCannonMachine_l3fd520 machine;  // 0x14978
};
static_assert(__builtin_offsetof(UnkCannon_l3fd520, aim) == 0x146bc, "layout");
static_assert(__builtin_offsetof(UnkCannon_l3fd520, machine) == 0x14978, "layout");

static inline void CheckClass(UnkCannon_l3fd520* self) {
    if (self->object)
        fn_710009d50c(self->object->vf_0x0(), fn_71003feb44());
}

void fn_71003fd520(UnkCannon_l3fd520* self, f32 dt) {
    const UnkCannonTunables_l3fd520& tunables =
        reinterpret_cast<const UnkCannonTunables_l3fd520&>(g_unk_71726c32a0);
    UnkAim* aim = &self->aim;
    CheckClass(self);
    f32 rate = tunables.turn_rate;
    f32 current;
    if (UnkActor* target = fn_7100d7c990(self->actor)) {
        UnkActor* me = self->actor;
        f32 tx = target->field_0x44;
        f32 ty = target->field_0x54;
        f32 mx = me->field_0x44;
        f32 my = me->field_0x54;
        f32 dx = tx - mx;
        f32 dy = ty - my;
        aim->angle = atan2f(dy, dx);
        fn_710007a170(aim, aim->current);
        f32 step = rate * dt;
        f32 value = aim->angle;
        f32 from = aim->current;
        f32 lo = from - step;
        f32 hi = step + from;
        f32 up = value > lo ? value : lo;
        f32 down = value < hi ? value : hi;
        current = value <= from ? up : down;
        aim->current = current;
    } else {
        current = aim->current;
    }
    fn_71003fd194(reinterpret_cast<UnkSelf_71003fd0b0*>(self), current);

    f32 timer = self->timer;
    CheckClass(self);
    if (timer < tunables.wait_time) {
        self->timer += dt;
        return;
    }
    f32 error = __builtin_fabsf(aim->current - aim->angle);
    CheckClass(self);
    if (error < tunables.aim_tolerance)
        RequestState(&self->machine, 5);
}
