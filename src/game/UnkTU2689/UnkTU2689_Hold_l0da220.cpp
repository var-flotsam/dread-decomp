// Unit 2689 (the player movement): fn_71010da220 starts the held state (+0x18b0): registers the item at +0x18d8
// with the item list, locks the owner's input, plays the hold's timeline id, saves the movement state (+0x284)
// into +0x338 and adds the unit's key to g_unk_71726af0a8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>

#include "../../game_s2/UnkSpitSend.h"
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

// Vectors copied component by component.
struct UnkVector2_l0da220 {
    f32 x, y;

    UnkVector2_l0da220& operator=(const UnkVector2_l0da220& other) {
        x = other.x;
        y = other.y;
        return *this;
    }
};

// The movement state the hold saves and later restores.
struct UnkMoveState_l0da220 {
    Vector3 field_0x0;
    Vector3 field_0xc;
    UnkVector2_l0da220 field_0x18;
    Vector3 field_0x20;
    f32 field_0x2c;
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    UnkVector2_l0da220 field_0x40;
    f32 field_0x48;
    UnkVector2_l0da220 field_0x4c;
    f32 field_0x54;
    f32 field_0x58;

    UnkMoveState_l0da220& operator=(const UnkMoveState_l0da220& other) {
        field_0x0 = other.field_0x0;
        field_0xc = other.field_0xc;
        field_0x18 = other.field_0x18;
        field_0x20 = other.field_0x20;
        field_0x2c = other.field_0x2c;
        field_0x30 = other.field_0x30;
        field_0x34 = other.field_0x34;
        field_0x38 = other.field_0x38;
        field_0x3c = other.field_0x3c;
        field_0x40 = other.field_0x40;
        field_0x48 = other.field_0x48;
        field_0x4c = other.field_0x4c;
        field_0x54 = other.field_0x54;
        field_0x58 = other.field_0x58;
        return *this;
    }
};
static_assert(sizeof(UnkMoveState_l0da220) == 0x5c, "layout");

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

struct UnkPlayerMovement_l0da220 {
    u8 pad_0x0[0x30];
    UnkMovementOwner_l0da220* owner;  // 0x30
    u8 pad_0x38[0x24c];
    UnkMoveState_l0da220 current;  // 0x284
    u8 pad_0x2e0[0x58];
    UnkMoveState_l0da220 saved;  // 0x338
    u8 pad_0x394[0x42c];
    UnkMovementIds_l0da220* ids;  // 0x7c0
    u8 pad_0x7c8[0x10e8];
    UnkHoldState_l0da220 hold;  // 0x18b0
    u8 pad_0x18d4[0x4];
    u8 item[0x8];  // 0x18d8
};
static_assert(__builtin_offsetof(UnkPlayerMovement_l0da220, saved) == 0x338, "layout");
static_assert(__builtin_offsetof(UnkPlayerMovement_l0da220, hold) == 0x18b0, "layout");
static_assert(__builtin_offsetof(UnkPlayerMovement_l0da220, item) == 0x18d8, "layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71010da220(UnkPlayerMovementD_b0204* data, f32 a, f32 b, f32 c) {
    UnkPlayerMovement_l0da220* self = reinterpret_cast<UnkPlayerMovement_l0da220*>(data);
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
    self->saved = self->current;
    fn_7100dae8a4(reinterpret_cast<UnkDoorKeyOwner_dae8a4*>(g_unk_71726af0a8), true, &g_unk_7172a03e38);
}
