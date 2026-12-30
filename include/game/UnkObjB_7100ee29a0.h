#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkObjB_b189.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "game/logic/collision/UnkPolygonShape_ee29a0.h"
#include "types.h"

struct UnkObjB_7100ee29a0 : UnkObjB_b189 {
    // Whether the shape's polygons contain the point.
    bool Contains(const base::math::CVector2D* point) const {
        UnkShape_ee29a0* own = field_0x158;
        auto* polygons = own->Kind() == 0x10 ? static_cast<UnkPolygonShape_ee29a0*>(own) : nullptr;
        return fn_7100d65fb0(&polygons->field_0xa8, point);
    }
};
