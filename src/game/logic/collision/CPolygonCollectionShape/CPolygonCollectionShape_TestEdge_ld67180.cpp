// game::logic::collision::CPolygonCollectionShape: the query box's tree walk leaf visitor. Tests the
// leaf's edge and reports a contact to the query's sink.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkContact2D.h"
#include "game/UnkTU109.h"
#include "game/UnkTU110.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "game/logic/collision/UnkHitQueryOf.h"
#include "game/logic/collision/UnkPolygonLeafHit.h"
#include "game/logic/collision/UnkPolygonTreeNode.h"
#include "types.h"

struct UnkPolygon2D;

struct UnkBoxVisitor;  // src/game/logic/collision/CPolygonCollectionShape.cpp

// The visitor as this walk uses it.
struct UnkEdgeView_ld67180 {
    const UnkSweep2D* box;
    UnkHitQueryOf<UnkPolygonLeafHit>* query;
    UnkColliderResult result;
};

struct UnkTreeNode_d636d8;

static inline u32 LeafHandle(const UnkPolygonTreeNode* node) {
    return node->next < 0 ? (u32)node->next & 0x7ffffff : 0xfffffff;
}

// False when the walk is to stop.
bool fn_7100d67180(UnkBoxVisitor* visitor, const UnkTreeNode_d636d8* leaf) {
    const UnkPolygonTreeNode* node = reinterpret_cast<const UnkPolygonTreeNode*>(leaf);
    auto* self = reinterpret_cast<UnkEdgeView_ld67180*>(visitor);
    UnkContact2D contact = {};
    const UnkSweep2D* box = self->box;
    bool hit;
    {
        const auto* polygons = static_cast<const UnkPolygonCollection2D*>(self->query->field_0x18);
        UnkSegment2D edge = fn_710012436c(polygons, LeafHandle(node));
        hit = fn_710012bcd0(box, &edge, &contact);
    }
    if (!hit)
        return !(self->result.bits & 2);

    UnkHitQueryOf<UnkPolygonLeafHit>* query = self->query;
    u32 answer;
    if (!query->field_0x20) {
        answer = 3;
    } else {
        auto* pool = reinterpret_cast<UnkPool_0x48*>(const_cast<void*>(query->field_0x18));
        const auto* polygon = reinterpret_cast<const UnkPolygon2D*>(ResolveHandleToPoolSlot(pool, LeafHandle(node)));
        answer = query->vf_0x10(UnkPolygonLeafHit(polygon, LeafHandle(node), contact)).bits;
    }
    self->result.bits |= answer;
    return !(self->result.bits & 2);
}
