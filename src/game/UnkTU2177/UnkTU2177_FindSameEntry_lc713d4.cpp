// Unit 2177: finds the list entry that lies on a given entry's position and whose point fifty units
// along its path edge is as far from the owner as the given entry's is.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkPolygonEdges.h"
#include "game/UnkTU2177.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

namespace {

// A segment that starts out empty, with its length not computed yet.
struct UnkEdge : UnkSegment2D {
    UnkEdge() {
        start.x = 0.0f;
        start.y = 0.0f;
        end.x = 0.0f;
        end.y = 0.0f;
        field_0x10 = -1.0f;
    }
    UnkEdge& operator=(const UnkSegment2D& other) {
        fn_7100125b44(this, &other);
        return *this;
    }
};

struct UnkUnitVector {
    f32 x;
    f32 y;
};

// The unit direction of a segment (zero for an empty one).
inline UnkUnitVector Direction(const UnkSegment2D& seg) {
    UnkUnitVector dir = {seg.end.x - seg.start.x, seg.end.y - seg.start.y};
    f32 length = sqrtf(dir.x * dir.x + dir.y * dir.y);
    if (length != 0.0f) {
        f32 inverse = 1.0f / length;
        dir.x *= inverse;
        dir.y *= inverse;
    }
    return dir;
}

inline u32 EdgeCount(const UnkPolygon2D* path) {
    return path->count - (!path->closed && path->count != 0);
}

// The path a node lies on.
inline const UnkPolygon2D* PathOf(const UnkNode_lc75684& node) {
    return static_cast<const UnkPolygon2D*>(node.owner);
}

}  // namespace

// Whether the two points are the same, but for the tolerance.
inline bool IsAt_lc713d4(const CVector2D& a, const CVector2D& b) {
    return a.x - g_unk_7101647774 <= b.x && a.x + g_unk_7101647774 >= b.x && a.y - g_unk_7101647774 <= b.y &&
           a.y + g_unk_7101647774 >= b.y;
}

bool fn_7100c713d4(UnkNodeSearch_lc75684* self, UnkNodeList_lc75684* list, const UnkNode_lc75684* given, s32* out) {
    bool found = false;
    s32 i = 0;
    for (UnkNode_lc75684 entry : *list) {
        if (IsAt_lc713d4(entry.pos, given->pos)) {
            // The edge each entry starts; past the last edge of the path, the last edge.
            UnkEdge given_edge;
            u32 given_edges = EdgeCount(PathOf(*given));
            if (given->field_0x18 == given_edges)
                given_edge = polygon_edges::EdgeAt(PathOf(*given), given->field_0x18 - 1);
            else
                given_edge = polygon_edges::EdgeAt(PathOf(*given), given->field_0x18);
            UnkUnitVector given_dir = Direction(given_edge);
            f32 given_x = given_dir.x * 50.0f + given->pos.x - self->origin.x;
            f32 given_y = given_dir.y * 50.0f + given->pos.y - self->origin.y;
            f32 given_distance = given_x * given_x + given_y * given_y;

            UnkEdge edge;
            u32 edges = EdgeCount(PathOf(entry));
            if (entry.field_0x18 == edges)
                edge = polygon_edges::EdgeAt(PathOf(entry), entry.field_0x18 - 1);
            else
                edge = polygon_edges::EdgeAt(PathOf(entry), entry.field_0x18);
            UnkUnitVector dir = Direction(edge);
            entry.pos.x += dir.x * 50.0f;
            entry.pos.y += dir.y * 50.0f;
            f32 x = entry.pos.x - self->origin.x;
            f32 y = entry.pos.y - self->origin.y;
            f32 distance = x * x + y * y;

            if (given_distance + 1e-7f >= distance && given_distance - 1e-7f <= distance) {
                *out = i;
                found = true;
                break;
            }
        }
        ++i;
    }
    return found;
}
