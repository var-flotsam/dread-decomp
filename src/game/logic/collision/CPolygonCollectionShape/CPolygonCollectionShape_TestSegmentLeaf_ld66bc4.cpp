// game::logic::collision::CPolygonCollectionShape: the query segment's tree walk leaf visitor.
// Intersects the segment with the leaf's edge and reports the contact to the query's sink. Names and
// layouts are placeholders.
#include "base/math/CVector.h"
#include "game/UnkTU109.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector3D;

struct UnkPolygon2D;

struct UnkContact_710012be70 {
    CVector3D point;
    CVector3D normal_a;
    CVector3D normal_b;
    u32 field_0x24;
    u32 flags;
};
static_assert(sizeof(UnkContact_710012be70) == 0x2c, "UnkContact_710012be70 layout");

struct UnkLeafHit_ld66bc4 {
    const UnkPolygon2D* polygon;
    u32 handle;
    UnkContact_710012be70 point;

    // The contact is taken by value and stored word by word.
    UnkLeafHit_ld66bc4(const UnkPolygon2D* p, u32 h, UnkContact_710012be70 c)
        : polygon(p), handle(h), point{{c.point.x, c.point.y, c.point.z},
                                       {c.normal_a.x, c.normal_a.y, c.normal_a.z},
                                       {c.normal_b.x, c.normal_b.y, c.normal_b.z},
                                       c.field_0x24,
                                       c.flags} {}
};
static_assert(sizeof(UnkLeafHit_ld66bc4) == 0x38, "UnkLeafHit_ld66bc4 layout");

// The contact the segment test finds, as a list of at most one.
struct UnkContactList_ld66bc4 {
    // What is kept of a contact: the two points, then the rest as one block.
    struct Rest {
        CVector3D normal_b;
        u32 field_0x24;
        u32 flags;
    };
    struct Parts {
        CVector3D point;
        CVector3D normal_a;
        Rest rest;
    };

    u32 count;
    u8 storage[sizeof(UnkContact_710012be70)];

    const UnkContact_710012be70* begin() const { return reinterpret_cast<const UnkContact_710012be70*>(storage); }
    const UnkContact_710012be70* end() const { return begin() + count; }

    void Set(const UnkContact_710012be70& contact) {
        Parts* to = reinterpret_cast<Parts*>(storage);
        const Parts& from = reinterpret_cast<const Parts&>(contact);
        to->point = from.point;
        to->normal_a = from.normal_a;
        to->rest = from.rest;
        count = 1;
    }
};

bool fn_710012be70(const UnkSegment2D* a, const UnkSegment2D* b, UnkContact_710012be70* out, bool collinear,
                   f32 tolerance);

// The query as the walk sees it: the sink's third virtual takes the hit by reference.
struct UnkHitQuery_ld66bc4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkColliderResult vf_0x10(const UnkLeafHit_ld66bc4& hit);
    u8 pad_0x8[0x10];
    const void* field_0x18;
    void* field_0x20;
};

struct UnkTreeNode_d636d8 {
    f32 min_x, min_y;
    f32 max_x, max_y;
    s32 next;
};

template <class G, class E>
struct UnkLeafVisitor;  // src/game/logic/collision/CPolygonCollectionShape.cpp

// The visitor as this walk uses it.
template <class G, class E>
struct UnkLeafView_ld66bc4 {
    const G* shape;
    E extra;
    UnkHitQuery_ld66bc4* query;
    UnkColliderResult result;
};

static inline u32 LeafHandle(const UnkTreeNode_d636d8* node) {
    return node->next < 0 ? (u32)node->next & 0x7ffffff : 0xfffffff;
}

// The sink's answer to a hit.
inline u32 Report(UnkHitQuery_ld66bc4* query, const UnkLeafHit_ld66bc4& hit) {
    return query->vf_0x10(hit).bits;
}

// Intersects two segments, adding the contact to the list.
inline bool TestSegments(const UnkSegment2D& a, const UnkSegment2D& b, UnkContactList_ld66bc4& found) {
    UnkContact_710012be70 contact = {};
    if (!fn_710012be70(&a, &b, &contact, false, 0.0f))
        return false;
    found.Set(contact);
    return true;
}

// False when the walk is to stop.
bool fn_7100d66bc4(UnkLeafVisitor<UnkSegment2D, bool>* visitor, const UnkTreeNode_d636d8* node) {
    auto* self = reinterpret_cast<UnkLeafView_ld66bc4<UnkSegment2D, bool>*>(visitor);
    UnkContactList_ld66bc4 found;
    found.count = 0;
    bool hit;
    {
        const auto* polygons = static_cast<const UnkPolygonCollection2D*>(self->query->field_0x18);
        UnkSegment2D edge = fn_710012436c(polygons, LeafHandle(node));
        const UnkSegment2D* segment = self->shape;
        hit = TestSegments(edge, *segment, found);
    }
    if (hit) {
        for (const UnkContact_710012be70* contact = found.begin();
             !(self->result.bits & 2) && contact != found.end(); ++contact) {
            UnkHitQuery_ld66bc4* query = self->query;
            u32 answer;
            if (!query->field_0x20) {
                answer = 3;
            } else {
                auto* pool = reinterpret_cast<UnkPool_0x48*>(const_cast<void*>(query->field_0x18));
                const auto* polygon =
                    reinterpret_cast<const UnkPolygon2D*>(ResolveHandleToPoolSlot(pool, LeafHandle(node)));
                answer = Report(query, UnkLeafHit_ld66bc4(polygon, LeafHandle(node), *contact));
            }
            self->result.bits |= answer;
        }
    }
    return !(self->result.bits & 2);
}
