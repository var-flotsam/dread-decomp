#pragma once

// Unit 441's pair of coloured bars (a boss's life bar: the bar and its grey back), 0x18 bytes. fn_710035d7bc
// creates the two quads and places the back at `origin`; fn_710035d5c4 sizes, colours and places the bar.
// The release functions (fn_710035d4ec, fn_710035d558) see only its first 0x10 bytes, as
// UnkRenderItemPair_b64a2 (game/UnkRenderItemPair_b64a2.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkQuadNode_ovb0259.h"
#include "types.h"

struct UnkFadeQuads_ovb0259 {
    UnkQuadNode_ovb0259* second;    // 0x0, the grey back
    UnkQuadNode_ovb0259* first;     // 0x8, the coloured bar
    base::math::CVector2D origin;   // 0x10
};
static_assert(sizeof(UnkFadeQuads_ovb0259) == 0x18, "UnkFadeQuads_ovb0259 layout");
