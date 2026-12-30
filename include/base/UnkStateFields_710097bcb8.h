#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/StateMachine.h"
#include "base/reflection/CTypedValue.h"
#include "types.h"

// base::State (base/StateMachine.h) and the typed value behind it, as plain members. The constructors fn_710097bcb8 and
// fn_710098008c fill them; InitBase leaves `vtable` to the types built on this one.
struct UnkStateFields_710097bcb8 {
    void** vtable;
    void* machine;
    u32 id;
    base::reflection::CTypedValue value;

    void InitBase(u32 base_id) {
        machine = nullptr;
        id = base_id;
        value.data = nullptr;
        value.type = nullptr;
        value.alloc_flags = 2;
        value.by_reference = 1;
    }
};
static_assert(sizeof(UnkStateFields_710097bcb8) == 0x30, "UnkStateFields_710097bcb8 layout");

static inline void SetStateCallback(base::StateCallback* callback, void* context, void (*function)()) {
    callback->context = context;
    callback->function = function;
}
