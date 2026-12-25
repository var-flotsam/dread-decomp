#pragma once

// The registration of an object that listens to an actor's movement component (the name is inferred: no RTTI,
// reflected type or string names it), 0x20 bytes, the shape of AnimationListener with a virtual table of its own (the
// original's object at 0x7101a2aef8). CAIAttackComponent_RefetchHandleAndRelink takes the owner's enemy
// movement's weak handle (fn_71006f552c) and adds the registration to its list (fn_71010cb2f4); fn_71010cb2fc
// takes it off.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct WeakHandle;

class MovementListener {
public:
    virtual ~MovementListener();
    void* context;                                        // 0x8: the owner, untyped by design
    u32 (*callback)(void* context, const void* message);  // 0x10
    WeakHandle* component;                                // 0x18: the movement component listened to
};
static_assert(sizeof(MovementListener) == 0x20, "MovementListener layout");
