#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"

// A list of ids read from or stored to a blackboard; freed on destruction.
struct UnkFreedIdList : base::global::CRntVector<base::global::CStrId> {
    UnkFreedIdList() : base::global::CRntVector<base::global::CStrId>(0xf) {}
    ~UnkFreedIdList() { Free(); }
};
