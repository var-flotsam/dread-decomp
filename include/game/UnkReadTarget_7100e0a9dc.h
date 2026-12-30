#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflObjectRead.h"
#include "types.h"

// A UnkReadTarget whose entries are destroyed when it goes out of scope.
struct UnkReadTarget_7100e0a9dc : UnkReadTarget {
    ~UnkReadTarget_7100e0a9dc() {
        for (u64 i = 0; i < count; ++i) {
            UnkReadEntry& e = entries[i];
            if (e.ops) {
                e.ops->destroy(e.storage);
                e.ops = nullptr;
            }
        }
    }
};
