#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/logic/collision/UnkShapeQuery_d56604.h"

// What a sweep of unit 2509 reports its hits to.
template <class Hit>
struct UnkSweepSinkOf {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkFlags_d56604 vf_0x10(Hit hit);
};
