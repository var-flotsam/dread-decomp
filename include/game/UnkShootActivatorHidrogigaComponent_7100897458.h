#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "types.h"

// A CShootActivatorHidrogigaComponent (reflected/CShootActivatorHidrogigaComponent.h) with its CGameLink
// wpWaterNozzle (+0x5c0) in parts: the 0x28 bytes at +0x5c8 given to fn_7100353be8, the state, and the counted
// reference assigned from the result when the state is 1, which then becomes 2. UnkResolvedLink
// (game/UnkResolvedLink.h) is a view of such a link.
struct UnkShootActivatorHidrogigaComponent_7100897458 {
    u8 pad_0x0[0x5c8];
    u8 field_0x5c8[0x28];
    u32 state;
    u32 pad_0x5f4;
    base::CountedRef field_0x5f8;
};
