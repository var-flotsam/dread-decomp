#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2564.h"

// The id the lookup returns: starts as the pool's empty entry (making the pool if there is none yet)
// and is released like a CStrId.
struct UnkMapNameId {
    base::global::StringPoolEntry* data;

    UnkMapNameId() {
        data = nullptr;
        if (!g_string_pool)
            base::global::EnsureStringPool();
        data = &g_string_pool->empty;
    }
    ~UnkMapNameId() { reinterpret_cast<base::global::CStrId*>(this)->Reset(); }
    // Releases the string held and takes the one `id` holds, leaving `id` empty.
    UnkMapNameId& operator=(base::global::CStrId&& id) {
        reinterpret_cast<base::global::CStrId*>(this)->ReleaseAndTake(id);
        return *this;
    }
};
