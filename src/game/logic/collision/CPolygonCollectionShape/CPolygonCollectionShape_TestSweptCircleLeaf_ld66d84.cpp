// game::logic::collision::CPolygonCollectionShape: the moving circle's tree walk leaf visitor. Tests
// the leaf's edge and reports a real contact to the query's sink. Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "game/UnkTU109.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkPolygon2D;
struct UnkPolygonProbe;

struct UnkContactPoint {
    CVector3D point;
    CVector3D normal_a;
    CVector3D normal_b;
    u32 field_0x24;
    u32 flags;
};
static_assert(sizeof(UnkContactPoint) == 0x2c, "UnkContactPoint layout");

struct UnkLeafHit_ld66d84 {
    const UnkPolygon2D* polygon;
    u32 handle;
    UnkContactPoint point;

    // The contact is taken by value and stored word by word.
    UnkLeafHit_ld66d84(const UnkPolygon2D* p, u32 h, UnkContactPoint c)
        : polygon(p), handle(h), point{{c.point.x, c.point.y, c.point.z},
                                       {c.normal_a.x, c.normal_a.y, c.normal_a.z},
                                       {c.normal_b.x, c.normal_b.y, c.normal_b.z},
                                       c.field_0x24,
                                       c.flags} {}
};
static_assert(sizeof(UnkLeafHit_ld66d84) == 0x38, "UnkLeafHit_ld66d84 layout");

// The query as the walk sees it: the sink's third virtual takes the hit by reference.
struct UnkHitQuery_ld66d84 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkColliderResult vf_0x10(const UnkLeafHit_ld66d84& hit);
    u8 pad_0x8[0x10];
    const void* field_0x18;
    void* field_0x20;
};

struct UnkTreeNode_d636d8 {
    f32 min_x, min_y;
    f32 max_x, max_y;
    s32 next;
};

struct UnkCircle2D {
    f32 x, y;
    f32 radius;
};

template <class G, class E>
struct UnkLeafVisitor;  // src/game/logic/collision/CPolygonCollectionShape.cpp

// The visitor as this walk uses it.
template <class G, class E>
struct UnkLeafView_ld66d84 {
    const G* shape;
    E extra;
    UnkHitQuery_ld66d84* query;
    UnkColliderResult result;
};

// Whether the contact at the edge `handle` is a real one (at a corner, whether it points into it).
bool fn_71001244ac(UnkPolygonCollection2D* self, u32 handle, const UnkPolygonProbe* probe);

static inline u32 LeafHandle(const UnkTreeNode_d636d8* node) {
    return node->next < 0 ? (u32)node->next & 0x7ffffff : 0xfffffff;
}

// The sink's answer to a hit.
inline u32 Report(UnkHitQuery_ld66d84* query, const UnkLeafHit_ld66d84& hit) {
    return query->vf_0x10(hit).bits;
}

// False when the walk is to stop.
bool fn_7100d66d84(UnkLeafVisitor<UnkCircle2D, CVector2D>* visitor, const UnkTreeNode_d636d8* node) {
    auto* self = reinterpret_cast<UnkLeafView_ld66d84<UnkCircle2D, CVector2D>*>(visitor);
    UnkContactPoint contact = {};
    bool hit;
    {
        const UnkCircle2D* circle = self->shape;
        CVector2D& step = self->extra;
        const auto* polygons = static_cast<const UnkPolygonCollection2D*>(self->query->field_0x18);
        UnkSegment2D edge = fn_710012436c(polygons, LeafHandle(node));
        hit = fn_710012f260(circle, &step, &edge, &contact);
    }
    if (hit) {
        auto* collection = static_cast<UnkPolygonCollection2D*>(const_cast<void*>(self->query->field_0x18));
        if (fn_71001244ac(collection, LeafHandle(node), reinterpret_cast<const UnkPolygonProbe*>(&contact))) {
            UnkHitQuery_ld66d84* query = self->query;
            u32 answer;
            if (!query->field_0x20) {
                answer = 3;
            } else {
                auto* pool = reinterpret_cast<UnkPool_0x48*>(const_cast<void*>(query->field_0x18));
                const auto* polygon =
                    reinterpret_cast<const UnkPolygon2D*>(ResolveHandleToPoolSlot(pool, LeafHandle(node)));
                answer = Report(query, UnkLeafHit_ld66d84(polygon, LeafHandle(node), contact));
            }
            self->result.bits |= answer;
        }
    }
    return !(self->result.bits & 2);
}
