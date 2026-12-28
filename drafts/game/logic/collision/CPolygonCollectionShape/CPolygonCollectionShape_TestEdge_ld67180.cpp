// game::logic::collision::CPolygonCollectionShape: tests one polygon edge against a sweep and hands
// a hit to the listener, folding its answer into the query's flags.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "game/UnkContact2D.h"
#include "game/UnkTU109.h"
#include "game/UnkTU110.h"
#include "types.h"

// What the listener answers: flags to merge into the query's.
struct UnkEdgeHitAnswer {
    u32 flags;
    UnkEdgeHitAnswer(const UnkEdgeHitAnswer& other);
};

// What the listener is told about a hit: the edge's pool slot, its handle and the contact.
struct UnkEdgeHit {
    UnkStruct_0x48* slot;
    u32 handle;
    UnkContact2D contact;
};
static_assert(sizeof(UnkEdgeHit) == 0x38, "UnkEdgeHit layout");

struct UnkEdgeListener {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkEdgeHitAnswer OnHit(const UnkEdgeHit& hit);
    u8 pad_0x8[0x10];
    UnkPolygonCollection2D* collection;
    void* field_0x20;
};

struct UnkEdgeRef {
    u8 pad_0x0[0x10];
    s32 raw_handle;

    u32 Handle() const { return raw_handle < 0 ? (raw_handle & 0x7ffffff) : 0xfffffff; }
};

struct UnkEdgeQuery {
    const UnkSweep2D* sweep;
    UnkEdgeListener* listener;
    u32 flags;
};

bool fn_7100d67180(UnkEdgeQuery* query, const UnkEdgeRef* edge) {
    UnkContact2D contact = {};
    const UnkSweep2D* sweep = query->sweep;
    bool hit;
    {
        UnkSegment2D segment = fn_710012436c(query->listener->collection, edge->Handle());
        hit = fn_710012bcd0(sweep, &segment, &contact);
    }
    if (!hit)
        return !(query->flags & 2);

    UnkEdgeListener* listener = query->listener;
    u32 answer;
    if (listener->field_0x20 == nullptr) {
        answer = 3;
    } else {
        UnkPool_0x48* pool = (UnkPool_0x48*)listener->collection;
        answer = listener->OnHit(UnkEdgeHit{ResolveHandleToPoolSlot(pool, edge->Handle()), edge->Handle(), contact})
                     .flags;
    }
    query->flags |= answer;
    return !(query->flags & 2);
}
