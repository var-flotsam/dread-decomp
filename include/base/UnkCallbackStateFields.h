#pragma once

// base::CallbackState (base/StateMachine.h) as plain members: component constructors fill arrays of them field by
// field, each storing its own table in `vtable`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/StateMachine.h"
#include "types.h"

struct UnkCallbackStateFields {
    void** vtable;
    void* owner;
    u32 id;
    u64 field_0x18;
    u64 field_0x20;
    u32 field_0x28;
    u32 field_0x2c;
    base::StateCallback field_0x30;
    base::StateCallback field_0x40;
    base::StateCallback field_0x50;
    u64 field_0x60;
    u64 field_0x68;
};
static_assert(sizeof(UnkCallbackStateFields) == 0x70, "UnkCallbackStateFields layout");
