#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A callback with its context, cleared once it has run.
struct UnkCallback_7100701560 {
    void* ctx;
    void (*fn)(void* ctx, void* arg);

    bool IsSet() const { return fn != nullptr; }
    void Invoke(void* arg) { fn(ctx, arg); }
    void Clear() {
        ctx = nullptr;
        fn = nullptr;
    }
};
