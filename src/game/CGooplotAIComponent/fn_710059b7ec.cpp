// CGooplotAIComponent (tools/tu_map.py unit 851): takes the last point off the AI's point list and
// returns it; with no points left, the up axis of the owner's transform. Names and layouts are
// placeholders.
#include "game/CGooplotAIComponent.h"
#include "game/CGooplotAIComponentLayout.h"
#include "game/UnkXformNode.h"
#include "types.h"

UnkVec3f fn_710059b7ec(UnkGooplotAI* self) {
    UnkGooplotPointList& points = self->points;
    if (points.count == 0) {
        const base::math::Matrix44& m = self->owner->xform.GetMatrix();
        return UnkVec3f(m.m[1], m.m[5], m.m[9]);
    }
    UnkVec3f point = points.tail->value;
    points.RemoveAt(points.count - 1);
    return point;
}
