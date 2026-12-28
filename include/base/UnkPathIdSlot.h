#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/UnkSoundSystemATK.h"
#include "types.h"

// Storage for a file-path id whose release is written out by hand.
union UnkPathIdSlot {
    base::global::CFilePathStrId id;
    UnkPathIdSlot() {}
    ~UnkPathIdSlot() {}
};
