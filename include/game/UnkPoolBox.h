#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSphere.h"

// A box with virtual accessors (0x20 bytes): its minimum and maximum corners. The same class as
// src/game/UnkSpherePool.cpp's (its base constructor and vtable are shared).
struct UnkPoolBox {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void SetMin(const base::math::Vector3* v);  // vf_0x28
    virtual void SetMax(const base::math::Vector3* v);  // vf_0x30
    virtual base::math::Vector3 GetMin();               // vf_0x38
    virtual base::math::Vector3 GetMax();               // vf_0x40
    base::math::Vector3 min;
    base::math::Vector3 max;
};
