#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkTileEntry_l758e8c.h"

struct UnkTileEntries_l758e8c {
    base::global::CRntVector<UnkTileEntry_l758e8c> entries;

    UnkTileEntries_l758e8c(UnkTileEntries_l758e8c&&) = default;
    ~UnkTileEntries_l758e8c() { entries.Free(); }
};
