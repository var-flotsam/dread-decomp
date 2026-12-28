#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2739.h"
#include "game/UnkXformNode.h"

struct UnkFxObjectVtable_ovb0041 {
    void* unk_0x0[2];
    void (*set_position)(UnkFxObject_ovb0041* self, const base::math::Vector3* v);  // 0x10
    void (*set_rotation)(UnkFxObject_ovb0041* self, const base::math::Vector3* v);  // 0x18
    void (*set_scale)(UnkFxObject_ovb0041* self, const base::math::Vector3* v);     // 0x20
    void* unk_0x28[13];
    void (*set_loop)(UnkFxObject_ovb0041* self, bool loop);               // 0x90
    void (*set_speed)(UnkFxObject_ovb0041* self, f32 speed);              // 0x98
};
