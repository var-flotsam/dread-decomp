#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/ErasedValueVector.h"
#include "base/CountedRef.h"

// A lazily resolved reference to an actor: the reflected value naming it, the state (1: not yet resolved,
// 2: resolved) and the handle.
struct UnkActorLink_l7a58c0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual bool vf_0x20();
    ErasedValueVector source;     // 0x8
    u32 state;                  // 0x30
    u32 pad_0x34;
    base::CountedRef handle;  // 0x38
};
