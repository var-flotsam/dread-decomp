#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/StateMachine.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

struct UnkAnimationComponent;

// Given to fn_71003529d4.
struct UnkObject_71003529d4 {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* field_0x10;
};

// Another view of UnkActor (game/UnkActor.h).
struct UnkActor_710099e714 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2b0 - 0x228];
    UnkObject_71003529d4* field_0x2b0;
};

// Another view of UnkSamusGroundState (game/UnkSamusGroundState.h).
struct UnkSamusGroundState_710099e714 {
    void* vtable;
    base::StateMachine* machine;  // 0x8
    u8 pad_0x10[0x20];
    UnkActor_710099e714* owner;  // 0x30
};
