#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

// A blackboard (game/CBlackboard.h) seen through its vtable: called through a pointer to this, the call stays
// virtual.
struct UnkBlackboardCall {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
};
