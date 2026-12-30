#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCallbackStateFields.h"
#include "types.h"

// base::StateMachine (base/StateMachine.h) as plain members: constructors fill it field by field, each storing its own
// table in `vtable`.
struct UnkStateMachineFields {
    void** vtable;
    void* field_0x8;
    UnkCallbackStateFields* field_0x10;
    UnkCallbackStateFields* field_0x18;
    u32 field_0x20;
    u32 field_0x24[0x20];
    u32 field_0xa4;
    bool field_0xa8;
    bool field_0xa9;
};
static_assert(sizeof(UnkStateMachineFields) == 0xb0, "layout");
