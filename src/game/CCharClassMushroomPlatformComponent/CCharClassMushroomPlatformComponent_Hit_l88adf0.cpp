// CCharClassMushroomPlatformComponent's unit: a hit while the platform is in state 1 or 2 requests state 4,
// passes the hit to the owner's target and links to that target. Names and layouts are placeholders.
#include "game/CCharClassMushroomPlatformComponent.h"
#include "game/UnkStateMachineFind.h"
#include "types.h"

struct UnkMushState_l88adf0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};
typedef UnkMushState_l88adf0* __attribute__((aligned(4))) UnkMushStatePtr_l88adf0;

struct UnkMushMachine_l88adf0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkMushState_l88adf0* previous, UnkMushState_l88adf0* next);
    virtual void vf_0x28(UnkMushState_l88adf0* current, UnkMushState_l88adf0* next);
    u64 field_0x8;
    UnkMushState_l88adf0* current;
    UnkMushState_l88adf0* previous;
    u32 count;
    UnkMushStatePtr_l88adf0 states[16];
    s32 pending;
    bool busy;
};

struct UnkMushHitter_l88adf0 {
    u8 pad_0x0[0xb4];
    u8 flags;
};

struct UnkMushTarget_l88adf0 {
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
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual s32 vf_0x168(UnkMushHitter_l88adf0* hitter);  // handles the hit
    u8 pad_0x8[0x2d8];
    u8 link_0x2e0[1];
};

struct UnkMushOwner_l88adf0 {
    u8 pad_0x0[0x2c8];
    UnkMushTarget_l88adf0* target;
};

struct UnkMushPlatform_l88adf0 {
    u8 pad_0x0[0x30];
    UnkMushOwner_l88adf0* owner;  // 0x30
    u8 pad_0x38[0x228];
    UnkMushMachine_l88adf0 machine;  // 0x260
    u8 pad_0x310[0x508 - 0x310];
    UnkMushroomLinkTarget_ov110* link;  // 0x508
};
static_assert(__builtin_offsetof(UnkMushPlatform_l88adf0, machine) == 0x260, "layout");
static_assert(__builtin_offsetof(UnkMushMachine_l88adf0, pending) == 0xa4, "layout");
static_assert(__builtin_offsetof(UnkMushPlatform_l88adf0, link) == 0x508, "layout");

// Switches from `current` to state `id` and clears the pending id.
static inline void SwitchState_l88adf0(UnkMushMachine_l88adf0* self, s32 id, UnkMushState_l88adf0* current) {
    if (!current || current->id != id) {
        if (UnkMushState_l88adf0* next = FindStateById(self->states, self->count, id)) {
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

// Asks for state `id` unless the machine is in it already; switches now unless the machine is busy.
static inline void RequestState_l88adf0(UnkMushMachine_l88adf0* self, s32 id) {
    UnkMushState_l88adf0* current = self->current;
    if (current && current->id == id)
        return;
    self->pending = id;
    if (self->busy)
        return;
    SwitchState_l88adf0(self, id, current);
}

static inline void SetLink_l88adf0(UnkMushroomLinkTarget_ov110** slot, UnkMushTarget_l88adf0* owner) {
    if (*slot) {
        fn_710088c874(*slot, slot);
        *slot = nullptr;
    }
    *slot = reinterpret_cast<UnkMushroomLinkTarget_ov110*>(owner->link_0x2e0);
    fn_710088d004(owner->link_0x2e0, reinterpret_cast<void**>(slot));
}

s32 fn_710088adf0(UnkMushPlatform_l88adf0* self, UnkMushHitter_l88adf0* hitter) {
    UnkMushState_l88adf0* current = self->machine.current;
    if (current && (current->id == 1 || current->id == 2) && (hitter->flags & 2)) {
        RequestState_l88adf0(&self->machine, 4);
        if (self->owner && self->owner->target) {
            UnkMushTarget_l88adf0* target = self->owner->target;
            s32 result = target->vf_0x168(hitter);
            SetLink_l88adf0(&self->link, target);
            if (result)
                return result;
        }
    }
    return 0;
}
