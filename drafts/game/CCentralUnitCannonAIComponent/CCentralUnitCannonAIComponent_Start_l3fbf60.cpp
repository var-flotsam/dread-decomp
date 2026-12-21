// CCentralUnitCannonAIComponent unit (tools/tu_map.py): the start: after the base's part (fn_71010fa290),
// keeps the owner's heading (atan2 of two entries of its matrix) three times from +0x146b8, asks the state
// machine at +0x14978 for state 1 and clears the flag at +0x146d0. Names and layouts are placeholders.
#include <math.h>
#include "base/math/Matrix44.h"
#include "game/UnkStateMachineFind.h"
#include "types.h"

void fn_71010fa290(char* self);

struct UnkSmState_l3fbf60 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    u32 id;
};

typedef UnkSmState_l3fbf60* __attribute__((aligned(4))) UnkSmStatePtr_l3fbf60;

struct UnkSmMachine_l3fbf60 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkSmState_l3fbf60* previous, UnkSmState_l3fbf60* next);
    virtual void vf_0x28(UnkSmState_l3fbf60* current, UnkSmState_l3fbf60* next);

    u64 field_0x8;
    UnkSmState_l3fbf60* current;
    UnkSmState_l3fbf60* previous;
    u32 count;
    UnkSmStatePtr_l3fbf60 states[16];
    u32 pending;
    bool busy;
};

struct UnkCannonOwner_l3fbf60 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
};

struct UnkCannonAI_l3fbf60 {
    u8 pad_0x0[0x30];
    UnkCannonOwner_l3fbf60* owner;
    u8 pad_0x38[0x14680];
    f32 heading[3];  // 0x146b8
    u8 pad_0x146c4[0xc];
    bool field_0x146d0;
    u8 pad_0x146d1[0x2a7];
    u8 machine_head[0x24];  // 0x14978, the machine itself
    UnkSmStatePtr_l3fbf60 states[16];  // 0x1499c
};
static_assert(__builtin_offsetof(UnkCannonAI_l3fbf60, field_0x146d0) == 0x146d0, "layout");
static_assert(__builtin_offsetof(UnkCannonAI_l3fbf60, machine_head) == 0x14978, "layout");

// Asks the machine for state 1; the state table is read from the component itself.
static inline void RequestStart_l3fbf60(UnkCannonAI_l3fbf60* self) {
    const u32 kNone = 0x7fffffff;
    UnkSmMachine_l3fbf60* m = reinterpret_cast<UnkSmMachine_l3fbf60*>(self->machine_head);
    m->pending = 1;
    if (m->busy)
        return;
    UnkSmState_l3fbf60* cur = m->current;
    if (!cur || cur->id != 1) {
        UnkSmState_l3fbf60* next = FindStateById(self->states, m->count, 1u);
        if (next) {
            if (cur) {
                cur->vf_0x18(1);
                m->vf_0x28(m->current, next);
            }
            m->previous = m->current;
            m->current = next;
            next->vf_0x10(m->previous ? m->previous->id : kNone);
            m->vf_0x20(m->previous, next);
        }
    }
    m->pending = kNone;
}

void fn_71003fbf60(UnkCannonAI_l3fbf60* self) {
    fn_71010fa290(reinterpret_cast<char*>(self));
    const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
    f32 x = m.m[1];
    f32 y = m.m[5];
    f32 heading = atan2f(y, x);
    self->heading[0] = heading;
    self->heading[1] = heading;
    self->heading[2] = heading;
    RequestStart_l3fbf60(self);
    self->field_0x146d0 = false;
}
