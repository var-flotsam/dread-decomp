#pragma once

// UnkEntry_cu: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/ErasedValueVector.h"
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU341.h"
#include "types.h"

struct UnkEntry_cu {
    UnkHalf_cu first;
    UnkHalf_cu second;
    UnkEntry_cu(UnkEntry_cu&& other)
        : first(static_cast<UnkHalf_cu&&>(other.first)), second(static_cast<UnkHalf_cu&&>(other.second)) {}
    ~UnkEntry_cu() { fn_7100778228(reinterpret_cast<UnkPair_7100778228*>(this)); }
};
