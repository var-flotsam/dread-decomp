// game::logic::collision::COBoxShape2D: fn_7100d685c0 returns the shape's oriented box (+0xa8) placed by a
// transform: moved by its translation and turned by its z angle (fn_7100076acc) on top of the box's own
// angle (fn_7100110664). fn_7100d68654 returns the 2D bounds of that box (fn_7100110550) at the transform's
// depth for both corners.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/spatial/COBox2D.h"
#include "game/UnkBox3.h"
#include "game/UnkOBoxPlacement.h"
#include "game/UnkOBoxShape2D.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

UnkOBoxPlacement fn_7100d685c0(const UnkOBoxShape2D* self, const Transform* xf) {
    UnkOBoxPlacement box = self->placement;
    base::math::CVector2D t = {xf->m[0][3], xf->m[1][3]};
    base::math::CVector2D center = {t.x + box.center.x, t.y + box.center.y};
    box.center = center;
    SetOBox2DAngleAndRebuildAxes(&box, fn_7100076acc(xf).z + box.angle);
    return box;
}

// An axis-aligned 2D box, returned in memory.
struct UnkAABox2D_ld68654 {
    base::math::CVector2D min;
    base::math::CVector2D max;
    UnkAABox2D_ld68654(const UnkAABox2D_ld68654& o) : min{o.min.x, o.min.y}, max{o.max.x, o.max.y} {}
};

// The axis-aligned bounds of an oriented box.
UnkAABox2D_ld68654 fn_7100110550(const base::spatial::COBox2D* self);

UnkBox3 fn_7100d68654(const UnkOBoxShape2D* self, const Transform* xf) {
    UnkOBoxPlacement box = fn_7100d685c0(self, xf);
    UnkAABox2D_ld68654 bounds = fn_7100110550(&box);
    f32 z = xf->m[2][3];
    UnkBox3 result;
    result.min = {bounds.min.x, bounds.min.y, z};
    result.max = {bounds.max.x, bounds.max.y, z};
    return result;
}
