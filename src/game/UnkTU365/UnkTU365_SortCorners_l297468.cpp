// Unit 365 ("navmesh::CNavMeshGenerator"; no reliable name): classifies every corner of a region's closed
// outlines by its neighbours (both before it, both after it, or one of each, with the turn given by the summed
// edge normals) and adds it to a list sorted by height.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/UnkNoArg.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU365_Corners.h"
#include "game/UnkTileOutline.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::operator+;

struct UnkOutlines_l297468 {
    UnkTileOutline* data;  // 0x0
    u32 count;             // 0x8
};

// The edge's unit normal, in the plane.
static inline CVector3D Normal_l297468(const UnkSegment_l297468& edge) {
    UnkVec2Result normal = fn_7100125e78(reinterpret_cast<const UnkSegment2D*>(&edge));
    return CVector3D{normal.x, normal.y, 0.0f};
}

static inline CVector3D To3D_l297468(f32 x, f32 y, f32 z) {
    return CVector3D{x, y, z};
}

void fn_7100297468(u8* region, UnkNoArg, u8* part_a, u8* part_b) {
    UnkOutlines_l297468* outlines = reinterpret_cast<UnkOutlines_l297468*>(part_a);
    UnkCornerList_l297468* list = reinterpret_cast<UnkCornerList_l297468*>(part_b);
    UnkTileOutline* end = outlines->data + outlines->count;
    for (UnkTileOutline* outline = outlines->data; outline != end; ++outline) {
        if (!outline->field_0x2c) {
            // An open outline's first and last edges are built and not used, as in the original.
            Edge_l297468(outline, 0);
            Edge_l297468(outline, EdgeCount_l297468(outline) - 1);
            continue;
        }
        for (u32 i = 0; i < EdgeCount_l297468(outline); ++i) {
            u32 next = i + 1 < EdgeCount_l297468(outline) ? i + 1 : 0;
            UnkSegment_l297468 edge = Edge_l297468(outline, i);
            UnkSegment_l297468 next_edge = Edge_l297468(outline, next);
            UnkCorner_l297468 corner;
            {
                CVector3D position = To3D_l297468(edge.end.x, edge.end.y, outline->field_0x28);
                fn_710007b430(reinterpret_cast<CVector2D*>(&corner.point), &position);
            }
            corner.outline = outline;
            corner.index = i;
            corner.kind = 4;
            CVector2D prev_point = edge.start;
            CVector2D next_point = next_edge.end;
            bool after_start = Before_l297468(XY_l297468(corner.point), prev_point);
            bool after_end = Before_l297468(XY_l297468(corner.point), next_point);
            CVector3D sum = Normal_l297468(edge) + Normal_l297468(next_edge);
            f32 turn = base::math::Dot(base::math::Normalized(sum), CVector3D{0.0f, -1.0f, 0.0f});
            if (after_start && after_end)
                corner.kind = turn > 0.0f ? 2 : 3;
            else if (!after_start && !after_end)
                corner.kind = turn > 0.0f ? 0 : 1;
            Insert_l297468(list, corner);
        }
    }
}
