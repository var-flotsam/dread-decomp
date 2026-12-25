#pragma once

// CCharClassMushroomPlatformComponent: functions of this translation unit that other files call (tools/tu_map.py unit 1345,
// 0x710088a0b8-0x710088d2c4). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkMushroomLinkTarget_ov110;
void fn_710088c874(UnkMushroomLinkTarget_ov110* list, UnkMushroomLinkTarget_ov110** slot);
void fn_710088d004(void* list, void** slot);
struct UnkMushroomSmA5_b61;
// The callback of the listener at +0x4e8 (src/game/UnkStateMachineSetA5_b61.cpp).
bool fn_710088cea8(UnkMushroomSmA5_b61* self, const u8* message);
extern void* g_unk_7101a7c210[];  // the component's vtable
extern void* g_unk_7101a7c4a8[];  // the vtable of its state machine (+0x260)
