#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "types.h"

// A base::global::CRntString as plain words, destroyed by fn_710007ecd4 (CRntString_Destroy).
// UnkEmptyRntString_710007e6c4 (base/global/UnkEmptyRntString_710007e6c4.h) and UnkIdString_710007eb20
// (game/UnkIdString_710007eb20.h) are destroyed the same way and also build the string.
// UnkFreedString (base/UnkFreedString.h) has the same words and destructor, aligned to 16; UnkAssignedString
// (base/UnkAssignedString.h) has the same words and an assignment.
struct UnkRntString_710007ecd4 {
    u64 field_0x0[6];

    ~UnkRntString_710007ecd4() { CRntString_Destroy(reinterpret_cast<base::global::CRntString*>(this)); }
};
static_assert(sizeof(UnkRntString_710007ecd4) == sizeof(base::global::CRntString), "UnkRntString_710007ecd4 layout");
