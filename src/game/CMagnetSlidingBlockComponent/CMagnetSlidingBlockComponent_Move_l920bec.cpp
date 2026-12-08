// CMagnetSlidingBlockComponent's unit (tools/tu_map.py 1412): one step of the block's slide. Waits out the
// start delay, slows the speed by dt, lights the rail by the progress and, when the speed reaches zero, asks the
// state machine at +0x280 for state 1 and plays the block's timeline key. Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "game/CMagnetSlidingBlockComponent.h"
#include "game/CMagnetSlidingBlockRailComponent.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU437.h"
#include "types.h"

// The block's timeline key.
extern const u64 g_unk_710164b248 __attribute__((visibility("hidden")));

struct UnkSlideState_l920bec {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};
typedef UnkSlideState_l920bec* __attribute__((aligned(4))) UnkSlideStatePtr_l920bec;

struct UnkSlideMachine_l920bec {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkSlideState_l920bec* previous, UnkSlideState_l920bec* next);
    virtual void vf_0x28(UnkSlideState_l920bec* current, UnkSlideState_l920bec* next);
    u64 field_0x8;
    UnkSlideState_l920bec* current;
    UnkSlideState_l920bec* previous;
    u32 count;
    UnkSlideStatePtr_l920bec states[16];
    s32 pending;
    bool busy;
};

// What the rail handle refers to: a counted reference to the rail's object.
struct UnkSlideRailRef_l920bec : base::RefCounted {
    void* object;  // 0x10
};

struct UnkSlidingBlock_l920bec {
    void** vtable;
    u8 pad_0x8[0x28];
    void* owner;  // 0x30
    u8 pad_0x38[0x280 - 0x38];
    UnkSlideMachine_l920bec machine;  // 0x280
    u8 pad_0x330[0x334 - 0x330];
    f32 fTimeToCompleteMovementTowardsEnd;    // 0x334
    f32 fTimeToCompleteMovementTowardsStart;  // 0x338
    u8 pad_0x33c[8];
    f32 delay;  // 0x344
    f32 speed;  // 0x348
    u8 pad_0x34c[4];
    f32 glow;  // 0x350
    u8 pad_0x354[0x408 - 0x354];
    f32 from;       // 0x408
    f32 to;         // 0x40c
    f32 remaining;  // 0x410
    u8 pad_0x414[0x430 - 0x414];
    u8 rail_source[0x28];  // 0x430
    s32 rail_state;        // 0x458
    u8 pad_0x45c[0x4];
    base::CountedRef rail;  // 0x460

    f32 vf_0x1d0() { return reinterpret_cast<f32 (*)(UnkSlidingBlock_l920bec*)>(vtable[0x1d0 / 8])(this); }
    bool vf_0x1d8(f32 speed) {
        return reinterpret_cast<bool (*)(UnkSlidingBlock_l920bec*, f32)>(vtable[0x1d8 / 8])(this, speed);
    }

    // Between `from` and `to` by how much of `left` is left of vf_0x1d0.
    f32 Lerp(f32 left) {
        f32 t = 1.0f - left / vf_0x1d0();
        f32 lo = from;
        f32 range = to - lo;
        f32 c = !(t <= 0.0f) ? (!(t >= 1.0f) ? t : 1.0f) : 0.0f;
        return lo + range * c;
    }
};
static_assert(__builtin_offsetof(UnkSlidingBlock_l920bec, machine) == 0x280, "layout");
static_assert(__builtin_offsetof(UnkSlideMachine_l920bec, pending) == 0xa4, "layout");
static_assert(__builtin_offsetof(UnkSlidingBlock_l920bec, delay) == 0x344, "layout");
static_assert(__builtin_offsetof(UnkSlidingBlock_l920bec, rail) == 0x460, "layout");

// The rail's object, the handle to it fetched on first use.
static inline void* RailObject(UnkSlidingBlock_l920bec* self) {
    if (self->rail_state == 1) {
        {
            base::UnkRefPtrMember fetched = fn_7100353be8(self->rail_source);
            fn_710031d208(&self->rail, reinterpret_cast<const base::CountedRef*>(&fetched));
        }
        self->rail_state = 2;
    }
    if (base::RefCounted* ref = self->rail.ptr)
        return static_cast<UnkSlideRailRef_l920bec*>(ref)->object;
    return nullptr;
}

static inline void RequestState(UnkSlideMachine_l920bec* self, s32 id) {
    self->pending = id;
    if (self->busy)
        return;
    UnkSlideState_l920bec* current = self->current;
    if (!current || current->id != id) {
        if (UnkSlideState_l920bec* next = FindStateById(self->states, self->count, id)) {
            if (current) {
                current->vf_0x18(id);
                self->vf_0x28(self->current, next);
            }
            self->previous = self->current;
            self->current = next;
            next->vf_0x10(self->previous ? self->previous->id : 6);
            self->vf_0x20(self->previous, next);
        }
    }
    self->pending = 6;
}

void fn_7100920bec(UnkSlidingBlock_l920bec* self, f32 dt) {
    if (self->delay > 0.0f) {
        f32 delay = self->delay - dt;
        self->delay = delay;
        if (!(delay <= 0.0f))
            return;
        self->delay = 0.0f;
    }

    f32 speed = self->speed - dt;
    speed = !(speed < 0.0f) ? speed : 0.0f;
    f32 remaining = self->remaining;
    f32 lerp = self->Lerp(remaining);
    f32 glow = speed / (self->fTimeToCompleteMovementTowardsStart / lerp);
    if (self->vf_0x1d8(glow)) {
        self->speed = speed;
        self->glow = glow;
        if (void* rail = RailObject(self))
            CMagnetSlidingBlockRailComponent_SetMaterialColorGreen(fn_710091f6bc(rail), self->glow);

        if (self->remaining > 0.0f) {
            f32 left = self->remaining - dt;
            self->remaining = left;
            if (left <= 0.0f) {
                left = 0.0f;
                self->remaining = 0.0f;
                self->from = self->to;
            }
            UnkSlideState_l920bec* state = self->machine.current;
            switch (state ? state->id : 0) {
            case 5: {
                f32 lerp = self->Lerp(left);
                f32 time = self->fTimeToCompleteMovementTowardsStart / lerp;
                self->speed = self->glow * time;
                break;
            }
            case 3: {
                f32 lerp = self->Lerp(left);
                f32 time = self->fTimeToCompleteMovementTowardsEnd / lerp;
                self->speed = (1.0f - self->glow) * time;
                break;
            }
            default:
                self->remaining = 0.0f;
                self->from = self->to;
                break;
            }
        }
    }

    if (self->speed == 0.0f) {
        RequestState(&self->machine, 1);
        fn_7100d7c94c(reinterpret_cast<UnkActor*>(self->owner), &g_unk_710164b248);
    }
}
