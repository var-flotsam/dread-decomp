// game::logic::collision::CPolygonCollectionShape: the moving box's tree walk leaf visitor. Tests
// the leaf's edge and reports a real contact to the query's sink.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/spatial/CPolygonCollection2D.h"
#include "game/UnkBox2D.h"
#include "game/UnkContact2D.h"
#include "game/UnkTU109.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "game/logic/collision/UnkHitQueryOf.h"
#include "game/logic/collision/UnkPolygonLeafHit.h"
#include "game/logic/collision/UnkPolygonTreeNode.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

struct UnkPolygon2D;
struct UnkPolygonProbe;

struct UnkTreeNode_d636d8;

template <class G, class E>
struct UnkLeafVisitor;  // src/game/logic/collision/CPolygonCollectionShape.cpp

// Whether the contact at the edge `handle` is a real one (at a corner, whether it points into it).

static inline u32 LeafHandle(const UnkPolygonTreeNode* node) {
    return node->next < 0 ? (u32)node->next & 0x7ffffff : 0xfffffff;
}

// The sink's answer to a hit.
static inline u32 Report(UnkHitQueryOf<UnkPolygonLeafHit>* query, const UnkPolygonLeafHit& hit) {
    return query->vf_0x10(hit).bits;
}

// False when the walk is to stop.
bool fn_7100d66ed8(UnkLeafVisitor<UnkBox2D, CVector2D>* visitor, const UnkTreeNode_d636d8* leaf) {
    const UnkPolygonTreeNode* node = reinterpret_cast<const UnkPolygonTreeNode*>(leaf);
    auto* self = reinterpret_cast<UnkPolygonLeafView<UnkBox2D, CVector2D>*>(visitor);
    UnkContact2D contact = {};
    bool hit;
    {
        const UnkBox2D* box = self->shape;
        const CVector2D& step = self->extra;
        const auto* polygons = static_cast<const UnkPolygonCollection2D*>(self->query->field_0x18);
        UnkSegment2D edge = fn_710012436c(polygons, LeafHandle(node));
        hit = fn_710012ce70(box, reinterpret_cast<const UnkVec2Result&>(step), &edge, &contact);
    }
    if (hit) {
        auto* collection = static_cast<UnkPolygonCollection2D*>(const_cast<void*>(self->query->field_0x18));
        if (fn_71001244ac(collection, LeafHandle(node), reinterpret_cast<const UnkPolygonProbe*>(&contact))) {
            UnkHitQueryOf<UnkPolygonLeafHit>* query = self->query;
            u32 answer;
            if (!query->field_0x20) {
                answer = 3;
            } else {
                auto* pool = reinterpret_cast<UnkPool_0x48*>(const_cast<void*>(query->field_0x18));
                const auto* polygon =
                    reinterpret_cast<const UnkPolygon2D*>(ResolveHandleToPoolSlot(pool, LeafHandle(node)));
                answer = Report(query, UnkPolygonLeafHit{polygon, LeafHandle(node), contact});
            }
            self->result.bits |= answer;
        }
    }
    return !(self->result.bits & 2);
}
