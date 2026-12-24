// Unit 365 ("navmesh::CNavMeshGenerator"; no reliable name): pairs every splitting corner of a sorted corner list
// (kind 1 looks back, kind 2 ahead) with the nearest corner it sees past a polygon collection shape, unless the
// pair is already there. Inferred names, layouts and comments are unchecked unless marked.
#include "base/math/CVector.h"
#include "game/UnkTU108.h"
#include "game/UnkTU365_Corners.h"
#include "game/UnkTU365_EdgePairs.h"
#include "game/UnkTileOutline.h"
#include "types.h"

struct UnkNavGenerator_ovb0229;

struct UnkPolygon2D;

struct UnkNavPortal_l2a554c;
bool fn_71002a554c(const UnkNavPortal_l2a554c* a, const UnkNavPortal_l2a554c* b);

// What a pair is looked up by: its edges, with no points.
struct UnkPairKey_l2978c8 {
    UnkTileOutline* outline_a;  // 0x0
    u32 index_a;                // 0x8
    UnkTileOutline* outline_b;  // 0x10
    u32 index_b;                // 0x18
    base::math::CVector2D point_a;
    base::math::CVector2D point_b;

    UnkPairKey_l2978c8(UnkTileOutline* outline_a, u32 index_a, UnkTileOutline* outline_b, u32 index_b)
        : outline_a(outline_a), index_a(index_a), outline_b(outline_b), index_b(index_b), point_a{0.0f, 0.0f},
          point_b{0.0f, 0.0f} {}
};
static_assert(sizeof(UnkPairKey_l2978c8) == 0x30, "UnkPairKey_l2978c8 layout");

static inline UnkCorner_l297468 MakeCorner_l2978c8(const base::math::CVector2D& point, UnkTileOutline* outline,
                                                   u32 index) {
    UnkCorner_l297468 corner;
    corner.point.x = point.x;
    corner.point.y = point.y;
    corner.outline = outline;
    corner.index = index;
    corner.kind = 4;
    return corner;
}

// A corner as the list's own corner stands now, of no kind.
static inline UnkCorner_l297468 CornerAt_l2978c8(const UnkCorner_l297468& at) {
    return MakeCorner_l2978c8(Edge_l297468(at.outline, at.index).end, at.outline, at.index);
}

// The index of the pair that joins the same edges as `key`, or -1.
static inline s32 IndexOf_l2978c8(const UnkEdgePairs_l2a3088* pairs, const UnkPairKey_l2978c8& key) {
    u32 i = 0;
    for (UnkEdgePair_l2a3088* pair = pairs->head; pair; pair = pair->next, ++i)
        if (fn_71002a554c(reinterpret_cast<const UnkNavPortal_l2a554c*>(pair),
                          reinterpret_cast<const UnkNavPortal_l2a554c*>(&key)))
            return i;
    return -1;
}

void fn_71002978c8(UnkNavGenerator_ovb0229* self, u8* region, u8* part_a, u8* part_b) {
    UnkShape_l2a3088* shape = reinterpret_cast<UnkOwner_l2a3088*>(region)->shape;
    const UnkCornerList_l297468* corners = reinterpret_cast<const UnkCornerList_l297468*>(part_a);
    UnkEdgePairs_l2a3088* pairs = reinterpret_cast<UnkEdgePairs_l2a3088*>(part_b);
    if (!shape || shape->GetKind() != 16)
        return;
    if (shape->outline_count == 1 && fn_7100118d4c(reinterpret_cast<const UnkPolygon2D*>(&shape->outlines[0])))
        return;

    for (UnkCornerList_l297468::Node* node = corners->head; node; node = node->next) {
        if (node->value.kind == 1) {
            for (UnkCornerList_l297468::Node* other = node->prev; other; other = other->prev) {
                UnkCorner_l297468 a = CornerAt_l2978c8(node->value);
                UnkCorner_l297468 b = CornerAt_l2978c8(other->value);
                UnkPairKey_l2978c8 key(a.outline, a.index, b.outline, b.index);
                if (IndexOf_l2978c8(pairs, key) >= 0)
                    break;
                if (fn_71002a33e4(self, &a, &b, shape, false, pairs)) {
                    AddPair_l2a3088(pairs, {a.outline, a.index}, {b.outline, b.index});
                    break;
                }
            }
        } else if (node->value.kind == 2) {
            for (UnkCornerList_l297468::Node* other = node->next; other; other = other->next) {
                UnkCorner_l297468 a = CornerAt_l2978c8(node->value);
                UnkCorner_l297468 b = CornerAt_l2978c8(other->value);
                UnkPairKey_l2978c8 key(a.outline, a.index, b.outline, b.index);
                if (IndexOf_l2978c8(pairs, key) >= 0)
                    break;
                if (fn_71002a33e4(self, &a, &b, shape, false, pairs)) {
                    AddPair_l2a3088(pairs, {a.outline, a.index}, {b.outline, b.index});
                    break;
                }
            }
        }
    }
}
