// UnkTU365 (navmesh::CNavMeshGenerator): adds the end of an edge to the polygon being built, unless a
// point is already there, and moves the edge's links over to the new edge.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU108.h"
#include "game/UnkTilePoint.h"
#include "types.h"

using base::math::CVector2D;

struct UnkNavPoly_l2a2dc8;

bool fn_7100118b1c(const UnkNavPoly_l2a2dc8* poly, const CVector2D* point, f32 radius);

// One side of an edge: the polygon and the index of its edge.
struct UnkEdgeRef_l2a2dc8 {
    UnkNavPoly_l2a2dc8* poly = nullptr;
    u32 index = 0;
};

struct UnkEdgeLink_l2a2dc8 {
    UnkEdgeRef_l2a2dc8 ref;
    UnkEdgeLink_l2a2dc8* next = nullptr;
};

// The polygon across each edge, as a singly linked list.
struct UnkEdgeLinks_l2a2dc8 {
    u32 count;
    UnkEdgeLink_l2a2dc8* head;
    UnkEdgeLink_l2a2dc8* tail;
    base::IAllocator* allocator;
    u32 flags;

    // The link at `index`, or null past the end of the list.
    UnkEdgeLink_l2a2dc8* Find(u32 index) const {
        UnkEdgeLink_l2a2dc8* link;
        for (link = head; link; link = link->next) {
            if (index-- == 0)
                break;
        }
        return link;
    }

    UnkEdgeLink_l2a2dc8& At(u32 index) const {
        UnkEdgeLink_l2a2dc8* link = head;
        for (u32 i = 0; i < index; ++i)
            link = link->next;
        return *link;
    }

    void PushBack() {
        void* memory = allocator->Allocate(sizeof(UnkEdgeLink_l2a2dc8), 8, flags);
        if (memory) {
            UnkEdgeLink_l2a2dc8* link = new (memory) UnkEdgeLink_l2a2dc8;
            if (count != 0) {
                tail->next = link;
                link->next = nullptr;
                ++count;
                tail = link;
            } else {
                head = link;
                tail = link;
                count = 1;
            }
        }
    }
};

struct UnkNavPoly_l2a2dc8 {
    base::global::CRntVector<UnkTilePoint> points;
    u8 pad_0x28[4];
    bool closed;  // 0x2c
    u8 pad_0x2d[0x23];
    UnkEdgeLinks_l2a2dc8 links;  // 0x50

    u32 NumEdges() const {
        bool open = !closed;
        u32 count = points.count;
        bool nonempty = count != 0;
        return count - static_cast<u32>(nonempty & open);
    }
};
static_assert(__builtin_offsetof(UnkNavPoly_l2a2dc8, links) == 0x50, "layout");

// Two edges that meet, as a singly linked list.
struct UnkEdgePair_l2a2dc8 {
    UnkEdgeRef_l2a2dc8 a;
    UnkEdgeRef_l2a2dc8 b;
    UnkEdgePair_l2a2dc8* next;
};

struct UnkEdgePairs_l2a2dc8 {
    u8 pad_0x0[0x10];
    UnkEdgePair_l2a2dc8* head;
};

static inline const CVector2D& XY(const UnkTilePoint& point) {
    return reinterpret_cast<const CVector2D&>(point);
}

void fn_71002a2dc8(void* self, const UnkEdgeRef_l2a2dc8* edge, UnkNavPoly_l2a2dc8* poly, u32 index,
                   UnkEdgePairs_l2a2dc8* pairs, s32* next_index, UnkNavPoly_l2a2dc8* out) {
    bool added = false;
    CVector2D corner;
    {
        // The end of the edge: its next point, or the first one after the last.
        const UnkNavPoly_l2a2dc8* source = edge->poly;
        const UnkTilePoint* data = source->points.data;
        UnkSegment2D segment(XY(data[index]),
                             XY(source->points.count - 1 == index ? data[0] : data[index + 1]));
        corner = segment.end;
    }
    if (!fn_7100118b1c(out, &corner, 1.0f)) {
        UnkTilePoint point = {corner.x, corner.y, 0.0f};
        fn_7100118b94(out, reinterpret_cast<UnkVec3_71003e6530*>(&point));
        if (out->NumEdges() != 0)
            out->links.PushBack();
        added = true;
    }

    if (*next_index >= 0 && edge->index != index) {
        UnkEdgeLink_l2a2dc8* link = edge->poly->links.Find(index);
        if (link->ref.poly) {
            if (out->links.count > static_cast<u32>(*next_index)) {
                UnkEdgeRef_l2a2dc8& ref = out->links.At(*next_index).ref;
                ref.poly = link->ref.poly;
                ref.index = link->ref.index;
            }
            if (link->ref.poly->links.count > link->ref.index) {
                UnkEdgeRef_l2a2dc8& ref = link->ref.poly->links.At(link->ref.index).ref;
                ref.poly = out;
                ref.index = *next_index;
            }
            for (UnkEdgePair_l2a2dc8* pair = pairs->head; pair; pair = pair->next) {
                if (pair->a.poly == poly && pair->a.index == index) {
                    pair->a.poly = out;
                    pair->a.index = *next_index;
                }
                if (pair->b.poly == poly && pair->b.index == index) {
                    pair->b.poly = out;
                    pair->b.index = *next_index;
                }
            }
        }
    }

    if (added)
        ++*next_index;
}
