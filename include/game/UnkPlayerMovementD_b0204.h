#pragma once

// The player movement as unit 2689's functions on its held state (+0x18b0) see it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "types.h"

struct UnkInputComponent;
struct UnkTimelineComponent;

struct UnkMovementOwner_l0da220 {
    u8 pad_0x0[0x1d8];
    UnkInputComponent* input;  // 0x1d8
    u8 pad_0x1e0[0x40];
    void* animation;  // 0x220
    u8 pad_0x228[0xc0];
    UnkTimelineComponent* timeline;  // 0x2e8
};

// The timeline ids the movement plays.
struct UnkMovementIds_l0da220 {
    u8 pad_0x0[0x70];
    base::global::CStrId hold;     // 0x70
    base::global::CStrId release;  // 0x78
    u8 pad_0x80[0x8];
    base::global::CStrId release_b;  // 0x88
    base::global::CStrId release_a;  // 0x90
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
    base::math::Vector3 field_0x0;
    base::math::Vector3 field_0xc;
    UnkVector2_l0da220 field_0x18;
    base::math::Vector3 field_0x20;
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
        field_0xc.x = other.field_0xc.x;
        field_0xc.y = other.field_0xc.y;
        field_0xc.z = other.field_0xc.z;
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

struct UnkPlayerMovementD_b0204 {
    u8 pad_0x0[0x30];
    UnkMovementOwner_l0da220* owner;  // 0x30
    u8 pad_0x38[0x24c];
    UnkMoveState_l0da220 current;  // 0x284
    u8 pad_0x2e0[0x58];
    UnkMoveState_l0da220 saved;  // 0x338
    u8 pad_0x394[0x42c];
    UnkMovementIds_l0da220* ids;  // 0x7c0
    u8 pad_0x7c8[0x10dc];
    bool field_0x18a4;
    u8 pad_0x18a5[0x3];
    f32 field_0x18a8;
    f32 field_0x18ac;
    UnkHoldState_l0da220 hold;  // 0x18b0
    u8 pad_0x18d4[0x4];
    u8 item[0x8];  // 0x18d8
};
static_assert(__builtin_offsetof(UnkPlayerMovementD_b0204, saved) == 0x338, "layout");
static_assert(__builtin_offsetof(UnkPlayerMovementD_b0204, field_0x18a4) == 0x18a4, "layout");
static_assert(__builtin_offsetof(UnkPlayerMovementD_b0204, hold) == 0x18b0, "layout");
static_assert(__builtin_offsetof(UnkPlayerMovementD_b0204, item) == 0x18d8, "layout");
