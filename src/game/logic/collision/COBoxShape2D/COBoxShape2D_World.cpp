// game::logic::collision::COBoxShape2D: fn_7100d685c0 returns the shape's oriented box (+0xa8) placed by a
// transform: moved by its translation and turned by its z angle (fn_7100076acc) on top of the box's own
// angle (fn_7100110664).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/spatial/COBox2D.h"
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
