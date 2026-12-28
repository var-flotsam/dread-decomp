// Unit 365 ("navmesh::CNavMeshGenerator"; no reliable name): sorts the corners of an outline by height and
// records every pair of them that the pair test accepts.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU365_Corners.h"
#include "game/UnkTU365_EdgePairs.h"
#include "game/UnkTileOutline.h"
#include "types.h"

void fn_71002a3088(void* self, UnkTileOutline* outline, UnkOwner_l2a3088* owner, UnkEdgePairs_l2a3088* out) {
    UnkShape_l2a3088* shape = owner->shape;
    if (!shape || shape->GetKind() != 16)
        return;

    UnkCornerList_l297468 corners(0x10);
    for (u32 i = 0; i < EdgeCount_l297468(outline); ++i) {
        UnkSegment_l297468 edge = Edge_l297468(outline, i);
        UnkCorner_l297468 corner;
        corner.point.x = edge.end.x;
        corner.point.y = edge.end.y;
        corner.outline = outline;
        corner.index = i;
        corner.kind = 4;
        Insert_l297468(&corners, corner);
    }

    for (UnkCornerList_l297468::Node* a = corners.head; a; a = a->next) {
        for (UnkCornerList_l297468::Node* b = a->prev; b; b = b->prev) {
            if (fn_71002a33e4(self, &a->value, &b->value, shape, true, out))
                AddPair_l2a3088(out, {a->value.outline, a->value.index}, {b->value.outline, b->value.index});
        }
    }
}
