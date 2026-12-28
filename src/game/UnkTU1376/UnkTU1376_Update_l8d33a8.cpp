// UnkTU1376 (CDoorLifeComponent's unit): the door's update. It plays a due cue, runs the scenario's auto-open script
// once the door becomes openable, steps the state machine and blinks the door's colours.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "base/color/CColor4F.h"
#include "base/math/CVector4D.h"
#include "game/CItemLifeComponent.h"
#include "game/UnkSlots.h"
#include "game/UnkStruct_71727313d4.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2668.h"
#include "game/UnkTU2677.h"
#include "game/lua_lib.h"
#include "types.h"

using base::color::CColor4F;

struct UnkStruct_7172731404 {
    f32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;
    f32 field_0xc;
    f32 field_0x10;
    f32 field_0x14;
    u64 field_0x18;
    f32 field_0x20;
    f32 field_0x24;
    f32 field_0x28;
    f32 field_0x2c;
};

struct UnkDoor_b0251;
struct UnkDoorFlow_b0251;
struct UnkDoorLife_l8d0250;
void fn_71008d387c(UnkDoor_b0251* self, f32 dt);
void fn_71008d2690(UnkDoorFlow_b0251* self);

typedef base::UnkUpdatedStateMachine<base::UnkUpdatedState, 3, 0x7fffffff> UnkDoorStates_l8d33a8;

// The door's three colours.
struct UnkDoorColours_l8d33a8 {
    CColor4F first;
    CColor4F second;
    CColor4F third;
};

struct UnkDoorGfx_l8d33a8 {
    u8 pad_0x0[0x138];
    UnkSlots* slots;
};
struct UnkDoorHolder_l8d33a8 {
    u8 pad_0x0[0x50];
    UnkDoorGfx_l8d33a8* gfx;
};
struct UnkDoorOwner_l8d33a8 {
    u8 pad_0x0[0x228];
    UnkDoorHolder_l8d33a8* holder;
};

struct UnkDoorCue_l8d33a8 {
    u8 pad_0x0[0x12b];
    u8 field_0x12b;
    bool field_0x12c;
};

struct UnkDoorLife_l8d33a8 {
    u8 pad_0x0[0x30];
    UnkDoorOwner_l8d33a8* owner;  // 0x30
    u8 pad_0x38[0x408 - 0x38];
    bool cue_pending;  // 0x408
    u8 pad_0x409[3];
    s32 field_0x40c;
    u8 pad_0x410[0x41c - 0x410];
    bool field_0x41c;
    u8 pad_0x41d[2];
    bool field_0x41f;
    UnkDoorStates_l8d33a8 states;  // 0x420
    u8 pad_0x4d0[0x6b0 - 0x4d0];
    f32 field_0x6b0;
    f32 colour_timer;     // 0x6b4
    UnkDoorColours_l8d33a8 colours;  // 0x6b8
    UnkDoorColours_l8d33a8 shown;    // 0x6e8
    u8 pad_0x718[0x7c4 - 0x718];
    bool openable;  // 0x7c4
    u8 pad_0x7c5[0x9f8 - 0x7c5];
    UnkDoorCue_l8d33a8* cue;  // 0x9f8
    u8 pad_0xa00[0xa10 - 0xa00];
    u32 colour_slot;  // 0xa10
    u8 pad_0xa14[0xaf0 - 0xa14];
    bool field_0xaf0;
};
static_assert(sizeof(UnkDoorStates_l8d33a8) == 0xb0, "layout");
static_assert(__builtin_offsetof(UnkDoorLife_l8d33a8, states) == 0x420, "layout");
static_assert(__builtin_offsetof(UnkDoorLife_l8d33a8, colours) == 0x6b8, "layout");
static_assert(__builtin_offsetof(UnkDoorLife_l8d33a8, openable) == 0x7c4, "layout");
static_assert(__builtin_offsetof(UnkDoorLife_l8d33a8, field_0xaf0) == 0xaf0, "layout");

static inline bool IsNear(f32 value, f32 target) {
    f32 low = value - 0.001f;
    f32 high = value + 0.001f;
    return low <= target && target <= high;
}

static inline const UnkDoorColours_l8d33a8& FirstColours() {
    return reinterpret_cast<const UnkDoorColours_l8d33a8&>(g_unk_71727313d4);
}
static inline const UnkDoorColours_l8d33a8& SecondColours() {
    return reinterpret_cast<const UnkDoorColours_l8d33a8&>(g_unk_7172731404);
}

void fn_71008d33a8(UnkDoorLife_l8d33a8* self, f32 dt) {
    fn_71008e1174(reinterpret_cast<UnkItemLifeUpdate_ovb0114*>(self), dt);
    fn_71008d387c(reinterpret_cast<UnkDoor_b0251*>(self), dt);
    if (!self->field_0x41c || self->field_0x41f)
        return;

    if (self->cue_pending) {
        UnkDoorCue_l8d33a8* cue = self->cue;
        u32 kind = cue->field_0x12b;
        u32 mode = cue->field_0x12c ? 5 : kind * 4;
        if (fn_7100d7bea0(reinterpret_cast<UnkActor*>(self->owner), mode) && !self->field_0xaf0) {
            fn_71008d2690(reinterpret_cast<UnkDoorFlow_b0251*>(self));
            self->cue_pending = false;
        }
    } else if (self->field_0x40c != 0x7fffffff) {
        fn_71008d2690(reinterpret_cast<UnkDoorFlow_b0251*>(self));
    }

    bool openable = fn_71008d0db4(reinterpret_cast<UnkDoorLife_l8d0250*>(self));
    if (!self->openable && openable) {
        if (fn_71010c0bb0(g_unk_7172a01d18, "CurrentScenario.OnDoorAutoOpenUnlocked")) {
            fn_7100fbc4e0(g_unk_7172a01d18, self->owner);
            char result[0x100];
            fn_71010c0d80(g_unk_7172a01d18, 1, result, sizeof(result), nullptr, nullptr);
        }
    }
    self->openable = openable;

    self->states.busy = true;
    self->states.ApplyPending();
    for (u32 repeats = 0; repeats < 10 && self->states.current; ++repeats) {
        if (!self->states.UpdateCurrent(dt))
            break;
    }
    self->states.busy = false;

    f32 fade = self->field_0x6b0;
    if (!(fade > 0.0f) && IsNear(self->colours.first.r, g_unk_71727313d4.field_0x0))
        return;
    self->field_0x6b0 = fade - dt;
    self->colour_timer -= dt;
    if (!(self->colour_timer <= 0.0f))
        return;
    UnkDoorHolder_l8d33a8* holder = self->owner->holder;
    if (!holder || !holder->gfx)
        return;
    if (IsNear(self->colours.first.r, g_unk_71727313d4.field_0x0)) {
        self->colours = SecondColours();
        self->colours.second.a = 0.0f;
    } else {
        self->colours = FirstColours();
    }
    if (self->colour_slot != 0xffffffff)
        fn_71001c2764(self->owner->holder->gfx->slots, self->colour_slot, 0,
                      reinterpret_cast<const base::math::CVector4D*>(&self->colours.first), 1, true);
    self->shown = self->colours;
    self->colour_timer = 1.0f / 15.0f;
}
