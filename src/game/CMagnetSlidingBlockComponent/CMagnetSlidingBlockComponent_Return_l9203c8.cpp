// CMagnetSlidingBlockComponent's unit (tools/tu_map.py 1412): one step of the block's slide back. Like the forward
// step, but the rail glows by what is left, it asks for state 4 at the end and may run the zoom-out script.
// Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/global/CStrId.h"
#include "game/CMagnetSlidingBlockComponent.h"
#include "game/CMagnetSlidingBlockRailComponent.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU437.h"
#include "types.h"

struct UnkReturnState_l9203c8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};
typedef UnkReturnState_l9203c8* __attribute__((aligned(4))) UnkReturnStatePtr_l9203c8;

struct UnkReturnMachine_l9203c8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkReturnState_l9203c8* previous, UnkReturnState_l9203c8* next);
    virtual void vf_0x28(UnkReturnState_l9203c8* current, UnkReturnState_l9203c8* next);
    u64 field_0x8;
    UnkReturnState_l9203c8* current;
    UnkReturnState_l9203c8* previous;
    u32 count;
    UnkReturnStatePtr_l9203c8 states[16];
    s32 pending;
    bool busy;
};

// What the rail handle refers to: a counted reference to the rail's object.
struct UnkReturnRailRef_l9203c8 : base::RefCounted {
    void* object;  // 0x10
};

struct UnkReturnScenario_l9203c8 {
    u8 pad_0x0[0x5d];
    bool zoomOutQuit;  // 0x5d
};

struct UnkReturnBlock_l9203c8 {
    void** vtable;
    u8 pad_0x8[0x28];
    void* owner;  // 0x30
    u8 pad_0x38[8];
    UnkReturnScenario_l9203c8* scenario;  // 0x40
    u8 pad_0x48[0x280 - 0x48];
    UnkReturnMachine_l9203c8 machine;  // 0x280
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

    f32 vf_0x1d0() { return reinterpret_cast<f32 (*)(UnkReturnBlock_l9203c8*)>(vtable[0x1d0 / 8])(this); }
    bool vf_0x1d8(f32 glow) {
        return reinterpret_cast<bool (*)(UnkReturnBlock_l9203c8*, f32)>(vtable[0x1d8 / 8])(this, glow);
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
static_assert(__builtin_offsetof(UnkReturnBlock_l9203c8, machine) == 0x280, "layout");
static_assert(__builtin_offsetof(UnkReturnMachine_l9203c8, pending) == 0xa4, "layout");
static_assert(__builtin_offsetof(UnkReturnBlock_l9203c8, delay) == 0x344, "layout");
static_assert(__builtin_offsetof(UnkReturnBlock_l9203c8, rail) == 0x460, "layout");

// The rail's object, the handle to it fetched on first use.
static inline void* RailObject(UnkReturnBlock_l9203c8* self) {
    if (self->rail_state == 1) {
        {
            base::UnkRefPtrMember fetched = fn_7100353be8(self->rail_source);
            fn_710031d208(&self->rail, reinterpret_cast<const base::CountedRef*>(&fetched));
        }
        self->rail_state = 2;
    }
    if (base::RefCounted* ref = self->rail.ptr)
        return static_cast<UnkReturnRailRef_l9203c8*>(ref)->object;
    return nullptr;
}

static inline void RequestState(UnkReturnMachine_l9203c8* self, s32 id) {
    self->pending = id;
    if (self->busy)
        return;
    UnkReturnState_l9203c8* current = self->current;
    if (!current || current->id != id) {
        if (UnkReturnState_l9203c8* next = FindStateById(self->states, self->count, id)) {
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

void fn_71009203c8(UnkReturnBlock_l9203c8* self, f32 dt) {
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
    f32 glow = 1.0f - speed / (self->fTimeToCompleteMovementTowardsEnd / lerp);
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
            UnkReturnState_l9203c8* state = self->machine.current;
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
        RequestState(&self->machine, 4);
        fn_7100d7c94c(reinterpret_cast<UnkActor*>(self->owner), &g_unk_710164b248);
        if (self->scenario->zoomOutQuit)
            fn_7100000790("CurrentScenario.Enable_TG__ZoomOutQuit", g_empty_text);
    }
}
