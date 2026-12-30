#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/snd/UnkSound.h"
#include "types.h"

// The members of a sound at +0x90 and +0x11c, which UnkSound leaves in its padding.
inline const base::global::CFilePathStrId& SoundFilePathStrId_0x90(const UnkSound* sound) {
    return *reinterpret_cast<const base::global::CFilePathStrId*>(sound->pad_0x88 + (0x90 - 0x88));
}
inline bool SoundBool_0x11c(const UnkSound* sound) {
    return *reinterpret_cast<const bool*>(sound->pad_0x119 + (0x11c - 0x119));
}
