// game::logic::collision::CPolygonCollectionShape: the query circle's tree walk leaf visitor. Tests the
// leaf's edge and reports every contact to the query's sink.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkContact2D.h"
#include "game/UnkTU109.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "game/logic/collision/UnkHitQueryOf.h"
#include "game/logic/collision/UnkPolygonLeafHit.h"
#include "game/logic/collision/UnkPolygonTreeNode.h"
#include "game/malloc.h"
#include "types.h"

struct UnkPolygon2D;
struct UnkCircle2D;

// The contacts the edge test finds: the pair tests' UnkContactBuffer<2> (game/malloc.h declares it).
struct UnkContactList_ld66a4c {
    u32 count;
    u8 storage[2 * sizeof(UnkContact2D)];

    const UnkContact2D* begin() const { return reinterpret_cast<const UnkContact2D*>(storage); }
    const UnkContact2D* end() const { return begin() + count; }
};

bool fn_71001271d0(const void* b, const UnkCircle2D* a, UnkContactBuffer<2>* out, bool flag);

struct UnkTreeNode_d636d8;

template <class G, class E>
struct UnkLeafVisitor;  // src/game/logic/collision/CPolygonCollectionShape.cpp

static inline u32 LeafHandle(const UnkPolygonTreeNode* node) {
    return node->next < 0 ? (u32)node->next & 0x7ffffff : 0xfffffff;
}

// The sink's answer to a hit.
static inline u32 Report(UnkHitQueryOf<UnkPolygonLeafHit>* query, const UnkPolygonLeafHit& hit) {
    return query->vf_0x10(hit).bits;
}

// False when the walk is to stop.
bool fn_7100d66a4c(UnkLeafVisitor<UnkCircle2D, bool>* visitor, const UnkTreeNode_d636d8* leaf) {
    const UnkPolygonTreeNode* node = reinterpret_cast<const UnkPolygonTreeNode*>(leaf);
    auto* self = reinterpret_cast<UnkPolygonLeafView<UnkCircle2D, bool>*>(visitor);
    UnkContactList_ld66a4c found;
    found.count = 0;
    bool hit;
    {
        const auto* polygons = static_cast<const UnkPolygonCollection2D*>(self->query->field_0x18);
        UnkSegment2D edge = fn_710012436c(polygons, LeafHandle(node));
        hit = fn_71001271d0(&edge, self->shape, reinterpret_cast<UnkContactBuffer<2>*>(&found), self->extra);
    }
    if (hit) {
        for (const UnkContact2D* contact = found.begin();
             !(self->result.bits & 2) && contact != found.end(); ++contact) {
            UnkHitQueryOf<UnkPolygonLeafHit>* query = self->query;
            u32 answer;
            if (!query->field_0x20) {
                answer = 3;
            } else {
                auto* pool = reinterpret_cast<UnkPool_0x48*>(const_cast<void*>(query->field_0x18));
                const auto* polygon =
                    reinterpret_cast<const UnkPolygon2D*>(ResolveHandleToPoolSlot(pool, LeafHandle(node)));
                answer = Report(query, UnkPolygonLeafHit(polygon, LeafHandle(node), *contact));
            }
            self->result.bits |= answer;
        }
    }
    return !(self->result.bits & 2);
}
