// game::logic::collision::CPolygonCollectionShape: the query circle's tree walk leaf visitor. Tests the
// leaf's edge and reports every contact to the query's sink.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkContact2D.h"
#include "game/UnkTU109.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "game/malloc.h"
#include "types.h"

struct UnkPolygon2D;
struct UnkCircle2D;

struct UnkLeafHit_ld66a4c {
    const UnkPolygon2D* polygon;
    u32 handle;
    UnkContact2D point;

    // The contact is taken by value and stored word by word.
    UnkLeafHit_ld66a4c(const UnkPolygon2D* p, u32 h, UnkContact2D c)
        : polygon(p), handle(h), point{{c.point.x, c.point.y, c.point.z},
                                       {c.normal_a.x, c.normal_a.y, c.normal_a.z},
                                       {c.normal_b.x, c.normal_b.y, c.normal_b.z},
                                       c.param,
                                       c.flags} {}
};
static_assert(sizeof(UnkLeafHit_ld66a4c) == 0x38, "UnkLeafHit_ld66a4c layout");

// The contacts the edge test finds: the pair tests' UnkContactBuffer<2> (game/malloc.h declares it).
struct UnkContactList_ld66a4c {
    u32 count;
    u8 storage[2 * sizeof(UnkContact2D)];

    const UnkContact2D* begin() const { return reinterpret_cast<const UnkContact2D*>(storage); }
    const UnkContact2D* end() const { return begin() + count; }
};

bool fn_71001271d0(const void* b, const UnkCircle2D* a, UnkContactBuffer<2>* out, bool flag);

// The query as the walk sees it: the sink's third virtual takes the hit by reference.
struct UnkHitQuery_ld66a4c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkColliderResult vf_0x10(const UnkLeafHit_ld66a4c& hit);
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
struct UnkLeafView_ld66a4c {
    const G* shape;
    E extra;
    UnkHitQuery_ld66a4c* query;
    UnkColliderResult result;
};

static inline u32 LeafHandle(const UnkTreeNode_d636d8* node) {
    return node->next < 0 ? (u32)node->next & 0x7ffffff : 0xfffffff;
}

// The sink's answer to a hit.
inline u32 Report(UnkHitQuery_ld66a4c* query, const UnkLeafHit_ld66a4c& hit) {
    return query->vf_0x10(hit).bits;
}

// False when the walk is to stop.
bool fn_7100d66a4c(UnkLeafVisitor<UnkCircle2D, bool>* visitor, const UnkTreeNode_d636d8* node) {
    auto* self = reinterpret_cast<UnkLeafView_ld66a4c<UnkCircle2D, bool>*>(visitor);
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
            UnkHitQuery_ld66a4c* query = self->query;
            u32 answer;
            if (!query->field_0x20) {
                answer = 3;
            } else {
                auto* pool = reinterpret_cast<UnkPool_0x48*>(const_cast<void*>(query->field_0x18));
                const auto* polygon =
                    reinterpret_cast<const UnkPolygon2D*>(ResolveHandleToPoolSlot(pool, LeafHandle(node)));
                answer = Report(query, UnkLeafHit_ld66a4c(polygon, LeafHandle(node), *contact));
            }
            self->result.bits |= answer;
        }
    }
    return !(self->result.bits & 2);
}
