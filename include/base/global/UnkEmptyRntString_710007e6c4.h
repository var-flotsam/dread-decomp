#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "game/UnkTU57.h"
#include "types.h"

// A string built empty (fn_710007e6c4) and destroyed out of line.
struct UnkEmptyRntString_710007e6c4 {
    alignas(8) u8 storage[sizeof(base::global::CRntString)];

    UnkEmptyRntString_710007e6c4() { fn_710007e6c4(storage); }
    ~UnkEmptyRntString_710007e6c4() { CRntString_Destroy(Str()); }
    base::global::CRntString* Str() { return reinterpret_cast<base::global::CRntString*>(storage); }
};
