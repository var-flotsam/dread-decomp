#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "types.h"

// The block sent to turn an actor (vtable g_unk_7101a24b58).
struct UnkTurnQuery {
    void** vtable;
    base::math::CVector3D field_0x8;
    u8 field_0x14;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    // Fills the query to turn the actor the way `dir` points.
    void Set(const base::math::CVector3D& dir) {
        vtable = g_unk_7101a24b58 + 2;
        field_0x1c = 0;
        field_0x34 = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = 0;
        field_0x8 = dir;
        field_0x14 = 1;
    }
};
static_assert(sizeof(UnkTurnQuery) == 0x38, "UnkTurnQuery layout");
