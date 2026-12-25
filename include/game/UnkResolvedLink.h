#pragma once

// A link to a game object that is resolved from its source on first use: state 1 becomes 2 when the counted
// reference is taken. Every read of the target resolves it first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/UnkDestructors.h"
#include "game/UnkTU437.h"
#include "types.h"

template <typename T>
struct UnkResolvedLink {
    struct Counted : base::RefCounted {
        T* target;  // 0x10
    };

    void* vtable;
    u8 source[0x28];  // 0x8
    u32 state;        // 0x30
    u32 pad_0x34;
    base::CountedRef handle;  // 0x38

    Counted* Resolve() {
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(source);
                fn_710031d208(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        return static_cast<Counted*>(handle.ptr);
    }

    T* Target() {
        Counted* counted = Resolve();
        return counted ? counted->target : nullptr;
    }
};
