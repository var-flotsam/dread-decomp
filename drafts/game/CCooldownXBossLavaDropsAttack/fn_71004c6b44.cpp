// CCooldownXBossLavaDropsAttack's unit (tools/tu_map.py unit 748): the attack's update. After the base step, while
// the AI component's (+0x240 of the owner) timer at +0x1581c has run out, updates the state machine at +0x68 (states
// 0-4, none 5); then, with the animation (+0x220) and the target there, steps the AI and the attack and plays the
// pattern at +0x308: each due entry toggles one of four flags (+0x310), puts the entry's value into the tunable
// g_unk_7172790a08 and sends the matching action. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharClassTweakPlayRateTrack.h"
#include "game/CCooldownXBossAttack.h"
#include "game/UnkActor.h"
#include "game/UnkStateMachineFind.h"
#include "types.h"

struct UnkSmState_l4c6b44 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    virtual void vf_0x20(f32 dt);        // updated
    u64 field_0x8;
    u32 id;
};

typedef UnkSmState_l4c6b44* __attribute__((aligned(4))) UnkSmStatePtr_l4c6b44;

struct UnkSmMachine_l4c6b44 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkSmState_l4c6b44* previous, UnkSmState_l4c6b44* next);
    virtual void vf_0x28(UnkSmState_l4c6b44* current, UnkSmState_l4c6b44* next);

    u64 field_0x8;
    UnkSmState_l4c6b44* current;
    UnkSmState_l4c6b44* previous;
    u32 count;
    UnkSmStatePtr_l4c6b44 states[16];
    u32 pending;
    bool busy;
};

static inline bool FindState_l4c6b44(UnkSmMachine_l4c6b44* self, u32 id, UnkSmState_l4c6b44*& out) {
    out = FindStateById(self->states, self->count, id);
    return out != nullptr;
}

template <u32 None>
static inline void SwitchState_l4c6b44(UnkSmMachine_l4c6b44* self, u32 id, UnkSmState_l4c6b44* current) {
    if (!current || current->id != id) {
        UnkSmState_l4c6b44* found;
        UnkSmState_l4c6b44* next;
        u32 enter;
        if (FindState_l4c6b44(self, id, found)) {
            next = found;
            enter = true;
        } else {
            if (id != 0)
                goto done;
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
            typedef void (*EnteredFn)(UnkSmState_l4c6b44*, s32);
            s32 previous_id = self->previous ? self->previous->id : None;
            EnteredFn entered = (*reinterpret_cast<EnteredFn**>(found))[2];
            entered(next, previous_id);
            self->vf_0x20(self->previous, next);
        }
    }
done:
    self->pending = None;
}

template <u32 Last, u32 None>
static inline void Apply_l4c6b44(UnkSmMachine_l4c6b44* self) {
    u32 id = self->pending;
    if (id > Last)
        return;
    SwitchState_l4c6b44<None>(self, id, self->current);
}

template <u32 Last, u32 None>
static inline void Update_l4c6b44(UnkSmMachine_l4c6b44* self, f32 dt) {
    self->busy = true;
    if (self->pending != None)
        Apply_l4c6b44<Last, None>(self);
    u32 i = 0;
    while (UnkSmState_l4c6b44* current = self->current) {
        current->vf_0x20(dt);
        if (self->pending == None)
            break;
        Apply_l4c6b44<Last, None>(self);
        if (i++ > 8)
            break;
    }
    self->busy = false;
}

struct UnkLavaDropsAI_l4c6b44 {
    void** vtable;
    u8 pad_0x8[0x1581c - 0x8];
    f32 field_0x1581c;

    const base::reflection::CType* vf_0x0() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkLavaDropsAI_l4c6b44*)>(vtable[0])(this);
    }
};

void fn_71004d262c(UnkLavaDropsAI_l4c6b44* self, const void* position, f32 dt);

// The tunable's four values the pattern sets, one per entry kind.
struct UnkLavaDropsTunable_l4c6b44 {
    u8 pad_0x0[0x84];
    u32 values[4];
};

struct UnkLavaDropsEntry_l4c6b44 {
    u8 pad_0x0[0x8];
    u32 kind;
    f32 duration;
    u32 value;
    u8 pad_0x14[0x4];
};

struct UnkLavaDropsPattern_l4c6b44 {
    u8 pad_0x0[0x18];
    UnkLavaDropsEntry_l4c6b44* entries;
    u32 count;
};

struct UnkLavaDropsAttack_l4c6b44 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x68 - 0x10];
    UnkSmMachine_l4c6b44 machine;
    u8 pad_0x118[0x2f0 - 0x118];
    u8 position[0xc];  // 0x2f0
    u32 index;         // 0x2fc
    f32 timer;         // 0x300
    u8 pad_0x304[0x4];
    UnkLavaDropsPattern_l4c6b44* pattern;  // 0x308
    u32 flags[4];                          // 0x310
};
static_assert(__builtin_offsetof(UnkLavaDropsAttack_l4c6b44, machine.pending) == 0x10c, "layout");
static_assert(__builtin_offsetof(UnkLavaDropsAttack_l4c6b44, flags) == 0x310, "layout");

void fn_71004c7324(UnkLavaDropsAttack_l4c6b44* self);

// `dt` (s0) reaches the base update untouched in the original (tools/forwarded_args.py).
void fn_71004c6b44(UnkLavaDropsAttack_l4c6b44* self, f32 dt) {
    fn_71004c1968(reinterpret_cast<UnkWhipSend_b58*>(self), dt);
    auto* comp = static_cast<UnkLavaDropsAI_l4c6b44*>(self->owner->field_0x240);
    UnkLavaDropsAI_l4c6b44* ai = fn_710009d50c(comp->vf_0x0(), fn_71004cf318()) ? comp : nullptr;
    if (!(ai->field_0x1581c > 0.0f))
        Update_l4c6b44<4, 5>(&self->machine, dt);

    UnkActor* owner = self->owner;
    void* animation = owner->field_0x220;
    UnkActor* target = fn_7100d7c990(owner);
    if (!ai || !animation || !target)
        return;
    fn_71004d262c(ai, self->position, dt);
    fn_71004c7324(self);
    self->timer -= dt;
    auto* tunable = reinterpret_cast<UnkLavaDropsTunable_l4c6b44*>(&g_tunable_char_class_tweak_play_rate_track);
    while (self->timer <= 0.0f) {
        UnkLavaDropsPattern_l4c6b44* pattern = self->pattern;
        u32 index = self->index;
        u64 hash;
        u64 kind;
        switch (pattern->entries[index].kind) {
        case 0: {
            bool on = !self->flags[0];
            self->flags[0] = on;
            tunable->values[0] = pattern->entries[index].value;
            kind = 0x913c5999cc2002f8;
            hash = on ? 0x320ca8d62d4bdc5f : 0x3b3f3ae583408f40;
            break;
        }
        case 1: {
            bool on = !self->flags[1];
            self->flags[1] = on;
            tunable->values[1] = pattern->entries[index].value;
            kind = 0xfc0afa18dd48957d;
            hash = on ? 0xb88bb333589f1e7d : 0xea2ccffdda399b25;
            break;
        }
        case 2: {
            bool on = !self->flags[2];
            self->flags[2] = on;
            tunable->values[2] = pattern->entries[index].value;
            kind = 0x8b59361142c681d2;
            hash = on ? 0xfd9567074c83fab6 : 0x4bdccbc985688acd;
            break;
        }
        case 3: {
            bool on = !self->flags[3];
            self->flags[3] = on;
            tunable->values[3] = pattern->entries[index].value;
            kind = 0x8bb4f4733ec20d8c;
            hash = on ? 0xd941e6771d0d47f4 : 0x379f4cf09661bcff;
            break;
        }
        default:
            hash = (u64)-1;
            kind = (u64)-1;
            break;
        }
        UnkSpitSend(animation, hash, kind);
        self->index++;
        if (self->index >= self->pattern->count)
            self->index = 0;
        self->timer = self->pattern->entries[self->index].duration + self->timer;
    }
}
