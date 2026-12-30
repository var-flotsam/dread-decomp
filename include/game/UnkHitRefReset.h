#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkHitRef_l59aec4.h"

// Releases what the reference holds and empties it.
inline void ResetHitRef(UnkHitRef_l59aec4* ref) {
    if (base::RefCounted* p = ref->ptr) {
        if (--p->ref_count == 0)
            p->Delete();
        ref->ptr = nullptr;
    }
}
