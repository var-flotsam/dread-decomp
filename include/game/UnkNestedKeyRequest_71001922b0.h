#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkKeyRequest_b0197.h"
#include "types.h"

// A UnkKeyRequest_b0197 with another one inside it, which fn_71001922b0, fn_710019199c and fn_7100191d40 build first.
struct UnkNestedKeyRequest_71001922b0 {
    UnkKeyRequest_b0197 field_0x0;
    u32 field_0x8;
    UnkKeyRequest_b0197 inner;  // 0xc, the nested description
};
