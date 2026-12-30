#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkPolyPoint.h"
#include "types.h"

struct UnkPolygon2D_7100119800 {
    UnkPolyPoint* vertices;
    u32 count;

    UnkSegment2D Edge(u32 i) const {
        UnkPolyPoint* v = vertices;
        const UnkPolyPoint* cur = &v[i];
        const UnkPolyPoint* next = count - 1 == i ? v : &v[i + 1];
        return UnkSegment2D(*reinterpret_cast<const base::math::CVector2D*>(cur),
                            *reinterpret_cast<const base::math::CVector2D*>(next));
    }
};
