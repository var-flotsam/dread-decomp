// CCentralUnitCannonAIComponent's unit: turns the cannon's aim towards the target, then counts the timer up
// and, once it is full and the aim is close enough, requests state 5. Names and layouts are placeholders.
#include "base/UnkAim.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharClassCentralUnitCannonAIComponent.h"
#include "game/UnkActor.h"
#include "base/UnkCountedArray.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::reflection::CClass;

struct UnkSelf_71003fd0b0;
void fn_71003fd194(UnkSelf_71003fd0b0* self, f32 current);
extern "C" f32 atan2f(f32 y, f32 x);

struct UnkCannonObject_l3fd520 {
    virtual const CClass* vf_0x0();
};

struct UnkTunable_71003fd0b0 {
    u8 unk_0x0[0x24];
    f32 field_0x24;  // turn rate
    f32 field_0x28;  // aim tolerance
    f32 field_0x2c;  // wait time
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

    // The state with the id, or null.
    UnkCannonState_l3fd520* FindState(s32 id) {
        u8* storage = states.storage;
        // Keeps the states' address from being derived from the machine's.
        asm("" : "+r"(storage));
        UnkCannonState_l3fd520** slot;
        return base::FindStateSlot(storage, states.count, id, slot) ? *slot : nullptr;
    }

    void RequestState(s32 id) {
        pending = id;
        if (busy)
            return;
        UnkCannonState_l3fd520* cur = current;
        if (!cur || cur->id != id) {
            if (UnkCannonState_l3fd520* next = FindState(id)) {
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
};
static_assert(__builtin_offsetof(UnkCannon_l3fd520, aim) == 0x146bc, "layout");
static_assert(__builtin_offsetof(UnkCannon_l3fd520, machine) == 0x14978, "layout");

static inline void CheckClass(UnkCannon_l3fd520* self) {
    if (self->object)
        fn_710009d50c(self->object->vf_0x0(), fn_71003feb44());
}

void fn_71003fd520(UnkCannon_l3fd520* self, f32 dt) {
    UnkAim* aim = &self->aim;
    CheckClass(self);
    f32 rate = g_unk_71726c32a0.field_0x24;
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
        current = value > from ? down : up;
        aim->current = current;
    } else {
        current = aim->current;
    }
    fn_71003fd194(reinterpret_cast<UnkSelf_71003fd0b0*>(self), current);

    f32 timer = self->timer;
    CheckClass(self);
    if (timer < g_unk_71726c32a0.field_0x2c) {
        self->timer += dt;
        return;
    }
    f32 error = __builtin_fabsf(aim->current - aim->angle);
    CheckClass(self);
    if (error < g_unk_71726c32a0.field_0x28)
        self->machine.RequestState(5);
}
