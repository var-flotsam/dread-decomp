#pragma once

// The batalloon AI component, as far as its update functions read it. Names and layouts are placeholders.
#include "types.h"

struct UnkAnimationComponent;
struct UnkBatalloonMovementHolder_l3de5f4;
struct UnkBatalloonStates_l3de5f4;

struct UnkBatalloonPos_l3de5f4 {
    f32 x, y, z;
};

struct UnkBatalloonOwner_l3de5f4 {
    u8 pad_0x0[0x44];
    f32 x;  // +0x44
    u8 pad_0x48[0xc];
    f32 y;  // +0x54
    u8 pad_0x58[0xc];
    f32 z;  // +0x64
    u8 pad_0x68[0x1b0];
    UnkBatalloonMovementHolder_l3de5f4* movementHolder;  // +0x218
    UnkAnimationComponent* animation;                     // +0x220
    u8 pad_0x228[0x70];
    UnkBatalloonStates_l3de5f4* states;  // +0x298

    UnkBatalloonPos_l3de5f4 GetPos() const { return UnkBatalloonPos_l3de5f4{x, y, z}; }
};

struct UnkBatalloonAIComponent {
    u8 pad_0x0[0x30];
    UnkBatalloonOwner_l3de5f4* owner;  // +0x30
    u8 pad_0x38[0x146a1];
    bool bReceivingCall;  // +0x146d9
    u8 pad_0x146da[0x2];
    f32 field_0x146dc;
    u8 pad_0x146e0[0x18];
    UnkBatalloonPos_l3de5f4 last_pos;  // +0x146f8
    f32 rest_time;                     // +0x14704
};
static_assert(__builtin_offsetof(UnkBatalloonAIComponent, field_0x146dc) == 0x146dc, "");
static_assert(__builtin_offsetof(UnkBatalloonAIComponent, last_pos) == 0x146f8, "");
