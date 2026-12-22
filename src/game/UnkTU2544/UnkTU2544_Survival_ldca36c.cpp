// CBossRushSurvivalConfiguration's unit (no reliable name): records the finished level's score and ends the
// run, or asks the run's state machine for the next level. Names and layouts are placeholders.
#include "game/UnkTU2544.h"
#include "types.h"

// The small state machine at +0x8 (the template of src/game/UnkStateMachineSetA5_b61.cpp).
struct UnkSmState_ldca36c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    u32 id;
};

typedef UnkSmState_ldca36c* __attribute__((aligned(4))) UnkSmStatePtr_ldca36c;

struct UnkSmMachine_ldca36c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkSmState_ldca36c* previous, UnkSmState_ldca36c* next);
    virtual void vf_0x28(UnkSmState_ldca36c* current, UnkSmState_ldca36c* next);

    u64 field_0x8;
    UnkSmState_ldca36c* current;
    UnkSmState_ldca36c* previous;
    u32 count;
    UnkSmStatePtr_ldca36c states[16];
    u32 pending;
    bool busy;
};

// CLEANUP(steering): empty barrier: the byte-count loop of the state search
static inline bool FindState_ldca36c(UnkSmMachine_ldca36c* self, u32 id,
                                     UnkSmState_ldca36c*& out) {
    u64 n = (u64)self->count * sizeof(UnkSmStatePtr_ldca36c);
    // Keeps the byte count as the loop's counter, as the original counts it down.
    asm("" : "+r"(n));
    for (UnkSmStatePtr_ldca36c* p = self->states; n != 0; ++p, n -= sizeof(UnkSmStatePtr_ldca36c)) {
        if ((*p)->id == id) {
            out = *p;
            return out != nullptr;
        }
    }
    out = nullptr;
    return false;
}

// Switches to state `id` and clears the pending id.
// CLEANUP(steering): empty barrier: the byte-count loop of the state search
template <u32 None>
static inline void SwitchState_ldca36c(UnkSmMachine_ldca36c* self, u32 id,
                                       UnkSmState_ldca36c* current) {
    if (!current || current->id != id) {
        UnkSmState_ldca36c* found;
        UnkSmState_ldca36c* next;
        u32 enter;
        if (FindState_ldca36c(self, id, found)) {
            next = found;
            enter = true;
        } else {
            if (id != 0) {
                self->pending = None;
                return;
            }
            enter = false;
            next = nullptr;
        }
        if (current) {
            current->vf_0x18(id);
            self->vf_0x28(self->current, next);
        }
        self->previous = self->current;
        self->current = found;
        if (enter) {
            typedef void (*EnteredFn)(UnkSmState_ldca36c*, s32);
            s32 previous_id = self->previous ? self->previous->id : None;
            EnteredFn entered = (*reinterpret_cast<EnteredFn**>(found))[2];
            entered(next, previous_id);
            self->vf_0x20(self->previous, next);
        }
    }
    self->pending = None;
}

// CLEANUP(steering): empty barrier: the byte-count loop of the state search
template <u32 Last, u32 None>
static inline void RequestState_ldca36c(UnkSmMachine_ldca36c* self, u32 id) {
    // Stored through a plain u32 pointer: the original rereads a state id the caller tested after this.
    u32* pending = &self->pending;
    *pending = id;
    if (id > Last)
        return;
    if (self->busy)
        return;
    SwitchState_ldca36c<None>(self, id, self->current);
}

// The survival run, as far as this function touches it.
struct UnkScoreRow_ldca36c {
    f32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;
};

struct UnkSurvivalRun_ldca36c {
    void** vtable;
    UnkSmMachine_ldca36c machine;  // 0x8
    u8 pad_after_machine[0xba - 0x8 - sizeof(UnkSmMachine_ldca36c)];
    bool flag_0xba;
    bool flag_0xbb;
    u8 pad_0xbc[0xd0 - 0xbc];
    s32 field_0xd0;
    u8 pad_0xd4[0x100 - 0xd4];
    u32 level;  // 0x100
    u8 pad_0x104[0x998 - 0x104];
    UnkScoreRow_ldca36c scores[13];  // 0x998: one row a level
    u8 pad_0xa34[4];
    f64 field_0xa38;
};
static_assert(__builtin_offsetof(UnkSurvivalRun_ldca36c, level) == 0x100, "layout");
static_assert(__builtin_offsetof(UnkSurvivalRun_ldca36c, field_0xa38) == 0xa38, "layout");

// The unit's tunable (g_unk_71727bd078), as read here.
struct UnkRushTunable_ldca36c {
    u8 pad_0x0[0x34];
    s32 field_0x34;
};

struct UnkRush_dcca90;
struct UnkBossRush_dccd90;
void fn_7100dcca90(UnkRush_dcca90* self);
void fn_7100dccd90(UnkBossRush_dccd90* self);

struct UnkSurvivalConfiguration_b46a3;
struct UnkSurvivalObject_b46a3;

// NON_MATCHING(minor): instruction order only: two instructions are swapped
// CLEANUP(steering): empty barrier: the byte-count loop of the state search
void fn_7100dca36c(UnkSurvivalConfiguration_b46a3* configuration, UnkSurvivalObject_b46a3*) {
    UnkSurvivalRun_ldca36c* self = reinterpret_cast<UnkSurvivalRun_ldca36c*>(configuration);
    f32 f = (f32)self->field_0xa38;
    // Truncates toward zero.
    self->scores[(s32)self->level].field_0x0 = f > 0.0f ? __builtin_floorf(f) : __builtin_ceilf(f);
    fn_7100dcca90(reinterpret_cast<UnkRush_dcca90*>(self));
    if (self->flag_0xba) {
        fn_7100dccd90(reinterpret_cast<UnkBossRush_dccd90*>(self));
        return;
    }
    bool last;
    if (self->flag_0xbb)
        last = self->level == 12 && self->field_0xd0 >= reinterpret_cast<const UnkRushTunable_ldca36c&>(g_unk_71727bd078).field_0x34 * 12 - 1;
    else
        last = self->level == 12;
    if (last) {
        fn_7100dcbd88(reinterpret_cast<UnkRush_b0195*>(self));
        return;
    }
    RequestState_ldca36c<4, 4>(&self->machine, 3);
}
