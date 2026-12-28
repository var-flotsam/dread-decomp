// UnkTU1376 (CDoorLifeComponent's unit): resets the door's look: the shield colours on its graphics and light,
// the fade target, the default colours, and hands the player's input and movement back if they were held.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/math/CVector4D.h"
#include "game/CCharClassLightingComponent.h"
#include "game/CInputComponent.h"
#include "game/UnkDoorHolder_b0251.h"
#include "game/UnkGameManager.h"
#include "game/UnkSlots.h"
#include "game/UnkStruct_71727313a4.h"
#include "game/UnkStruct_71727313d4.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
#include "types.h"

using base::color::CColor4F;
using base::math::CVector4D;

struct UnkLightingComponent2;
extern UnkProperty g_unk_7172731730 __attribute__((visibility("hidden")));

struct UnkDoorOwner_l8d7a88 {
    u8 pad_0x0[0x30];
    u8 field_0x30[0x228 - 0x30];
    UnkDoorHolder_b0251* holder;  // 0x228
};

struct UnkDoorPlayer_l8d7a88 {
    u8 pad_0x0[0x1d8];
    UnkInputComponent* input;  // 0x1d8
    u8 pad_0x1e0[0x200 - 0x1e0];
    UnkForcedMovementTarget_A5_b68* movement;  // 0x200
};

struct UnkDoorConfig_l8d7a88 {
    u8 pad_0x0[0x130];
    CColor4F light_colour;  // 0x130
};

static const u32 kShieldFlags = 0x08000400;

struct UnkDoorLook_l8d7a88 {
    u8 pad_0x0[0x30];
    UnkDoorOwner_l8d7a88* owner;  // 0x30
    u8 pad_0x38[0x624 - 0x38];
    f32 field_0x624;
    bool field_0x628;
    u8 pad_0x629[0x638 - 0x629];
    f32 fade_speed;  // 0x638
    u8 pad_0x63c[0x644 - 0x63c];
    u32 flags_a;  // 0x644
    u32 flags_b;  // 0x648
    u8 pad_0x64c[0x6ad - 0x64c];
    bool player_held;  // 0x6ad
    bool field_0x6ae;
    u8 pad_0x6af[0x6b0 - 0x6af];
    f32 field_0x6b0;
    f32 field_0x6b4;
    CColor4F field_0x6b8;
    CColor4F field_0x6c8;
    CColor4F field_0x6d8;
    CColor4F field_0x6e8;
    CColor4F field_0x6f8;
    CColor4F field_0x708;
    u8 pad_0x718[0x948 - 0x718];
    u8 listeners[0x9f8 - 0x948];      // 0x948
    UnkDoorConfig_l8d7a88* config;  // 0x9f8
    u8 pad_0xa00[0xa10 - 0xa00];
    u32 slot_id;  // 0xa10

    bool Shielded() const { return (flags_a & kShieldFlags) || (flags_b & kShieldFlags); }
};
static_assert(__builtin_offsetof(UnkDoorLook_l8d7a88, field_0x708) == 0x708, "layout");
static_assert(__builtin_offsetof(UnkDoorLook_l8d7a88, config) == 0x9f8, "layout");
static_assert(__builtin_offsetof(UnkDoorLook_l8d7a88, slot_id) == 0xa10, "layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71008d7a88(UnkDoorLook_l8d7a88* self) {
    self->field_0x6ae = false;
    self->field_0x628 = false;
    if (UnkDoorHolder_b0251* holder = self->owner->holder) {
        if (UnkDoorGfx_b0251* gfx = holder->gfx) {
            if (self->slot_id != 0xffffffff) {
                fn_71001c2764(static_cast<UnkSlots*>(gfx->slots), self->slot_id, 0,
                              reinterpret_cast<const CVector4D*>(&g_unk_71727313a4.colours[0]), 1, true);
                fn_71001c2764(static_cast<UnkSlots*>(gfx->slots), self->slot_id, 1,
                              reinterpret_cast<const CVector4D*>(&g_unk_71727313a4.colours[1]), 1, true);
                fn_71001c2764(static_cast<UnkSlots*>(gfx->slots), self->slot_id, 3,
                              reinterpret_cast<const CVector4D*>(&g_unk_71727313a4.colours[2]), 1, true);
            }
        }
    }
    if (UnkLightingComponent2* light = reinterpret_cast<UnkLightingComponent2*>(fn_71008d5d2c(self->owner))) {
        CColor4F colour = self->config->light_colour;
        fn_71008e7e98(light, &g_unk_710164b098, &colour, 0.0f);
    }
    if (self->Shielded() || (self->flags_a & 1) || (self->flags_b & 1) || fn_71008d89b0(self->owner)) {
        f32 target;
        if (self->Shielded())
            target = 0.0f;
        else
            target = 0.3f;
        fn_71008d0c24(reinterpret_cast<UnkDoorLifeA5_b61*>(self), target, self->fade_speed);
    }
    const CColor4F* defaults = reinterpret_cast<const CColor4F*>(&g_unk_71727313d4);
    self->field_0x6b8 = defaults[0];
    self->field_0x6c8 = defaults[1];
    self->field_0x6d8 = defaults[2];
    self->field_0x6b0 = 0.0f;
    self->field_0x6b4 = 1.0f / 15.0f;
    self->field_0x624 = -1.0f;
    self->field_0x6e8 = g_unk_71727313a4.colours[0];
    self->field_0x6f8 = g_unk_71727313a4.colours[1];
    self->field_0x708 = g_unk_71727313a4.colours[2];
    fn_7100d7c48c(self->owner, &g_unk_7172731730, 0.5f, 0.0f);
    if (self->player_held) {
        self->player_held = false;
        UnkDoorPlayer_l8d7a88* player = reinterpret_cast<UnkDoorPlayer_l8d7a88*>(fn_7100dec788(g_unk_7101d47310));
        if (player) {
            if (UnkInputComponent* input = player->input)
                fn_7100872460(input, false, false, self->owner->field_0x30);
            if (UnkForcedMovementTarget_A5_b68* movement = player->movement)
                fn_71010db850(movement, self->owner->field_0x30);
        }
    }
    fn_7100874460(self->listeners, reinterpret_cast<UnkWeakTarget**>(&self->owner));
}
