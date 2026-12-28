#pragma once

// The spot for two bodies side by side that the E.M.M.I.'s grab looks for (tools/tu_map.py unit 800).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkVec3Bits.h"
#include "types.h"

struct UnkActor;

struct UnkGrabSide {
    f32 values[6];
};

struct UnkGrabSpotHead {
    bool found;         // 0x0
    UnkVec3Bits point;  // 0x4
    f32 field_0x10[9];
    UnkGrabSide side_a;  // 0x34
    UnkGrabSide side_b;  // 0x4c
    u32 field_0x64;
};

struct UnkGrabSpot {
    UnkGrabSpotHead head = UnkGrabSpotHead();
    f32 field_0x68 = 1.0f;
    f32 field_0x6c[7] = {};
    u64 field_0x88;  // unset in the original when the search returns
};
static_assert(sizeof(UnkGrabSpot) == 0x90, "UnkGrabSpot layout");

// Looks for a spot for the two bodies, starting at the spot's point.
void fn_71005084dc(UnkActor* owner, UnkGrabSpot* spot, UnkGrabSide* first, UnkGrabSide* second, f32 first_speed,
                   f32 second_speed, f32 a, f32 b, f32 c, f32 range, bool flag, const f32* extra);
