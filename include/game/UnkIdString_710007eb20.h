#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkTU57.h"
#include "types.h"

// An id as a string (fn_710007eb20), destroyed as one.
struct UnkIdString_710007eb20 {
    alignas(8) u8 storage[sizeof(base::global::CRntString)];

    base::global::CRntString* Str() { return reinterpret_cast<base::global::CRntString*>(storage); }
    explicit UnkIdString_710007eb20(const base::global::CStrId& id) {
        CRntString_ConstructFromStrId(Str(), reinterpret_cast<const UnkPooledStrId*>(&id));
    }
    ~UnkIdString_710007eb20() { CRntString_Destroy(Str()); }
};
