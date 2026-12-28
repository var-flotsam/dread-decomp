#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/global/CStrId.h"
#include "game/UnkTU936.h"

// A vtable, a counted string id and two words. Slot 1 of the vtable destroys it.
struct UnkEntry_l61d2c8 {
    void (**vtable)(UnkEntry_l61d2c8*);
    base::global::StringPoolEntry* id;
    struct Words {
        u64 field_0x0;
        u64 field_0x8;
    } words;

    UnkEntry_l61d2c8(const UnkEntry_l61d2c8& other) {
        vtable = reinterpret_cast<void (**)(UnkEntry_l61d2c8*)>(g_unk_7101a56178 + 0x10);
        id = other.id;
        if (&g_string_pool->empty != id)
            ++id->ref_count;
        words = other.words;
    }
    ~UnkEntry_l61d2c8() { vtable[1](this); }
};
