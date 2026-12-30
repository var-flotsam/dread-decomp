#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkBox3.h"

// A box projected onto the plane, each corner by fn_710007b430. UnkMinMaxBox2D (game/UnkMinMaxBox2D.h),
// UnkCapsuleBox (game/UnkCapsuleContact.h) and UnkNavMeshBox (game/navmesh/UnkNavMeshIdList.h) have the same layout
// without the constructor, and UnkBox2D (game/UnkBox2D.h) has it as four floats.
struct UnkProjectedBox2D_710007b430 {
    base::math::CVector2D min;
    base::math::CVector2D max;

    explicit UnkProjectedBox2D_710007b430(const UnkBox3& box) {
        fn_710007b430(&min, &box.min);
        fn_710007b430(&max, &box.max);
    }
};
