#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDefaultAllocator.h"

// A mutex finalized on destruction (fn_7100066918).
struct UnkMutex_7100066918 {
    nn::os::MutexType mutex;

    ~UnkMutex_7100066918() { fn_7100066918(&mutex); }
};
