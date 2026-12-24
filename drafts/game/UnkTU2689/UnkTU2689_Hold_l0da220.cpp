// Unit 2689 (the player movement): fn_71010da220 starts the held state (+0x18b0): registers the item at +0x18d8
// with the item list, locks the owner's input, plays the hold's timeline id, saves the movement state (+0x284)
// into +0x338 and adds the unit's key to g_unk_71726af0a8.
// Inferred names, layouts and comments are unchecked unless marked.
#include <float.h>

#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CInputComponent.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU2732.h"
#include "game/UnkTimelineCalls.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

struct UnkDoorKeyOwner_dae8a4;
extern CStrId g_unk_7172a03e20 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a03e38 __attribute__((visibility("hidden")));

struct UnkMovementOwner_l0da220 {
    u8 pad_0x0[0x1d8];
    UnkInputComponent* input;  // 0x1d8
    u8 pad_0x1e0[0x108];
    UnkTimelineComponent* timeline;  // 0x2e8
};

struct UnkMovementIds_l0da220 {
    u8 pad_0x0[0x70];
    CStrId hold;  // 0x70
};

// Two floats copied one after the other, as base::math::Vector3 copies its three.
struct UnkVector2_l0da220 {
    f32 x, y;

    UnkVector2_l0da220& operator=(const UnkVector2_l0da220& other) {
        x = other.x;
        y = other.y;
        return *this;
    }
};

// The held state at +0x18b0.
struct UnkHoldState_l0da220 {
    bool held;
    u8 pad_0x1[0x3];
    f32 field_0x4;
    f32 field_0x8;
    f32 field_0xc;
    f32 field_0x10;
    f32 field_0x14;
    f32 field_0x18;
    f32 field_0x1c;
    bool field_0x20;
};

struct UnkPlayerMovementD_b0204 {
    u8 pad_0x0[0x30];
    UnkMovementOwner_l0da220* owner;  // 0x30
    u8 pad_0x38[0x24c];
    // The movement state, which the hold saves from +0x338 on and later restores.
    Vector3 field_0x284;
    Vector3 field_0x290;
    UnkVector2_l0da220 field_0x29c;
    Vector3 field_0x2a4;
    f32 field_0x2b0;
    f32 field_0x2b4;
    f32 field_0x2b8;
    f32 field_0x2bc;
    f32 field_0x2c0;
    UnkVector2_l0da220 field_0x2c4;
    f32 field_0x2cc;
    UnkVector2_l0da220 field_0x2d0;
    f32 field_0x2d8;
    f32 field_0x2dc;
    u8 pad_0x2e0[0x58];
    Vector3 field_0x338;
    Vector3 field_0x344;
    UnkVector2_l0da220 field_0x350;
    Vector3 field_0x358;
    f32 field_0x364;
    f32 field_0x368;
    f32 field_0x36c;
    f32 field_0x370;
    f32 field_0x374;
    UnkVector2_l0da220 field_0x378;
    f32 field_0x380;
    UnkVector2_l0da220 field_0x384;
    f32 field_0x38c;
    f32 field_0x390;
    u8 pad_0x394[0x42c];
    UnkMovementIds_l0da220* ids;  // 0x7c0
    u8 pad_0x7c8[0x10e8];
    UnkHoldState_l0da220 hold;  // 0x18b0
    u8 pad_0x18d4[0x4];
    u8 item[0x8];  // 0x18d8
};
static_assert(__builtin_offsetof(UnkPlayerMovementD_b0204, field_0x338) == 0x338, "layout");
static_assert(__builtin_offsetof(UnkPlayerMovementD_b0204, hold) == 0x18b0, "layout");
static_assert(__builtin_offsetof(UnkPlayerMovementD_b0204, item) == 0x18d8, "layout");

void fn_71010da220(UnkPlayerMovementD_b0204* self, f32 a, f32 b, f32 c) {
    if (self->hold.held)
        return;
    self->hold.field_0x20 = false;
    self->hold.held = true;
    self->hold.field_0x4 = 0.0f;
    self->hold.field_0x8 = 0.0f;
    self->hold.field_0xc = a;
    self->hold.field_0x10 = b;
    self->hold.field_0x14 = 0.0f;
    self->hold.field_0x18 = c;
    self->hold.field_0x1c = FLT_MAX;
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
    self->field_0x338 = self->field_0x284;
    self->field_0x344 = self->field_0x290;
    self->field_0x350 = self->field_0x29c;
    self->field_0x358 = self->field_0x2a4;
    self->field_0x364 = self->field_0x2b0;
    self->field_0x368 = self->field_0x2b4;
    self->field_0x36c = self->field_0x2b8;
    self->field_0x370 = self->field_0x2bc;
    self->field_0x374 = self->field_0x2c0;
    self->field_0x378 = self->field_0x2c4;
    self->field_0x380 = self->field_0x2cc;
    self->field_0x384 = self->field_0x2d0;
    self->field_0x38c = self->field_0x2d8;
    self->field_0x390 = self->field_0x2dc;
    fn_7100dae8a4(reinterpret_cast<UnkDoorKeyOwner_dae8a4*>(g_unk_71726af0a8), true, &g_unk_7172a03e38);
}
