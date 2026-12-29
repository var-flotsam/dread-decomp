#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "types.h"

// A source as the sound manager's play functions take it: its name, its file path and the resolved preset.
template <class Preset>
struct UnkSoundSource {
    base::global::CStrId id;
    base::global::CFilePathStrId path;
    Preset* preset;
};
