#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActorDefKey_b43a3.h"
#include "game/UnkActorEntry_b43a3.h"
#include "types.h"

struct UnkActorNode_b43a3 {
    UnkActorDefKey_b43a3* key;
    u8 pad_0x8[0x8];
    UnkActorEntry_b43a3* entries;  // 0x10
    u32 entry_count;  // 0x18
    u8 pad_0x1c[0x1c];
    u32 active_count;  // 0x38
    u8 pad_0x3c[0x14];
    UnkActorNode_b43a3* next;  // 0x50

    UnkActorEntry_b43a3* Find(const void* actor) {
        for (UnkActorEntry_b43a3 *it = entries, *end = entries + entry_count; it != end; ++it) {
            if (it->actor == actor)
                return it;
        }
        return nullptr;
    }
};

// A table of actors keyed by their definition's key object.
struct UnkActorTable_b43a3 {
    u8 pad_0x0[0x10];
    UnkActorNode_b43a3** buckets;  // 0x10
    u32 count;  // 0x18
    u32 bucket_count;  // 0x1c
};
