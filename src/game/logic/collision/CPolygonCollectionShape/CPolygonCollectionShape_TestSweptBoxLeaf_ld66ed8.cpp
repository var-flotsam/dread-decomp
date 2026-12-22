// game::logic::collision::CPolygonCollectionShape: the moving box's tree walk leaf visitor. Tests
// the leaf's edge and reports a real contact to the query's sink. Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "game/UnkContact2D.h"
#include "game/UnkTU109.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

struct UnkPolygon2D;
struct UnkPolygonProbe;

struct UnkPolygonHit {
    const UnkPolygon2D* polygon;
    u32 handle;
    UnkContact2D point;

    // The contact is taken by value and stored word by word.
    UnkPolygonHit(const UnkPolygon2D* p, u32 h, UnkContact2D c)
        : polygon(p), handle(h), point{{c.point.x, c.point.y, c.point.z},
                                       {c.normal_a.x, c.normal_a.y, c.normal_a.z},
                                       {c.normal_b.x, c.normal_b.y, c.normal_b.z},
                                       c.param,
                                       c.flags} {}
};
static_assert(sizeof(UnkPolygonHit) == 0x38, "UnkPolygonHit layout");

// The query as the walk sees it: the sink's third virtual takes the hit by reference.
struct UnkHitQuery {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkColliderResult vf_0x10(const UnkPolygonHit& hit);
    u8 pad_0x8[0x10];
    const void* field_0x18;
    void* field_0x20;
};

struct UnkTreeNode_d636d8 {
    f32 min_x, min_y;
    f32 max_x, max_y;
    s32 next;
};

struct UnkBox2D {
    f32 min_x, min_y;
    f32 max_x, max_y;
};

template <class G, class E>
struct UnkLeafVisitor {
    const G* shape;
    E extra;
    UnkHitQuery* query;
    UnkColliderResult result;
};

// Whether the contact at the edge `handle` is a real one (at a corner, whether it points into it).
bool fn_71001244ac(UnkPolygonCollection2D* self, u32 handle, const UnkPolygonProbe* probe);

static inline u32 LeafHandle(const UnkTreeNode_d636d8* node) {
    return node->next < 0 ? (u32)node->next & 0x7ffffff : 0xfffffff;
}

// The sink's answer to a hit.
inline u32 Report(UnkHitQuery* query, const UnkPolygonHit& hit) {
    return query->vf_0x10(hit).bits;
}

// False when the walk is to stop.
bool fn_7100d66ed8(UnkLeafVisitor<UnkBox2D, CVector2D>* self, const UnkTreeNode_d636d8* node) {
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
            UnkHitQuery* query = self->query;
            u32 answer;
            if (!query->field_0x20) {
                answer = 3;
            } else {
                auto* pool = reinterpret_cast<UnkPool_0x48*>(const_cast<void*>(query->field_0x18));
                const auto* polygon =
                    reinterpret_cast<const UnkPolygon2D*>(ResolveHandleToPoolSlot(pool, LeafHandle(node)));
                answer = Report(query, UnkPolygonHit{polygon, LeafHandle(node), contact});
            }
            self->result.bits |= answer;
        }
    }
    return !(self->result.bits & 2);
}
