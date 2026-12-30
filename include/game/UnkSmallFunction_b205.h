#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBoundFunction.h"
#include "types.h"

// The std::function-like holder fn_7100dec38c takes: a virtual member function pointer, kept in its small buffer.
struct UnkSmallFunction_b205 {
    struct Callable {
        char* vtable;
        u64 field_0x8;
        u64 field_0x10;
    };
    union {
        Callable buf;
        u8 raw[0x20];
    };
    UnkBoundCallableBase* callable;
    u64 field_0x28;
    ~UnkSmallFunction_b205() {
        if (reinterpret_cast<void*>(this) == reinterpret_cast<void*>(callable))
            callable->Destroy();
        else if (callable)
            callable->DestroyDeallocate();
    }
};
