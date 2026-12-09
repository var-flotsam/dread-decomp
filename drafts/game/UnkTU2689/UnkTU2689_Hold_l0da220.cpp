// Unit 2689 (the player movement): fn_71010da220 starts the held state (+0x18b0): stores its three values,
// registers the item at +0x18d8 with the item list, locks the owner's input, plays the hold timeline id,
// saves the current movement parameters and adds the unit's key to g_unk_71726af0a8. Names and layouts are
// placeholders.
#include <cfloat>
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CInputComponent.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU2732.h"
#include "game/UnkTimelineCalls.h"
#include "types.h"

using base::global::CStrId;

struct UnkDoorKeyOwner_dae8a4;
extern CStrId g_unk_7172a03e20 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a03e38 __attribute__((visibility("hidden")));

struct UnkHoldOwner_l0da220 {
    u8 pad_0x0[0x1d8];
    UnkInputComponent* input;  // 0x1d8
    u8 pad_0x1e0[0x108];
    UnkTimelineComponent* timeline;  // 0x2e8
};

struct UnkHoldIds_l0da220 {
    u8 pad_0x0[0x70];
    CStrId hold;  // 0x70
};

struct UnkVec3_l0da220 {
    f32 x, y, z;
};

struct UnkVec2_l0da220 {
    f32 x, y;
};

// The movement parameters (+0x284 now, +0x338 saved).
struct UnkMoveParams_l0da220 {
    UnkVec3_l0da220 field_0x0;
    UnkVec3_l0da220 field_0xc;
    UnkVec2_l0da220 field_0x18;
    UnkVec2_l0da220 field_0x20;
    f32 field_0x28;
    f32 field_0x2c;
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    UnkVec2_l0da220 field_0x40;
    f32 field_0x48;
    UnkVec2_l0da220 field_0x4c;
    f32 field_0x54;
    f32 field_0x58;
};
static_assert(sizeof(UnkMoveParams_l0da220) == 0x5c, "layout");

// The held state at +0x18b0.
struct UnkHoldState_l0da220 {
    bool held;
    u8 pad_0x1[0x3];
    u32 field_0x4;
    u32 field_0x8;
    f32 field_0xc;
    f32 field_0x10;
    f32 field_0x14;
    f32 field_0x18;
    f32 field_0x1c;
    bool field_0x20;
    u8 pad_0x21[0x7];
};

struct UnkHoldMovement_l0da220 {
    u8 pad_0x0[0x30];
    UnkHoldOwner_l0da220* owner;  // 0x30
    u8 pad_0x38[0x24c];
    UnkMoveParams_l0da220 params;  // 0x284
    u8 pad_0x2e0[0x58];
    UnkMoveParams_l0da220 saved;  // 0x338
    u8 pad_0x394[0x42c];
    UnkHoldIds_l0da220* ids;  // 0x7c0
    u8 pad_0x7c8[0x10e8];
    UnkHoldState_l0da220 hold;  // 0x18b0
    u8 item[0x8];  // 0x18d8
};
static_assert(__builtin_offsetof(UnkHoldMovement_l0da220, params) == 0x284, "layout");
static_assert(__builtin_offsetof(UnkHoldMovement_l0da220, saved) == 0x338, "layout");
static_assert(__builtin_offsetof(UnkHoldMovement_l0da220, ids) == 0x7c0, "layout");
static_assert(__builtin_offsetof(UnkHoldMovement_l0da220, hold) == 0x18b0, "layout");
static_assert(__builtin_offsetof(UnkHoldMovement_l0da220, item) == 0x18d8, "layout");

void fn_71010da220(UnkPlayerMovementD_b0204* movement, f32 a, f32 b, f32 c) {
    auto* self = reinterpret_cast<UnkHoldMovement_l0da220*>(movement);
    UnkHoldState_l0da220& hold = self->hold;
    if (hold.held)
        return;
    hold.held = true;
    hold.field_0x20 = false;
    hold.field_0x4 = 0;
    hold.field_0x8 = 0;
    hold.field_0xc = a;
    hold.field_0x10 = b;
    hold.field_0x14 = 0.0f;
    hold.field_0x18 = c;
    hold.field_0x1c = FLT_MAX;
    if (!g_unk_7172729910) {
        void* list = AllocateObject(0x2208, 0x3f);
        fn_710119aee8(list);
        g_unk_7172729910 = list;
    }
    fn_710119ba7c(static_cast<UnkItemList*>(g_unk_7172729910),
                  reinterpret_cast<UnkListedItem_710119ba7c*>(self->item));
    if (UnkInputComponent* input = self->owner->input)
        fn_7100872460(input, true, false, &g_unk_7172a03e20);
    if (UnkTimelineComponent* timeline = self->owner->timeline) {
        base::reflection::UnkReflTypeIdArg mask;
        u64 key = self->ids->hold.data->Key();
        mask.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, &key, &mask.id, false, -1.0f);
    }
    UnkMoveParams_l0da220& saved = self->saved;
    const UnkMoveParams_l0da220& params = self->params;
    saved.field_0x0 = params.field_0x0;
    saved.field_0xc = params.field_0xc;
    saved.field_0x18 = params.field_0x18;
    saved.field_0x20 = params.field_0x20;
    saved.field_0x28 = params.field_0x28;
    saved.field_0x2c = params.field_0x2c;
    saved.field_0x30 = params.field_0x30;
    saved.field_0x34 = params.field_0x34;
    saved.field_0x38 = params.field_0x38;
    saved.field_0x3c = params.field_0x3c;
    saved.field_0x40 = params.field_0x40;
    saved.field_0x48 = params.field_0x48;
    saved.field_0x4c = params.field_0x4c;
    saved.field_0x54 = params.field_0x54;
    saved.field_0x58 = params.field_0x58;
    fn_7100dae8a4(reinterpret_cast<UnkDoorKeyOwner_dae8a4*>(g_unk_71726af0a8), true, &g_unk_7172a03e38);
}
