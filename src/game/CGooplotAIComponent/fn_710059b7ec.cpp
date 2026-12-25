// CGooplotAIComponent (tools/tu_map.py unit 851): takes the last point off the AI's point list and
// returns it; with no points left, the up axis of the owner's transform.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CGooplotAIComponent.h"
#include "game/CGooplotAIComponentLayout.h"
#include "game/UnkXformNode.h"
#include "types.h"

base::math::Vector3 fn_710059b7ec(UnkGooplotAI* self) {
    UnkGooplotPointList& points = self->points;
    if (points.count == 0) {
        const base::math::Matrix44& m = self->owner->xform.GetMatrix();
        return base::math::Vector3(m.m[1], m.m[5], m.m[9]);
    }
    base::math::Vector3 point = points.tail->value;
    points.RemoveAt(points.count - 1);
    return point;
}
