#pragma once

// base::snd::SoundHandle: a handle on a playing sound: the record of the sound system's pool slot that
// holds it (base::snd::SoundSlot) and the slot's count when the handle was taken. The sound is gone once
// the slot's count differs (the slot was given back to the pool); a count of -1 is no sound. The empty
// handle is g_unk_7108b6c460 (game/UnkTU101.h), set to a null slot and -1 by unit 101's static
// initialiser (0x7100106160). Two words, returned in two registers.
//
// The name is inferred: no RTTI, reflection string, type registration or mercury-engine-data-structures
// entry names it (the strings of main name base::snd's system, group manager and enums only). The
// namespace is the sound system's (base::snd::CSoundSystem): the empty handle is in unit 101's .bss,
// between that system's units 99 and 103. Get() is defined in base/snd/SoundSlot.h,
// where the slot is complete.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/snd/UnkSound.h"

namespace base::snd {

struct SoundSlot;

struct SoundHandle {
    SoundSlot* ref;
    s64 serial;

    UnkSound* Get() const;
};

}  // namespace base::snd
