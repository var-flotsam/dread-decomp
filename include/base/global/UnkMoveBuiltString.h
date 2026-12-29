#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "types.h"

// A string moved by its move constructor (fn_710007eab4). It has no destructor: its owner destroys it.
struct UnkMoveBuiltString {
    u8 data[0x30];

    UnkMoveBuiltString(UnkMoveBuiltString&& other) {
        CRntString_MoveConstruct(reinterpret_cast<base::global::CRntString*>(this),
                                 reinterpret_cast<base::global::CRntString*>(&other));
    }
};
