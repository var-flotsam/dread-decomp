#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/malloc.h"
#include "types.h"

// A 2D point returned in memory: its copy constructor is user-written.
struct UnkPoint2D_l35f248 : base::math::CVector2D {
    UnkPoint2D_l35f248() {}
    explicit UnkPoint2D_l35f248(const base::math::CVector3D* v) { fn_710007b430(this, v); }
    UnkPoint2D_l35f248(const UnkPoint2D_l35f248& o) {
        x = o.x;
        y = o.y;
    }
    void Set(const base::math::CVector2D& o) {
        x = o.x;
        y = o.y;
    }
};
