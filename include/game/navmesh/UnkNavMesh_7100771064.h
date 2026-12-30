#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkIdKindKey.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

// The navigation mesh, of which +0x310 on is known here: arrays of UnkIdKindKey, a string id for each and
// their count.
struct UnkNavMesh_7100771064 {
    u8 pad_0x0[0x310];
    base::global::CRntVector<UnkIdKindKey>* values;  // 0x310
    base::global::CStrId* keys;
    u32 count;
};
