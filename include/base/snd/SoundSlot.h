#pragma once

// base::snd::SoundSlot: the sound system's record for one slot of its pool of sounds: the sound the slot
// holds and how many times the slot has been given back to the pool. Giving a sound back increments the
// count (ReturnVoice_b56, src/base/snd/UnkSoundVoiceList_b56.cpp), so a base::snd::SoundHandle taken
// before no longer resolves. The starting functions return a handle on the record of the slot they took
// (fn_71000fd43c's draft; UnkTU99_SoundIds_ovb0185.cpp). The name is inferred: no RTTI, reflection
// string or mercury-engine-data-structures entry names it. The sound's own type is still a placeholder.

#include "base/snd/UnkSound.h"
#include "types.h"

namespace base::snd {

struct SoundSlot {
    UnkSound* object;
    s64 serial;
};

}  // namespace base::snd
