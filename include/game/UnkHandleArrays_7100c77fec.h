#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkHandleRef_lc77fec.h"
#include "types.h"

// Weak handles, with the additions and the removals queued while they are walked.
struct UnkHandleArrays_7100c77fec {
    u8 unk_0x0[0x10];
    base::global::CRntVector<UnkHandleRef_lc77fec> handles;         // 0x10
    bool iterating;                                                 // 0x38
    base::global::CRntVector<UnkHandleRef_lc77fec> pendingAdds;     // 0x40
    base::global::CRntVector<UnkHandleRef_lc77fec> pendingRemoves;  // 0x68
};
