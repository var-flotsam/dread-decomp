#pragma once

// UnkTU441: functions and globals of this translation unit that other files use (tools/tu_map.py unit 441,
// 0x710035d4e0-0x710035debc). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkRenderItemPair_b64a2;
struct UnkQuadNode_ovb0259;

extern u32 g_unk_71726b21d4 __attribute__((visibility("hidden")));  // Live pairs.
UnkQuadNode_ovb0259* fn_710035d9e0(void* pool, const base::global::CFilePathStrId* path, UnkQuadNode_ovb0259** out, const base::global::CStrId* name);
void fn_710035d4e0(void* member);
void fn_710035d4ec(UnkRenderItemPair_b64a2* self);
void fn_710035d558(UnkRenderItemPair_b64a2* self);
struct UnkFadeQuads_ovb0259;
// Creates the pair's two quads once (src/game/UnkTU441/UnkTU441_Fade_ovb0259.cpp).
void fn_710035d7bc(UnkFadeQuads_ovb0259* self);
// Sizes, colours and places the bar of the pair for `t` (clamped to [0, 1]); instead releases the pair when
// the AI tunables' flag at +0x28 is clear or the current camera controller is of the class fn_71010e7f90
// gives (src/game/UnkTU441/fn_710035d5c4.cpp).
void fn_710035d5c4(UnkFadeQuads_ovb0259* self, f32 t);
