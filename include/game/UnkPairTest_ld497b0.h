#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBounds_ld47a40.h"
#include "types.h"

struct UnkShape_ld47a40;
struct UnkWorld_ld47a40;

struct UnkPairTest_ld497b0 {
    UnkShape_ld47a40*& shape;
    u32& value;
    u32& layers;
    u16& flags;
    f32& time;
    const UnkBounds_ld47a40& bounds;
    UnkWorld_ld47a40* world;
};
