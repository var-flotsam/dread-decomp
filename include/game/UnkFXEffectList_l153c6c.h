#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkFXEffectEntry_l153c6c.h"
#include "types.h"

struct UnkFXEffect_l153c6c;

struct UnkFXEffectList_l153c6c {
    UnkFXEffectEntry_l153c6c* values;
    void** keys;
    u32 count;

    UnkFXEffectEntry_l153c6c* begin() { return values; }
    UnkFXEffectEntry_l153c6c* end() { return &values[count]; }
    // The entry holding `effect`, null when there is none.
    UnkFXEffectEntry_l153c6c* Find(UnkFXEffect_l153c6c* effect) {
        UnkFXEffectEntry_l153c6c* it = begin();
        if (it != end()) {
            if (it->effect == effect)
                return it;
            for (++it; it != end(); ++it)
                if (it->effect == effect)
                    return it;
        }
        return nullptr;
    }
    // The index of `key` in keys, count when it is not there.
    u64 IndexOf(void* key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return static_cast<u32>(i);
        return count;
    }
};
