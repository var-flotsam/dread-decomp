// UnkTU1376 (CDoorLifeComponent's unit): switches the door's power on or off: its shield colours on the graphics
// slots, the light colour, the fade target, and the timeline cue that goes with the new state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/color/CColor4F.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "game/CActorComponent.h"
#include "game/CCharClassLightingComponent.h"
#include "game/UnkDoorHolder_b0251.h"
#include "game/UnkSlots.h"
#include "game/UnkStruct_71727313a4.h"
#include "game/UnkStruct_71727313d4.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU253.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

using base::color::CColor4F;
using base::math::CVector4D;

struct UnkLightingComponent2_8e7d20;
struct UnkStruct_7172731404;

struct UnkDoorOwner_l8d5e74 {
    u8 pad_0x0[0x228];
    UnkDoorHolder_b0251* holder;  // 0x228
    u8 pad_0x230[0x2e8 - 0x230];
    UnkTimelineComponent* timeline;  // 0x2e8
};

struct UnkDoorOwnerLink_l8d5e74 {
    u8 pad_0x0[0x30];
    UnkDoorOwner_l8d5e74* owner;  // 0x30
};

static const u32 kShieldFlags = 0x08000400;

struct UnkDoorPower_l8d5e74 {
    u8 pad_0x0[0x30];
    UnkDoorOwner_l8d5e74* owner;  // 0x30
    u8 pad_0x38[0x418 - 0x38];
    bool field_0x418;
    u8 pad_0x419[3];
    bool powered;  // 0x41c
    u8 pad_0x41d[0x640 - 0x41d];
    f32 alpha;  // 0x640
    u32 flags_a;  // 0x644
    u32 flags_b;  // 0x648
    u8 pad_0x64c[0x6b8 - 0x64c];
    CColor4F field_0x6b8;
    CColor4F field_0x6c8;
    CColor4F field_0x6d8;
    CColor4F field_0x6e8;
    CColor4F field_0x6f8;
    CColor4F field_0x708;
    u8 pad_0x718[0xa10 - 0x718];
    u32 slot_id;  // 0xa10

    bool Shielded() const { return (flags_a & kShieldFlags) || (flags_b & kShieldFlags); }
};
static_assert(__builtin_offsetof(UnkDoorPower_l8d5e74, alpha) == 0x640, "layout");
static_assert(__builtin_offsetof(UnkDoorPower_l8d5e74, flags_a) == 0x644, "layout");
static_assert(__builtin_offsetof(UnkDoorPower_l8d5e74, slot_id) == 0xa10, "layout");

// Sets the colour of one of the door's slots on its graphics.
static inline void SetSlotColour(u32 id, UnkDoorGfx_b0251* gfx, u32 kind, const CColor4F* colour) {
    fn_71001c2764(static_cast<UnkSlots*>(gfx->slots), id, kind, reinterpret_cast<const CVector4D*>(colour), 1, true);
}

// Keeps the alpha of the door's slot, 0 when it has none.
static inline void ReadSlotAlpha(UnkDoorPower_l8d5e74* self) {
    UnkDoorGfx_b0251* gfx = self->owner->holder->gfx;
    base::math::UnkVector4D colour(1.0f, 1.0f, 1.0f, 1.0f);
    f32 alpha = 0.0f;
    if (self->slot_id != 0xffffffff) {
        fn_71001c287c(gfx->slots, self->slot_id, 0, &colour, 1);
        alpha = colour.w;
    }
    self->alpha = alpha;
}

static inline bool HasCue(UnkTimelineComponent* timeline, const u64* cue) {
    return timeline && fn_7100a2c13c(timeline, cue);
}

static inline void PlayCue(UnkTimelineComponent* timeline, const u64* cue, const u32* layers) {
    fn_7100a2cb7c(timeline, cue, layers, false, -1.0f);
}

void fn_71008d5e74(UnkDoorLock* door, bool on) {
    UnkDoorPower_l8d5e74* self = reinterpret_cast<UnkDoorPower_l8d5e74*>(door);
    self->powered = on;
    UnkDoorHolder_b0251* holder = self->owner->holder;
    if (on) {
        if (holder) {
            if (UnkDoorGfx_b0251* gfx = holder->gfx) {
                if (self->slot_id != 0xffffffff) {
                    SetSlotColour(self->slot_id, gfx, 0, &g_unk_71727313a4.colours[0]);
                    SetSlotColour(self->slot_id, gfx, 1, &g_unk_71727313a4.colours[1]);
                    SetSlotColour(self->slot_id, gfx, 3, &g_unk_71727313a4.colours[2]);
                }
            }
        }
        self->field_0x6e8 = g_unk_71727313a4.colours[0];
        self->field_0x6f8 = g_unk_71727313a4.colours[1];
        self->field_0x708 = g_unk_71727313a4.colours[2];
        const CColor4F* defaults = reinterpret_cast<const CColor4F*>(&g_unk_71727313d4);
        self->field_0x6b8 = defaults[0];
        self->field_0x6c8 = defaults[1];
        self->field_0x6d8 = defaults[2];
        if (self->Shielded() || (self->flags_a & 1) || (self->flags_b & 1) || fn_71008d89b0(self->owner)) {
            f32 target;
            if (self->Shielded())
                target = 0.0f;
            else
                target = 0.3f;
            fn_71008d0c24(reinterpret_cast<UnkDoorLifeA5_b61*>(self), target, 0.0f);
        }
        if (!self->field_0x418)
            fn_71008d498c(reinterpret_cast<UnkDoorLife_b44a2*>(self), 0, 0, 0);
        UnkTimelineComponent* timeline = self->owner->timeline;
        u64 cue = 0x26d004f0eb65c5c5;
        if (HasCue(timeline, &cue)) {
            base::reflection::UnkReflTypeIdArg mask;
            mask.id = base::global::timeline::AllLayers().bits;
            PlayCue(timeline, &cue, &mask.id);
        }
    } else {
        if (holder) {
            if (holder->gfx) {
                const CColor4F* off = reinterpret_cast<const CColor4F*>(&g_unk_7172731404);
                self->field_0x6b8 = off[0];
                self->field_0x6c8 = off[1];
                self->field_0x6d8 = off[2];
                if (self->slot_id != 0xffffffff) {
                    UnkDoorGfx_b0251* gfx = self->owner->holder->gfx;
                    SetSlotColour(self->slot_id, gfx, 0, &self->field_0x6b8);
                    SetSlotColour(self->slot_id, gfx, 1, &self->field_0x6c8);
                    SetSlotColour(self->slot_id, gfx, 3, &self->field_0x6d8);
                }
            }
        }
        const CColor4F* defaults = reinterpret_cast<const CColor4F*>(&g_unk_71727313d4);
        self->field_0x6e8 = defaults[0];
        self->field_0x6f8 = defaults[1];
        self->field_0x708 = defaults[2];
        ReadSlotAlpha(self);
        fn_71008d0c24(reinterpret_cast<UnkDoorLifeA5_b61*>(self), 0.0f, 0.0f);
        UnkTimelineComponent* timeline = self->owner->timeline;
        if (fn_710024fb2c(reinterpret_cast<UnkActivatable_b48*>(self))) {
            u64 cue = 0x5527b65b5c87ab5d;
            if (HasCue(timeline, &cue)) {
                base::reflection::UnkReflTypeIdArg mask;
                mask.id = base::global::timeline::AllLayers().bits;
                PlayCue(timeline, &cue, &mask.id);
            }
        } else {
            u64 cue = 0x0f36ba914435ba35;
            if (HasCue(timeline, &cue)) {
                base::reflection::UnkReflTypeIdArg mask;
                mask.id = base::global::timeline::AllLayers().bits;
                PlayCue(timeline, &cue, &mask.id);
            }
        }
    }
    if (UnkUnit2186Object* light = fn_71008d5d2c(self->owner))
        fn_71008e7d20(reinterpret_cast<UnkLightingComponent2_8e7d20*>(light), &g_unk_710164b098, self->powered);
}
