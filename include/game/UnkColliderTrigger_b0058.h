#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkColliderTriggerRef_b0058.h"
#include "types.h"

struct UnkTriggerActor_b0058;
struct UnkTriggerCollider_b0058;

struct UnkColliderTrigger_b0058 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkTriggerActor_b0058* owner;  // 0x30
    u8 pad_0x38[0x58 - 0x38];
    UnkTriggerCollider_b0058* collider;  // 0x58
    u8 pad_0x60[0x428 - 0x60];
    UnkColliderTriggerRef_b0058 shape_ref;  // 0x428
};
static_assert(__builtin_offsetof(UnkColliderTrigger_b0058, shape_ref.handle) == 0x460, "layout");
