#pragma once

// sound::CAudioMaterial, a reflected class (0x50 bytes) with one reflected field, vFiles: the files of one material of a
// sound::CAudioPreset, which holds sixteen, one for each base::snd::EMaterial. The second list has no reflected name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <array>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"

namespace sound {

class CAudioMaterial {
public:
    base::global::CRntVector<base::global::CFilePathStrId> vFiles;        // 0x0
    // 0x28: the files it holds in the sound system: fn_71010366a4, the material's AfterDeserialization, lets go of those
    // the list it is given lacks and asks for the new ones (the name is inferred).
    base::global::CRntVector<base::global::CFilePathStrId> loaded_files;
};
static_assert(sizeof(CAudioMaterial) == 0x50, "sound::CAudioMaterial size");

}  // namespace sound
