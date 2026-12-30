#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflStatics.h"
#include "types.h"

// A UnkReflTypeIdArg passed by value to a helper that calls CAnimationComponent_SendActionToTrack (0x7101176690) with
// its address: the copy constructor makes the caller pass the address of a copy. UnkFlags_7101176ea8
// (game/UnkFlags_7101176ea8.h) is the 4-byte type game/UnkActionSend.h passes for the same arguments.
struct UnkTypeIdArg_7101176690 {
    base::reflection::UnkReflTypeIdArg field_0x0;

    UnkTypeIdArg_7101176690() {}
    UnkTypeIdArg_7101176690(u32 bits) { field_0x0.id = bits; }
    UnkTypeIdArg_7101176690(const UnkTypeIdArg_7101176690& other) { field_0x0.id = other.field_0x0.id; }
};
