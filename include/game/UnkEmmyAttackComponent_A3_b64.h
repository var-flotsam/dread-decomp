#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/reflection/UnkReflCast.h"

struct UnkTileHitLink1_A3_b64 {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* object;
};

struct UnkTileHitLink0_A3_b64 {
    u8 pad_0x0[0x10];
    UnkTileHitLink1_A3_b64* link;
};

struct UnkTileHit_A3_b64 {
    u8 pad_0x0[0x10];
    UnkTileHitLink0_A3_b64* link;
    u8 pad_0x18[0xc];
    u8 at[1];  // 0x24
};

struct UnkTileHitOwner_A3_b64 {
    u8 pad_0x0[0x240];
    base::reflection::ReflectedObject* ai;
    u8 pad_0x248[0x18];
    void* field_0x260;
};

struct UnkEmmyAttackComponent_A3_b64 {
    u8 pad_0x0[0x30];
    UnkTileHitOwner_A3_b64* owner;
};
