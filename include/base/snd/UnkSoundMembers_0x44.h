#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/UnkSound.h"
#include "types.h"

// The members of a sound at +0x44, +0xec and +0x11a, which UnkSound leaves in its padding.
inline f32 SoundFloat_0x44(const UnkSound* sound) {
    return *reinterpret_cast<const f32*>(sound->pad_0x14 + (0x44 - 0x14));
}
inline f32 SoundFloat_0xec(const UnkSound* sound) {
    return *reinterpret_cast<const f32*>(sound->pad_0x88 + (0xec - 0x88));
}
inline bool SoundBool_0x11a(const UnkSound* sound) {
    return *reinterpret_cast<const bool*>(sound->pad_0x119 + (0x11a - 0x119));
}
