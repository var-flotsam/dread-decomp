// Unit 2635: records a requested state and time, and when the time is not positive switches the owner's
// state machine (+0x30) to that state (ids 0 to 7). Names and layouts are placeholders.
#include "game/UnkStateMachineFind.h"
#include "types.h"

struct UnkState_lfd0d40 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};
typedef UnkState_lfd0d40* __attribute__((aligned(4))) UnkStatePtr_lfd0d40;

struct UnkMachine_lfd0d40 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkState_lfd0d40* previous, UnkState_lfd0d40* next);
    virtual void vf_0x28(UnkState_lfd0d40* current, UnkState_lfd0d40* next);
    u64 field_0x8;
    UnkState_lfd0d40* current;
    UnkState_lfd0d40* previous;
    u32 count;
    UnkStatePtr_lfd0d40 states[16];
    s32 pending;
    bool busy;
};

struct UnkOwner_lfd0d40 {
    u8 pad_0x0[0x30];
    UnkMachine_lfd0d40 machine;
    u8 pad_0xe0[0xb68 - 0xe0];
    u32 requestedState;
    f32 requestedTime;
    u32 field_0xb70;
};
static_assert(__builtin_offsetof(UnkMachine_lfd0d40, pending) == 0xa4, "layout");
static_assert(__builtin_offsetof(UnkOwner_lfd0d40, requestedState) == 0xb68, "layout");

void fn_7100fd0d40(UnkOwner_lfd0d40* self, u32 state, f32 time) {
    self->field_0xb70 = 0;
    self->requestedTime = time;
    self->requestedState = state;
    if (time <= 0.0f) {
        UnkMachine_lfd0d40* m = &self->machine;
        m->pending = state;
        if (state < 8 && !m->busy) {
            UnkState_lfd0d40* current = m->current;
            if (!current || current->id != (s32)state) {
                UnkState_lfd0d40* next = nullptr;
                bool found = false;
                for (u32 i = 0; i < m->count; i++) {
                    if (m->states[i]->id == (s32)state) {
                        next = m->states[i];
                        found = next != nullptr;
                        break;
                    }
                }
                if (found || state == 0) {
                    if (current) {
                        current->vf_0x18(state);
                        m->vf_0x28(m->current, next);
                    }
                    m->previous = m->current;
                    m->current = next;
                    if (found) {
                        next->vf_0x10(m->previous ? m->previous->id : 0x7fffffff);
                        m->vf_0x20(m->previous, next);
                    }
                }
            }
            m->pending = 0x7fffffff;
        }
    }
}
